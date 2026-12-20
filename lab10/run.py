"""Сборка и выполнение четырёх опытов лабораторной №10 в Linux x86-64."""

import argparse
import csv
from datetime import datetime, timezone
import hashlib
import json
import os
from pathlib import Path
import platform
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent
RESULTS = ROOT / "results"
BUILD = ROOT / "build"


def command_output(arguments):
    result = subprocess.run([str(value) for value in arguments], cwd=ROOT,
                            text=True, capture_output=True)
    if result.returncode:
        raise RuntimeError(f"{arguments}\n{result.stdout}\n{result.stderr}")
    if result.stderr:
        print(result.stderr, file=sys.stderr, end="", flush=True)
    return result.stdout


def save_assembly(binaries, destination):
    parts = ["# Проверка измеряемых циклов\n",
             "Скалярные зависимые загрузки не удалены компилятором.\n"]
    for name in ("associativity", "chains"):
        assembly = command_output(["objdump", "-d", "-Mintel", binaries[name]])
        function = "walk_offsets" if name == "associativity" else "walk_chains"
        match = re.search(r"^\w+ <" + function + r"[^>]*>:\n(.*?)(?=\n\n)", assembly,
                          flags=re.MULTILINE | re.DOTALL)
        if not match:
            raise RuntimeError(f"Function not found in assembly: {function}")
        lines = match.group(0).splitlines()
        parts.extend([f"\n## {function}\n", "```asm\n" + "\n".join(lines[:70]) + "\n```\n"])
        (binaries[name].parent / (name + ".asm")).write_text(assembly, encoding="utf-8")
    stride_assembly = command_output(["objdump", "-d", "-Mintel", binaries["stride"]])
    # Скалярный путь с произвольным stride; для stride=1 GCC также строит SIMD-путь.
    lines = stride_assembly.splitlines()
    for index, line in enumerate(lines):
        if "movzx" in line and "BYTE PTR" in line:
            parts.extend(["\n## stride: загрузка байта\n",
                          "```asm\n" + "\n".join(lines[max(0, index - 4):index + 10]) + "\n```\n"])
            break
    else:
        raise RuntimeError("Byte load not found in stride assembly")
    (binaries["stride"].parent / "stride.asm").write_text(stride_assembly, encoding="utf-8")
    (destination / "assembly.md").write_text("\n".join(parts), encoding="utf-8")


def machine_metadata(cpu, flags, quick):
    caches = []
    for directory in sorted(Path(f"/sys/devices/system/cpu/cpu{cpu}/cache").glob("index*")):
        entry = {}
        for field in ("level", "type", "size", "coherency_line_size", "number_of_sets",
                      "ways_of_associativity", "shared_cpu_list"):
            path = directory / field
            if path.exists():
                entry[field] = path.read_text().strip()
        caches.append(entry)
    source_files = sorted(ROOT.glob("*.c")) + sorted(ROOT.glob("*.h"))
    return {
        "date_utc": datetime.now(timezone.utc).isoformat(),
        "platform": platform.platform(), "cpu": cpu, "quick": quick,
        "compiler": command_output(["gcc", "--version"]).splitlines()[0],
        "flags": flags, "lscpu": command_output(["lscpu"]), "caches": caches,
        "page_bytes": os.sysconf("SC_PAGESIZE"),
        "thp_enabled": Path("/sys/kernel/mm/transparent_hugepage/enabled").read_text().strip(),
        "memory_before": Path("/proc/meminfo").read_text(),
        "seed": 88172645463325252, "repeats": 3,
        "target_seconds": 0.3,
        "stride_method": "Original byte array and sum loop; one pass per repeat",
        "mlp_method": "Independent heads equally spaced along one Sattolo cycle",
        "hardware_counters": "Not required: results use elapsed time, not PMU counters",
        "source_sha256": {path.name: hashlib.sha256(path.read_bytes()).hexdigest()
                          for path in source_files},
    }


def run_case(binary, arguments, writer, expected_rows, header):
    output = command_output([binary, *arguments])
    rows = list(csv.reader(output.splitlines()))
    if len(rows) != expected_rows or any(len(row) != len(header) for row in rows):
        raise RuntimeError(f"Unexpected output from {binary}: {output}")
    if "steps" in header or "rounds" in header:
        for row in rows:
            if not 0.2 <= float(row[header.index("seconds")]) <= 1:
                raise RuntimeError(f"Measurement outside 0.2-1 seconds: {row}")
    writer.writerows(rows)


def collect_line_control(binary, cpu, destination):
    header = ["offset", "flushed", "repeat", "samples", "min_ticks", "median_ticks", "p90_ticks"]
    with (destination / "line-flush.csv").open("w", encoding="utf-8", newline="") as file:
        writer = csv.writer(file)
        writer.writerow(header)
        run_case(binary, [cpu], writer, 102, header)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cpu", type=int)
    parser.add_argument("--quick", action="store_true", help="8 МиБ вместо 1 ГиБ и короткая сетка")
    parser.add_argument("--build-only", action="store_true")
    parser.add_argument("--line-only", action="store_true", help="Переснять только контроль с clflush")
    args = parser.parse_args()
    if platform.system() != "Linux" or platform.machine() != "x86_64":
        parser.error("Запустите скрипт в Linux x86-64, например через WSL")
    available = sorted(os.sched_getaffinity(0))
    cpu = available[0] if args.cpu is None else args.cpu
    if cpu not in available:
        parser.error(f"Available CPUs: {available}")
    build = BUILD / "quick" if args.quick else BUILD
    destination = build / "results" if args.quick else RESULTS
    build.mkdir(parents=True, exist_ok=True)
    destination.mkdir(parents=True, exist_ok=True)
    common = ["-std=c17", "-Wall", "-Wextra", "-Werror"]
    flags = {
        "stride": common + ["-O3", "-march=native"],
        "associativity": common + ["-O2", "-fno-tree-vectorize"],
        "chains": common + ["-O2", "-fno-tree-vectorize"],
        "line_flush": common + ["-O2", "-march=native"],
    }
    if args.quick:
        flags["stride"].append("-DBYTES=8388608u")
    binaries = {}
    for name, options in flags.items():
        binary = build / name
        sources = [name + ".c"] + (["pages.c"] if name == "chains" else [])
        command_output(["gcc", *options, *sources, "-o", binary])
        binaries[name] = binary
    save_assembly(binaries, destination)
    if args.build_only:
        print("Все четыре программы собраны без предупреждений.")
        return

    if args.line_only:
        metadata_path = destination / "metadata.json"
        if not metadata_path.exists():
            parser.error("Сначала выполните полный или быстрый запуск")
        collect_line_control(binaries["line_flush"], cpu, destination)
        metadata = json.loads(metadata_path.read_text(encoding="utf-8"))
        metadata["flags"]["line_flush"] = flags["line_flush"]
        metadata["source_sha256"]["line_flush.c"] = hashlib.sha256((ROOT / "line_flush.c").read_bytes()).hexdigest()
        metadata["line_control_utc"] = datetime.now(timezone.utc).isoformat()
        metadata_path.write_text(json.dumps(metadata, ensure_ascii=False, indent=2), encoding="utf-8")
        command_output([sys.executable, "figures.py", "--results", destination])
        print(f"Контроль кэш-линии выполнен: {destination}")
        return

    metadata = machine_metadata(cpu, flags, args.quick)
    (destination / "metadata.json").write_text(
        json.dumps(metadata, ensure_ascii=False, indent=2), encoding="utf-8")
    header = ["stride", "bytes", "repeat", "accesses", "seconds", "ns", "span_gb_s", "useful_gb_s", "sum"]
    with (destination / "stride.csv").open("w", encoding="utf-8", newline="") as file:
        writer = csv.writer(file)
        writer.writerow(header)
        strides = [1, 64, 4096] if args.quick else [1 << exponent for exponent in range(13)]
        for stride in strides:
            print(f"Stride: {stride} bytes", flush=True)
            run_case(binaries["stride"], [stride, cpu], writer, 3, header)
            file.flush()

    print("Cache line: clflush control", flush=True)
    collect_line_control(binaries["line_flush"], cpu, destination)

    header = ["nodes", "stride", "repeat", "steps", "seconds", "ns"]
    with (destination / "associativity.csv").open("w", encoding="utf-8", newline="") as file:
        writer = csv.writer(file)
        writer.writerow(header)
        nodes = [4, 16] if args.quick else list(range(1, 25)) + [28, 32]
        for stride in (4096, 4160):
            for count in nodes:
                print(f"Associativity: {count} nodes, stride {stride}", flush=True)
                run_case(binaries["associativity"], [count, stride, cpu], writer, 3, header)
                file.flush()

    header = ["mode", "bytes", "chains", "repeat", "rounds", "accesses", "seconds", "ns", "million_accesses_s", "useful_gb_s"]
    size = 8 * 1024**2 if args.quick else 1024**3
    print(f"MLP and TLB: {size // 1024**2} MiB", flush=True)
    with (destination / "chains.csv").open("w", encoding="utf-8", newline="") as file:
        writer = csv.writer(file)
        writer.writerow(header)
        run_case(binaries["chains"], [size, cpu, destination / "page-stats.csv"], writer, 36, header)
    metadata["memory_after"] = Path("/proc/meminfo").read_text()
    metadata["finished_utc"] = datetime.now(timezone.utc).isoformat()
    (destination / "metadata.json").write_text(
        json.dumps(metadata, ensure_ascii=False, indent=2), encoding="utf-8")
    command_output([sys.executable, "figures.py", "--results", destination])
    print(f"Готово: {destination}")


if __name__ == "__main__":
    main()
