"""Графики и сводная таблица по сохранённым измерениям."""

import csv
from collections import defaultdict
from pathlib import Path
from statistics import median

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import ScalarFormatter

RESULTS = Path(__file__).resolve().parent / "results"


def read_groups(name, key):
    groups = defaultdict(list)
    with (RESULTS / name).open(encoding="utf-8") as file:
        for row in csv.DictReader(file):
            groups[key(row)].append(row)
    return groups


def main():
    latency = read_groups("memlat.csv", lambda row: int(row["bytes"]))
    bandwidth = read_groups("bandwidth.csv", lambda row: (int(row["bytes"]), row["operation"]))
    sizes = sorted(latency)
    summary = []
    for size in sizes:
        fastest = min(latency[size], key=lambda row: float(row["ns"]))
        summary.append({
            "bytes": size,
            "latency_ns": float(fastest["ns"]),
            "tsc_ticks": float(fastest["tsc_ticks"]),
            "cpu_cycles": float(fastest.get("cpu_cycles", "nan")),
            "median_ns": median(float(row["ns"]) for row in latency[size]),
            "read_gb_s": max(float(row["gb_s"]) for row in bandwidth[size, "read"]),
            "write_gb_s": max(float(row["gb_s"]) for row in bandwidth[size, "write"]),
        })
    with (RESULTS / "summary.csv").open("w", newline="", encoding="utf-8") as file:
        writer = csv.DictWriter(file, fieldnames=list(summary[0]))
        writer.writeheader()
        writer.writerows(summary)

    sizes_kib = [size / 1024 for size in sizes]
    figure, axes = plt.subplots(2, 1, figsize=(10, 8), sharex=True)
    axes[0].plot(sizes_kib, [row["latency_ns"] for row in summary], "o-", label="Минимум из 3")
    axes[0].plot(sizes_kib, [row["median_ns"] for row in summary], ".--", label="Медиана")
    axes[0].set_ylabel("Задержка, нс / обращение")
    axes[0].legend()
    axes[1].plot(sizes_kib, [row["cpu_cycles"] for row in summary], "o-", label="Такты ядра (VTune)")
    axes[1].plot(sizes_kib, [row["tsc_ticks"] for row in summary], ".--", label="Такты TSC")
    axes[1].set_ylabel("Такты / обращение")
    axes[1].legend()
    axes[1].set_xlabel("Размер массива, КиБ")
    for axis in axes:
        axis.set_xscale("log", base=2)
        axis.set_yscale("log", base=2)
        axis.yaxis.set_major_formatter(ScalarFormatter())
        axis.grid(True, which="both", alpha=0.3)
    figure.tight_layout()
    figure.savefig(RESULTS / "memory-latency.svg")
    plt.close(figure)

    figure, axis = plt.subplots(figsize=(10, 5))
    for operation, label in [("read", "Чтение"), ("write", "Запись")]:
        axis.plot(sizes_kib, [row[f"{operation}_gb_s"] for row in summary], "o-", label=label)
    axis.set_xscale("log", base=2)
    axis.set_xlabel("Размер массива, КиБ")
    axis.set_ylabel("Полезные данные, ГБ/с (10⁹ байт/с)")
    axis.grid(True, which="both", alpha=0.3)
    axis.legend()
    figure.tight_layout()
    figure.savefig(RESULTS / "memory-bandwidth.svg")
    plt.close(figure)


if __name__ == "__main__":
    main()
