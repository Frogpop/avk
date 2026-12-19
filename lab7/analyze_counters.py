"""Обработка счётчиков, расчёт штрафа и числа итераций поиска."""

import argparse
import csv
import re
import statistics
from result_files import RESULTS, read_csv, read_json, write_csv, write_json

BUILDS = ("baseline", "pgo-all", "pgo-E")
EXPECTED_REGIONS = 67


def read_vtune_text(path):
    raw = path.read_bytes()
    encoding = "utf-16" if raw.startswith((b"\xff\xfe", b"\xfe\xff")) else "utf-8-sig"

    return raw.decode(encoding, errors="replace")


def load_workloads(path):
    workloads = {}
    for line in read_vtune_text(path).splitlines():
        if line.startswith("part="):
            fields = dict(re.findall(r"(\w+)=([^\s]+)", line))
            workloads[fields["part"], fields["variant"], fields["data"]] = fields

    return workloads


def event_count(event, name):
    for column, value in event.items():
        if column.endswith(":" + name):
            return float(value)

    raise ValueError(f"Hardware event not found: {name}")


def load_counter_run(session, build, expected_array_size):
    workloads = load_workloads(session / f"{build}-collect.log")
    task_file = session / f"{build}-events.csv"
    task_text = read_vtune_text(task_file)

    rows = []
    found = set()

    for event in csv.DictReader(task_text.splitlines()):
        task_name = event.get("Task Type", event.get("Task", ""))
        match = re.fullmatch(
            r"([ABDE])_(.+)_(random|constant|cycle|predictable|alternating|\d+)", task_name
        )
        if match is None:
            continue

        part, variant, dataset = match.groups()
        key = (part, variant, dataset)
        if key in found:
            raise ValueError(f"Duplicate region: {build} {key}")
        found.add(key)

        workload = workloads[key]
        operations = int(workload["operations"])
        if part == "D":
            size = 1 << int(dataset)
        elif part == "A":
            size = operations // 128
            if size != expected_array_size:
                raise ValueError("A counters and timings use different array sizes")
        else:
            size = 262144

        cycles = event_count(event, "CPU_CLK_UNHALTED.THREAD")
        misses = event_count(event, "BR_MISP_RETIRED.ALL_BRANCHES")
        rows.append({
            "build": build, "part": part, "variant": variant, "data": dataset,
            "n": size, "operations": operations, "seconds": float(workload["seconds"]),
            "cycles": cycles,
            "reference_cycles": event_count(event, "CPU_CLK_UNHALTED.REF_TSC"),
            "branch_misses": misses,
            "misses_per_op": misses / operations, "cycles_per_op": cycles / operations,
        })

    if len(found) != EXPECTED_REGIONS:
        raise ValueError(f"{build}: expected {EXPECTED_REGIONS} regions, got {len(found)}")

    return rows


def calculate_penalty(threshold_results, reference_hz):
    zero = threshold_results["0"]
    middle = threshold_results["50"]

    frequency_hz = middle["cycles"] / middle["reference_cycles"] * reference_hz
    penalty = ((middle["seconds"] - zero["seconds"]) / middle["branch_misses"]) * frequency_hz

    return {
        "formula": "Cmiss ~= ((T(P=50) - T(P=0)) / Nmiss(P=50)) * f",
        "T50_seconds": middle["seconds"], "T0_seconds": zero["seconds"],
        "Nmiss50": middle["branch_misses"], "frequency_hz": frequency_hz,
        "reference_hz": reference_hz,
        "operations_per_threshold": middle["operations"],
        "cycles_per_miss": penalty,
    }



SEED = 123456789
QUERY_COUNT = 1000000


def random_numbers():
    state = SEED
    while True:
        state ^= (state << 13) & 0xFFFFFFFF
        state ^= state >> 17
        state ^= (state << 5) & 0xFFFFFFFF
        yield state


def lower_bound_iterations(size, key):
    left, right = 0, size
    iterations = 0

    while left < right:
        iterations += 1
        middle = left + (right - left) // 2
        if 2 * middle < key:
            left = middle + 1
        else:
            right = middle

    return iterations


def count_iterations(size, query_count=QUERY_COUNT):
    numbers = random_numbers()
    total = 0
    maximum = 0

    for _ in range(query_count):
        key = next(numbers) % (2 * size + 1)
        iterations = lower_bound_iterations(size, key)
        total += iterations
        maximum = max(maximum, iterations)

    return {
        "n": size,
        "queries": query_count,
        "mean_iterations": total / query_count,
        "max_iterations": maximum,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--iterations", action="store_true", help="подсчитать только итерации поиска")
    options = parser.parse_args()
    metadata = read_json(RESULTS / "metadata.json")

    if options.iterations:
        metadata["iterations"] = [count_iterations(size) for size in metadata["binary_sizes"]]
        write_json(RESULTS / "metadata.json", metadata)
        print("Число итераций сохранено")
        return

    session_file = RESULTS / "vtune-current.txt"
    rows = []
    if session_file.exists():
        session_name = session_file.read_text(encoding="utf-8-sig").strip()
        for build in BUILDS:
            rows.extend(load_counter_run(RESULTS / session_name, build, metadata["A_N"]))
    else:
        # В counters.csv сохранены исходные циклы, промахи и время каждого участка.
        for row in read_csv(RESULTS / "counters.csv"):
            for field in ("n", "operations"):
                row[field] = int(row[field])
            for field in ("seconds", "cycles", "reference_cycles", "branch_misses", "misses_per_op", "cycles_per_op"):
                row[field] = float(row[field])
            row["misses_per_op"] = row["branch_misses"] / row["operations"]
            row["cycles_per_op"] = row["cycles"] / row["operations"]
            rows.append(row)

    write_csv(RESULTS / "counters.csv", rows, list(rows[0]))
    thresholds = {}
    for row in rows:
        if row["build"] == "baseline" and row["part"] == "A":
            thresholds[row["data"]] = row

    frequency = statistics.median(metadata["reference_frequency_hz_samples"])
    metadata["penalty"] = calculate_penalty(thresholds, frequency)
    write_json(RESULTS / "metadata.json", metadata)
    print("Счётчики и штраф сохранены")


if __name__ == "__main__":
    main()
