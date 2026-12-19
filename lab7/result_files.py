"""Чтение файлов результатов и расчёт медиан."""

import csv
import json
import statistics
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent
RESULTS = ROOT / "results"
CASE_FIELDS = ("part", "variant", "data", "n", "param")


def read_csv(path):
    with Path(path).open(encoding="utf-8-sig", newline="") as source:
        return list(csv.DictReader(source))


def write_csv(path, rows, columns):
    with Path(path).open("w", encoding="utf-8", newline="") as destination:
        writer = csv.DictWriter(destination, fieldnames=columns)
        writer.writeheader()
        writer.writerows(rows)


def read_json(path):
    return json.loads(Path(path).read_text(encoding="utf-8"))


def write_json(path, data):
    Path(path).write_text(json.dumps(data, ensure_ascii=False, indent=2), encoding="utf-8")


def timing_medians(build="baseline"):
    samples = defaultdict(list)
    for row in read_csv(RESULTS / "timings.csv"):
        if row["build"] == build:
            key = tuple(row[field] for field in CASE_FIELDS)
            samples[key].append(float(row["ns_per_op"]))

    return {key: statistics.median(values) for key, values in samples.items()}
