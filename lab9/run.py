"""Сборка и измерения времени. Аппаратные счётчики собирает collect-vtune.ps1."""

import argparse
import csv
import importlib.util
from datetime import datetime, timezone
import json
import os
from pathlib import Path
import platform
import subprocess
import sys

ROOT = Path(__file__).resolve().parent
BUILD = ROOT / "build"
RESULTS = ROOT / "results"
WINDOWS = sys.platform == "win32"
SUFFIX = ".exe" if WINDOWS else ""
VTUNE_SDK = Path("C:/Program Files (x86)/Intel/oneAPI/vtune/latest/sdk")
LATENCY_HEADER = ["bytes", "repeat", "steps", "seconds", "ns", "tsc_ticks", "task"]


def command_output(command):
    result = subprocess.run([str(value) for value in command], cwd=ROOT,
                            text=True, capture_output=True)
    if result.returncode:
        raise RuntimeError(f"{command}\n{result.stderr}")
    if result.stderr:
        print(result.stderr, file=sys.stderr, end="")
    return result.stdout


def plot_results():
    python = Path(sys.executable)
    if importlib.util.find_spec("matplotlib") is None:
        # У виртуального окружения может не быть matplotlib, хотя он есть в базовом Python.
        python = Path(sys.base_prefix) / ("python.exe" if WINDOWS else "bin/python3")
        command_output([python, "-c", "import matplotlib"])
    command_output([python, "figures.py"])


def array_sizes(quick=False):
    if quick:
        return [4096, 4 * 1024**2]
    sizes = {1 << exponent for exponent in range(12, 31)}
    sizes.update(3 * (1 << exponent) for exponent in range(11, 29))
    sizes.update({40 * 1024, 56 * 1024, 1280 * 1024, 1792 * 1024,
                  10 * 1024**2, 14 * 1024**2})
    return sorted(sizes)


def build_benchmarks():
    BUILD.mkdir(exist_ok=True)
    common = ["-std=c17", "-Wall", "-Wextra", "-Werror"]
    itt_flags = []
    itt_objects = []
    if WINDOWS:
        if not VTUNE_SDK.is_dir():
            raise RuntimeError(f"VTune SDK not found: {VTUNE_SDK}")
        include = "-I" + str(VTUNE_SDK / "include")
        # Сторонний SDK компилируется отдельно от кода лабораторной.
        command_output(["gcc", "-O2", include, "-c",
                        VTUNE_SDK / "src/ittnotify/ittnotify_static.c",
                        "-o", BUILD / "ittnotify.o"])
        itt_flags = ["-DUSE_ITT", include]
        itt_objects = [BUILD / "ittnotify.o"]
    for name, options in [("memlat", ["-O2"]), ("bandwidth", ["-O3", "-march=native"])]:
        extra = itt_flags if name == "memlat" else []
        objects = itt_objects if name == "memlat" else []
        binary = BUILD / (name + SUFFIX)
        command_output(["gcc", *common, *options, *extra, name + ".c", *objects, "-o", binary])
        assembly = command_output(["objdump", "-d", "-Mintel", binary])
        (BUILD / (name + ".asm")).write_text(assembly, encoding="utf-8")
    (BUILD / "sizes.txt").write_text("\n".join(map(str, array_sizes())) + "\n", encoding="ascii")
    (BUILD / "sizes-quick.txt").write_text("4096\n4194304\n", encoding="ascii")


def environment(cpu, sizes):
    metadata_file = RESULTS / "metadata.json"
    previous = json.loads(metadata_file.read_text(encoding="utf-8")) if metadata_file.exists() else {}
    result = {
        "date_utc": datetime.now(timezone.utc).isoformat(),
        "platform": platform.platform(), "cpu": cpu,
        "compiler": command_output(["gcc", "--version"]).splitlines()[0],
        "flags": {"memlat": ["-O2"], "bandwidth": ["-O3", "-march=native"]},
        "sizes_bytes": sizes, "repeats": 3, "target_seconds": 0.3,
        "seed": 88172645463325252,
        "cycle_source": "Intel VTune; collect-vtune.ps1",
        "timer": "QueryPerformanceCounter" if WINDOWS else "CLOCK_MONOTONIC_RAW",
        "tsc": "Invariant reference ticks, not core cycles",
    }
    if WINDOWS:
        result["processor"] = command_output([
            "powershell", "-NoProfile", "-Command",
            "Get-ItemPropertyValue 'HKLM:\\HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0' -Name ProcessorNameString",
        ]).strip()
        # Сохраняем сделанное на этой же машине сравнение с lscpu под WSL.
        result["lscpu"] = previous.get("lscpu", "Run lscpu in WSL for comparison")
        result["cache_sysfs"] = previous.get("cache_sysfs", [])
        result["cache_reference"] = "lscpu/sysfs from WSL on the same host"
    else:
        result["lscpu"] = command_output(["lscpu"])
        result["memory"] = Path("/proc/meminfo").read_text()
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cpu", type=int, default=0)
    parser.add_argument("--build-only", action="store_true")
    parser.add_argument("--quick", action="store_true")
    parser.add_argument("--part", choices=["all", "latency", "bandwidth"], default="all")
    args = parser.parse_args()
    if platform.machine().lower() not in ("x86_64", "amd64"):
        parser.error("Нужен x86-64")
    if not WINDOWS and args.cpu not in os.sched_getaffinity(0):
        parser.error("Выбранный CPU недоступен")
    build_benchmarks()
    if args.build_only:
        print("Обе программы собраны без предупреждений.")
        return
    sizes = array_sizes(args.quick)
    destination = BUILD / "quick" if args.quick else RESULTS
    destination.mkdir(exist_ok=True)
    metadata = environment(args.cpu, sizes)
    (destination / "metadata.json").write_text(
        json.dumps(metadata, ensure_ascii=False, indent=2), encoding="utf-8")
    headers = {
        "memlat": LATENCY_HEADER,
        "bandwidth": ["bytes", "operation", "repeat", "passes", "seconds", "gb_s"],
    }
    for name, header in headers.items():
        if args.part == "latency" and name != "memlat":
            continue
        if args.part == "bandwidth" and name != "bandwidth":
            continue
        with (destination / (name + ".csv")).open("w", newline="", encoding="utf-8") as file:
            writer = csv.writer(file)
            writer.writerow(header)
            for size in sizes:
                print(f"{name}: {size / 1024:.0f} КиБ", flush=True)
                output = command_output([BUILD / (name + SUFFIX), size, args.cpu])
                rows = list(csv.reader(output.splitlines()))
                if len(rows) != (3 if name == "memlat" else 6):
                    raise RuntimeError(f"Unexpected output: {output}")
                for row in rows:
                    if not 0.2 <= float(row[header.index("seconds")]) <= 1:
                        raise RuntimeError(f"Замер вне интервала 0.2–1 с: {row}")
                writer.writerows(rows)
                file.flush()
    if not args.quick and args.part == "all":
        plot_results()
    print(f"Готово: {destination}")


if __name__ == "__main__":
    main()
