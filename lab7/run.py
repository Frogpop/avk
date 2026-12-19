"""Сборка программы и запуск измерений."""

import argparse
import platform
import shutil
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

from result_files import ROOT, RESULTS, CASE_FIELDS, read_csv, write_csv, write_json

BUILD = ROOT / "build"
EXECUTABLE_SUFFIX = ".exe" if sys.platform == "win32" else ""
SOURCES = ["bench.c", "algorithms.c", "support.c"]
BASE_FLAGS = ["-O2", "-fno-tree-vectorize", "-Wall", "-Wextra"]
VTUNE_SDK = Path("C:/Program Files (x86)/Intel/oneAPI/vtune/latest/sdk")


def run_command(arguments, output=None):
    completed = subprocess.run(
        [str(argument) for argument in arguments],
        cwd=ROOT, capture_output=True, text=True, check=False,
    )
    if completed.returncode or "libgcov profiling error" in completed.stderr:
        raise RuntimeError(f"Command failed: {arguments}\n{completed.stderr}")

    if output is not None:
        Path(output).write_text(completed.stdout, encoding="utf-8")

    return completed.stdout


def compiler_settings():
    flags, sources = BASE_FLAGS.copy(), SOURCES.copy()
    if sys.platform == "win32" and VTUNE_SDK.is_dir():
        flags.extend(["-DUSE_ITT", "-I" + str(VTUNE_SDK / "include")])
        sources.append(str(VTUNE_SDK / "src/ittnotify/ittnotify_static.c"))

    return flags, sources


def compile_benchmark(name="bench", extra_flags=()):
    flags, sources = compiler_settings()
    executable = BUILD / (name + EXECUTABLE_SUFFIX)

    # Для записи профиля gcov в MinGW нужен относительный путь.
    output_name = executable.relative_to(ROOT).as_posix()
    run_command(["gcc", *flags, *extra_flags, *sources, "-o", output_name])

    return executable


def environment():
    if sys.platform == "win32":
        cpu = run_command([
            "powershell", "-NoProfile", "-Command",
            "Get-ItemPropertyValue 'HKLM:\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0' "
            "-Name ProcessorNameString",
        ]).strip()
    else:
        cpu = platform.processor()
        for line in Path("/proc/cpuinfo").read_text().splitlines():
            if line.startswith("model name"):
                cpu = line.split(":", 1)[1].strip()
                break

    flags, _ = compiler_settings()
    return {
        "platform": platform.platform(), "CPU": cpu,
        "gcc": run_command(["gcc", "--version"]).splitlines()[0],
        "flags": flags, "seed": 123456789, "runs": 7, "warmups": 1,
        "affinity": "first allowed logical CPU",
        "N": 262144, "A_N": 1000000, "small_N": 1000, "queries": 1000000,
        "binary_sizes": [1 << power for power in range(10, 23, 2)],
    }


def measure(executable, build, rows, part="all"):
    output = BUILD / "current-timings.csv"
    run_command([executable, part], output)
    for row in read_csv(output):
        rows.append({"build": build, **row})


def validate_results(rows):
    baseline = [row for row in rows if row["build"] == "baseline"]
    for part in ("A", "D"):
        checksums = defaultdict(set)
        for row in baseline:
            if row["part"] == part and row["variant"] != "all":
                key = tuple(row[field] for field in ("data", "n", "param", "run"))
                checksums[key].add(row["checksum"])

        if not checksums or any(len(values) != 1 for values in checksums.values()):
            raise ValueError(f"Part {part}: different results")


def save_machine_code(executable, build):
    run_command(["objdump", "-d", executable], BUILD / f"{build}-objdump.txt")


def measure_pgo(rows):
    for training_part in ("all", "E"):
        profile_directory = BUILD / "profile" / training_part
        profile_directory.mkdir(parents=True, exist_ok=True)

        # Удаляются только прежние профили из каталога сборки.
        for profile in profile_directory.rglob("*.gcda"):
            profile.unlink()

        executable = compile_benchmark("pgo", [f"-fprofile-generate={profile_directory}"])
        run_command([executable, training_part])

        executable = compile_benchmark(
            "pgo", [f"-fprofile-use={profile_directory}", "-Werror=missing-profile"]
        )
        name = f"pgo-{training_part}"
        measure(executable, name, rows)
        save_machine_code(executable, name)
        shutil.copy2(executable, BUILD / (name + EXECUTABLE_SUFFIX))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build-only", action="store_true", help="только сборка и проверки")
    options = parser.parse_args()

    BUILD.mkdir(exist_ok=True)
    RESULTS.mkdir(exist_ok=True)
    executable = compile_benchmark()
    run_command([executable, "check"])
    if options.build_only:
        print("Сборка и проверки выполнены")
        return

    metadata = environment()
    calibration = BUILD / "reference-frequency.csv"
    run_command([executable, "frequency"], calibration)
    metadata["reference_frequency_hz_samples"] = [
        float(row["reference_hz"]) for row in read_csv(calibration)
    ]

    flags, _ = compiler_settings()
    run_command(["gcc", *flags, "-S", "algorithms.c", "-o", BUILD / "algorithms.s"])
    save_machine_code(executable, "baseline")

    print("Измерения A–E...", flush=True)
    rows = []
    measure(executable, "baseline", rows)
    validate_results(rows)
    metadata["checks"] = ["Проверки функций пройдены", "Контрольные суммы A и D совпали"]

    for alignment in (1, 32, 64):
        name = f"align{alignment}"
        executable = compile_benchmark(name, [f"-falign-functions={alignment}"])
        measure(executable, name, rows, part="E")
        save_machine_code(executable, name)

    print("Измерения PGO...", flush=True)
    measure_pgo(rows)
    write_csv(RESULTS / "timings.csv", rows,
              ["build", *CASE_FIELDS, "run", "ns_per_op", "checksum"])
    write_json(RESULTS / "metadata.json", metadata)

    for script in ("figures.py", "assembly.py"):
        run_command([sys.executable, "-B", script])
    run_command([sys.executable, "-B", "analyze_counters.py", "--iterations"])
    print("Данные и графики обновлены. Таблицы отчёта оформляются по этим результатам.")


if __name__ == "__main__":
    main()
