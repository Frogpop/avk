"""Сводные таблицы и четыре графика по исходным CSV."""

import argparse
import csv
from collections import defaultdict
import json
from pathlib import Path
from statistics import median

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parent


def read_csv(path):
    with path.open(encoding="utf-8") as file:
        return list(csv.DictReader(file))


def summarize(rows, key):
    groups = defaultdict(list)
    for row in rows:
        groups[key(row)].append(row)
    summary = []
    for group in sorted(groups):
        repetitions = groups[group]
        fastest = dict(min(repetitions, key=lambda row: float(row["ns"])))
        fastest["median_ns"] = median(float(row["ns"]) for row in repetitions)
        summary.append(fastest)
    return summary


def write_csv(path, rows):
    with path.open("w", encoding="utf-8", newline="") as file:
        writer = csv.DictWriter(file, fieldnames=list(rows[0]))
        writer.writeheader()
        writer.writerows(rows)


def finish(figure, path, preview):
    figure.tight_layout()
    figure.savefig(path)
    if preview:
        preview.mkdir(parents=True, exist_ok=True)
        figure.savefig(preview / (path.stem + ".png"), dpi=140)
    plt.close(figure)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--results", type=Path, default=ROOT / "results")
    parser.add_argument("--preview", type=Path, help="Дополнительно сохранить PNG для просмотра")
    args = parser.parse_args()
    results = args.results
    metadata = json.loads((results / "metadata.json").read_text(encoding="utf-8"))
    stride = summarize(read_csv(results / "stride.csv"), lambda row: int(row["stride"]))
    associativity = summarize(read_csv(results / "associativity.csv"),
                              lambda row: (int(row["stride"]), int(row["nodes"])))
    chains = summarize(read_csv(results / "chains.csv"),
                       lambda row: (row["mode"], int(row["chains"])))
    for row in chains:
        baseline = next(item for item in chains if item["mode"] == row["mode"] and int(item["chains"]) == 1)
        row["speedup"] = float(baseline["ns"]) / float(row["ns"])
        row["per_chain_ns"] = float(row["ns"]) * int(row["chains"])
    write_csv(results / "stride-summary.csv", stride)
    write_csv(results / "associativity-summary.csv", associativity)
    write_csv(results / "chains-summary.csv", chains)

    figure, axis = plt.subplots(figsize=(9, 5))
    axis.plot([int(row["stride"]) for row in stride], [float(row["ns"]) for row in stride], "o-", label="Минимум из 3")
    axis.plot([int(row["stride"]) for row in stride], [float(row["median_ns"]) for row in stride], ".--", label="Медиана")
    cache = next((entry for entry in metadata["caches"] if entry["level"] == "1" and entry["type"] == "Data"), None)
    if cache:
        axis.axvline(int(cache["coherency_line_size"]), color="gray", linestyle=":", label="Размер линии по sysfs")
    axis.set_xscale("log", base=2)
    axis.set_xlabel("Шаг, байт")
    axis.set_ylabel("Нс / обращение")
    axis.grid(True, alpha=0.3)
    axis.legend()
    finish(figure, results / "stride.svg", args.preview)

    line_path = results / "line-flush.csv"
    if line_path.exists():
        groups = defaultdict(list)
        for row in read_csv(line_path):
            groups[int(row["flushed"]), int(row["offset"])].append(int(row["median_ticks"]))
        control = [{"flushed": key[0], "offset": key[1], "median_ticks": median(values)}
                   for key, values in sorted(groups.items())]
        write_csv(results / "line-flush-summary.csv", control)
        figure, axis = plt.subplots(figsize=(9, 5))
        for flushed, label in ((0, "Прогретый адрес"), (1, "После clflush базового адреса")):
            points = [row for row in control if row["flushed"] == flushed]
            axis.plot([row["offset"] for row in points], [row["median_ticks"] for row in points], "o-", label=label)
        axis.set_xlabel("Смещение адреса относительно начала страницы, байт")
        axis.set_ylabel("Такты TSC, включая обвязку таймера")
        axis.grid(True, alpha=0.3)
        axis.legend()
        finish(figure, results / "line-flush.svg", args.preview)

    figure, axis = plt.subplots(figsize=(9, 5))
    for distance in (4096, 4160):
        points = [row for row in associativity if int(row["stride"]) == distance]
        axis.plot([int(row["nodes"]) for row in points], [float(row["ns"]) for row in points], "o-", label=f"Шаг {distance} байт")
    if cache:
        axis.axvline(int(cache["ways_of_associativity"]), color="gray", linestyle=":", label="Число путей по sysfs")
    axis.set_xlabel("Число адресов k")
    axis.set_ylabel("Нс / зависимая загрузка")
    axis.grid(True, alpha=0.3)
    axis.legend()
    finish(figure, results / "associativity.svg", args.preview)

    page_stats = read_csv(results / "page-stats.csv")
    final_stats = {row["mode"]: row for row in page_stats if row["phase"] == "finished"}
    coverage = 100 * int(final_stats["huge"]["anon_huge_kib"]) * 1024 / int(final_stats["huge"]["bytes"])
    labels = {"base": "Обычные страницы 4 КиБ", "huge": f"MADV_HUGEPAGE, THP {coverage:.0f}%"}
    figure, axis = plt.subplots(figsize=(9, 5))
    for mode in ("base", "huge"):
        points = [row for row in chains if row["mode"] == mode]
        axis.plot([int(row["chains"]) for row in points], [float(row["million_accesses_s"]) for row in points], "o-", label=labels[mode])
    axis.set_xscale("log", base=2)
    axis.set_xticks([1, 2, 4, 8, 16, 32], labels=["1", "2", "4", "8", "16", "32"])
    axis.set_xlabel("Независимые цепочки m")
    axis.set_ylabel("Миллионов загрузок / с")
    axis.grid(True, alpha=0.3)
    axis.legend()
    finish(figure, results / "mlp.svg", args.preview)

    figure, axis = plt.subplots(figsize=(8, 5))
    points = [next(row for row in chains if row["mode"] == mode and int(row["chains"]) == 1)
              for mode in ("base", "huge")]
    values = [float(row["ns"]) for row in points]
    bars = axis.bar([labels["base"], labels["huge"]], values, color=["#4477aa", "#ee9944"])
    axis.bar_label(bars, labels=[f"{value:.2f} нс" for value in values], padding=5)
    axis.set_ylim(0, max(values) * 1.18)
    axis.set_ylabel("Нс / загрузка, одна цепочка")
    axis.grid(True, axis="y", alpha=0.3)
    finish(figure, results / "tlb.svg", args.preview)


if __name__ == "__main__":
    main()
