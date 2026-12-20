import csv
import json
import os
from pathlib import Path
import platform
import re
import resource
import shlex
import subprocess
import time


ROOT = Path(__file__).resolve().parent
BUILD = ROOT / "build"
RESULTS = ROOT / "results"
RECORDS = []


def command(args, env=None, timeout=120):
    settings = os.environ.copy()
    settings["LC_ALL"] = "C.UTF-8"
    settings.update(env or {})
    started = time.monotonic()
    try:
        result = subprocess.run(
            [str(arg) for arg in args], cwd=ROOT, env=settings,
            stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
            text=True, encoding="utf-8", errors="replace", timeout=timeout,
        )
        code, output = result.returncode, result.stdout
    except subprocess.TimeoutExpired as error:
        code, output = 124, str(error.output or "") + "\nTIMEOUT"
    except FileNotFoundError as error:
        code, output = 127, str(error)

    record = {
        "command": shlex.join(str(arg) for arg in args),
        "environment": env or {}, "code": code, "output": output,
        "wall_seconds": time.monotonic() - started,
    }
    RECORDS.append(record)
    return record


def compile_program(source, name, flags, compiler="gcc"):
    binary = BUILD / name
    result = command([compiler, "-g", *flags, source, "-o", binary])
    return binary if result["code"] == 0 else None


def execute(binary, prefix=(), env=None):
    if binary is None:
        return None
    return command([*prefix, binary], env=env)


def assembly(binary, functions):
    if binary is None:
        return
    for function in functions:
        result = command(["objdump", "-d", "-M", "intel", "--disassemble=" + function, binary])
        lines = result["output"].splitlines()
        begin = next((i for i, line in enumerate(lines) if "<" + function + ">:" in line), len(lines))
        fragment = lines[begin:begin + 90]
        if len(lines) > begin + 90:
            fragment.append("... продолжение опущено")
        with (RESULTS / "assembly.md").open("a", encoding="utf-8") as file:
            file.write("\n## {}: {}\n\n```asm\n{}\n```\n".format(binary.name, function, "\n".join(fragment)))


def optimization():
    rows = []
    for name, flags in [("O0", ["-O0"]), ("O1", ["-O1"]), ("O2", ["-O2"]),
                        ("O3", ["-O3"]), ("native", ["-O3", "-march=native"])]:
        binary = compile_program("optbench.c", "opt_" + name, ["-std=c17", *flags])
        result = execute(binary)
        if result is None or result["code"] != 0:
            raise RuntimeError("Не удалось запустить optbench: " + name)
        sections = command(["size", "-A", binary])["output"]
        text_size = int(re.search(r"^\.text\s+(\d+)", sections, re.M).group(1))
        asm = command(["objdump", "-d", "-M", "intel", binary])["output"]
        vector = sorted(set(re.findall(r"\b(?:v?paddd|vmovdqu\w*|movdqu|movdqa)\b", asm)))
        rows.append([name, float(result["output"]), text_size, ", ".join(vector)])
        functions = re.findall(r"<(add_arrays[^>]*)>:", asm)
        assembly(binary, functions)

    with (RESULTS / "optimization.csv").open("w", newline="", encoding="utf-8") as file:
        writer = csv.writer(file)
        writer.writerow(["flags", "ns_per_element", "text_bytes", "vector_instructions"])
        writer.writerows(rows)

    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    plt.bar([row[0] for row in rows], [row[1] for row in rows])
    plt.xlabel("Флаги GCC")
    plt.ylabel("Время, нс/элемент")
    plt.tight_layout()
    plt.savefig(RESULTS / "optimization.svg")
    plt.close()


def undefined_behavior():
    functions = {"overflow": "f", "negative_shift": "g", "wide_shift": "h",
                 "null": "read_value", "bounds": "contains", "alias": "foo",
                 "uninitialized": "read_local"}
    for case, function in functions.items():
        source = "ub.c"
        selection = "-DTEST_" + case.upper()
        for level in ("O0", "O2"):
            binary = compile_program(source, case + "_" + level, [selection, "-std=c17", "-" + level])
            execute(binary)
            assembly(binary, [function])
        for level in ("O1", "O2"):
            binary = compile_program(source, case + "_ubsan_" + level,
                                     [selection, "-std=c17", "-" + level, "-fsanitize=undefined",
                                      "-fno-sanitize-recover=all"])
            execute(binary, env={"UBSAN_OPTIONS": "print_stacktrace=1"})

    binary = compile_program("ub.c", "shift_cpp20",
                             ["-DTEST_NEGATIVE_SHIFT", "-x", "c++", "-std=c++20", "-O1", "-fsanitize=undefined"], "g++")
    execute(binary)


def memory_tools():
    for case in ("heap", "stack", "global", "use_after_free", "leak"):
        levels = ("O0", "O1") if case == "heap" else ("O1",)
        for level in levels:
            binary = compile_program("memory.c", case + "_asan_" + level,
                                     ["-DTEST_" + case.upper(), "-" + level,
                                      "-fno-omit-frame-pointer", "-fsanitize=address"])
            execute(binary, env={"ASAN_OPTIONS": "detect_leaks=1"})
            if case == "heap" and level == "O0":
                execute(binary, prefix=("valgrind",))

    binary = compile_program("memory.c", "uar_asan",
                             ["-DTEST_UAR", "-O0", "-fsanitize=address",
                              "-fsanitize-address-use-after-return=always"], "clang")
    execute(binary, env={"ASAN_OPTIONS": "detect_stack_use_after_return=1"})

    for level in ("O1", "O0"):
        binary = compile_program("memory.c", "uninit_msan_" + level,
                                 ["-DTEST_UNINIT", "-" + level, "-fsanitize=memory", "-fPIE", "-pie"], "clang")
        execute(binary)
        assembly(binary, ["main"])

    binary = compile_program("memory.c", "uninit_asan", ["-DTEST_UNINIT", "-O0", "-fsanitize=address"])
    execute(binary)
    binary = compile_program("race.cpp", "race_tsan",
                             ["-O1", "-fsanitize=thread", "-pthread"], "clang++")
    execute(binary)

    for case in ("heap", "leak", "uninit", "stack", "global"):
        level = "-O1" if case in ("stack", "global") else "-O0"
        binary = compile_program("memory.c", case + "_plain", ["-DTEST_" + case.upper(), level])
        execute(binary, prefix=("valgrind", "--leak-check=full"))
    binary = compile_program("race.cpp", "race_plain", ["-O1", "-pthread"], "g++")
    execute(binary, prefix=("valgrind", "--tool=helgrind"))


def library():
    for mode in ("plain", "mixed", "asan"):
        directory = BUILD / ("lib_" + mode)
        directory.mkdir(exist_ok=True)
        lib_flags = ["-fsanitize=address"] if mode == "asan" else []
        main_flags = ["-fsanitize=address"] if mode != "plain" else []
        command(["gcc", "-O0", "-g", "-shared", "-fPIC", *lib_flags,
                 "library/lib.c", "-o", directory / "libfoo.so"])
        binary = directory / "main"
        command(["gcc", "-O0", "-g", *main_flags, "library/main.c", "-L" + str(directory),
                 "-lfoo", "-Wl,-rpath," + str(directory), "-o", binary])
        execute(binary, prefix=("valgrind", "--leak-check=full") if mode == "plain" else ())


def costs():
    rows = []
    for mode, flags, prefix in [("plain", [], ()), ("ASan", ["-fsanitize=address"], ()),
                                ("UBSan", ["-fsanitize=undefined"], ()),
                                ("Valgrind", [], ("valgrind", "--quiet"))]:
        binary = compile_program("cost.c", "cost_" + mode, ["-O2", *flags])
        execute(binary, prefix=prefix)
        for run in range(5):
            result = execute(binary, prefix=prefix)
            if result is None or result["code"] != 0:
                raise RuntimeError("Неудачный замер " + mode)
            seconds, checksum = result["output"].strip().splitlines()[-1].split()
            if int(checksum) != 51149901696:
                raise RuntimeError("Неверная контрольная сумма: " + checksum)
            rows.append([mode, run + 1, float(seconds), result["wall_seconds"], checksum])
    with (RESULTS / "cost.csv").open("w", newline="", encoding="utf-8") as file:
        writer = csv.writer(file)
        writer.writerow(["tool", "run", "loop_seconds", "process_seconds", "checksum"])
        writer.writerows(rows)


def aliases_contracts_asm():
    command(["gcc", "-O2", "-fopt-info-vec-all", "alias.c", "-c", "-o", BUILD / "alias_vec.o"])

    for name, flags in [("O2", ["-O2"]), ("no_sa", ["-O2", "-fno-strict-aliasing"])]:
        binary = compile_program("alias.c", "arrays_" + name, flags)
        execute(binary)
        assembly(binary, ["add_plain", "add_restrict", "scale_plain", "scale_restrict", "main"])

    for compiler in ("g++", "clang++"):
        binary = compile_program("assume.cpp", "assume_" + compiler,
                                 ["-std=c++23", "-O2", "-Werror=attributes"], compiler)
        execute(binary)
        assembly(binary, ["_Z4halfi", "_Z10half_plaini"])

    for case, function in [("alignment", "read_aligned"), ("unreachable", "choose")]:
        for compiler in ("gcc", "clang"):
            for checked in (False, True):
                flags = ["-DTEST_" + case.upper(), "-std=c17", "-O2"]
                if checked:
                    flags += ["-fsanitize=undefined", "-fno-sanitize-recover=all"]
                binary = compile_program("contracts.c",
                                         case + "_" + compiler + ("_ubsan" if checked else ""),
                                         flags, compiler)
                execute(binary)
                assembly(binary, [function])

    for compiler in ("gcc", "clang"):
        binary = compile_program("inline_asm.c", "asm_" + compiler, ["-O2"], compiler)
        for _ in range(5):
            execute(binary)
        assembly(binary, ["add_asm", "add_c", "add_intrinsic", "delta_relaxed",
                          "delta_volatile", "delta_memory"])


def save_records():
    (BUILD / "runs-full.json").write_text(json.dumps(RECORDS, ensure_ascii=False, indent=2), encoding="utf-8")
    markers = re.compile(
        r"runtime error|SUMMARY:|ERROR:|WARNING:|READ of|WRITE of|\d+-byte region|bytes.*(lost|allocated)|"
        r"Invalid (read|write)|uninitialised|uninitialized|data race|Conflicting|Possible data race|"
        r"FATAL:|TIMEOUT|not recognized|unknown|error:|warning:|runtime does not come first|"
        r"Direct leak|bytes after|\[\d+,\s*\d+\).*local|memory\.c:\d+|library/.*:\d+|"
        r"(heap|stack|global|uninit|race|leak|lib)\.(c|cpp):\d+|"
        r"Write of size|Read of size|Previous|This conflicts|Location is global|optimized:", re.I,
    )
    with (RESULTS / "diagnostics.md").open("w", encoding="utf-8") as file:
        file.write("# Команды и сокращённые результаты\n\nПолные служебные логи: build/runs-full.json.\n")
        for record in RECORDS:
            if record["command"].startswith(("objdump", "size")):
                continue
            lines = record["output"].splitlines()
            selected = [line for line in lines if markers.search(line)]
            if not selected:
                selected = lines[:10]
            file.write("\n```text\n{}\n{}\nexit={}\n{}\n```\n".format(
                record["environment"], record["command"], record["code"], "\n".join(selected[:18])))


def main():
    if platform.system() != "Linux":
        raise SystemExit("Запустите скрипт в Linux или WSL: python3 run.py")
    os.chdir(ROOT)
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    BUILD.mkdir(exist_ok=True)
    RESULTS.mkdir(exist_ok=True)
    (RESULTS / "assembly.md").write_text("# Ассемблер исследуемых функций\n", encoding="utf-8")
    metadata = {"platform": platform.platform(), "distribution": Path("/etc/os-release").read_text(),
                "cpu": Path("/proc/cpuinfo").read_text(),
                "date": time.strftime("%Y-%m-%d %H:%M:%S %z"), "affinity": sorted(os.sched_getaffinity(0))}
    for tool in ("gcc", "g++", "clang", "clang++", "valgrind", "python3", "llvm-symbolizer"):
        metadata[tool] = command([tool, "--version"])["output"].splitlines()[0]
    (RESULTS / "metadata.json").write_text(json.dumps(metadata, ensure_ascii=False, indent=2), encoding="utf-8")
    try:
        for step in (optimization, undefined_behavior, memory_tools, library, costs, aliases_contracts_asm):
            print(step.__name__, flush=True)
            step()
    finally:
        save_records()


if __name__ == "__main__":
    main()
