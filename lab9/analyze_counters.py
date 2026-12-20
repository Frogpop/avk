"""Сопоставление аппаратных счётчиков VTune и измеренных ITT-участков."""

import argparse
import csv
import io
import json
from pathlib import Path
import re

from run import BUILD, LATENCY_HEADER, RESULTS, array_sizes, plot_results


def read_text(path):
    raw = path.read_bytes()
    encoding = "utf-16" if raw.startswith((b"\xff\xfe", b"\xfe\xff")) else "utf-8-sig"
    return raw.decode(encoding)


def event_value(row, event_name):
    for column, value in row.items():
        if column and (column == event_name or column.endswith(":" + event_name)):
            if not value:
                raise ValueError(f"VTune has no samples for {row.get('Task Type')}; recollect this size")
            return float(value)
    raise ValueError(f"VTune event not found: {event_name}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--session", type=Path, nargs="+", required=True)
    parser.add_argument("--quick", action="store_true")
    args = parser.parse_args()
    destination = BUILD / "quick-vtune" if args.quick else RESULTS
    destination.mkdir(exist_ok=True)

    measurements = []
    events = {}
    for session in args.session:
        new_measurements = []
        for line in read_text(session / "collect.log").splitlines():
            if re.fullmatch(r"\d+,\d+,\d+,[\d.]+,[\d.]+,[\d.]+,lat_\d+_\d+_\d+", line.strip()):
                values = next(csv.reader([line.strip()]))
                measurement = dict(zip(LATENCY_HEADER, values))
                measurement["source_session"] = session.name
                new_measurements.append(measurement)
        # Дополнительная сессия заменяет все повторы только переснятых размеров.
        new_sizes = {int(row["bytes"]) for row in new_measurements}
        measurements = [row for row in measurements if int(row["bytes"]) not in new_sizes]
        measurements.extend(new_measurements)
        events = {name: row for name, row in events.items()
                  if int(name.split("_")[1]) not in new_sizes}
        for row in csv.DictReader(io.StringIO(read_text(session / "events.csv"))):
            name = row.get("Task Type", row.get("Task", ""))
            if not name.startswith("lat_"):
                continue
            if name in events:
                raise ValueError(f"Duplicate task: {name}")
            row["collection_session"] = session.name
            events[name] = row

    sizes = array_sizes(args.quick)
    expected = {(size, repeat) for size in sizes for repeat in range(3)}
    found = [(int(row["bytes"]), int(row["repeat"])) for row in measurements]
    if set(found) != expected or len(found) != len(expected):
        raise ValueError(f"Expected {len(expected)} measurements, found {len(found)}")
    measurements.sort(key=lambda row: (int(row["bytes"]), int(row["repeat"])))

    counters = []
    for measurement in measurements:
        event = events[measurement["task"]]
        cycles = event_value(event, "CPU_CLK_UNHALTED.THREAD")
        if cycles <= 0 or not 0.2 <= float(measurement["seconds"]) <= 1:
            raise ValueError(f"Invalid measurement: {measurement}")
        steps = int(measurement["steps"])
        measurement["cpu_cycles"] = cycles / steps
        counters.append({
            "task": measurement["task"], "bytes": measurement["bytes"],
            "repeat": measurement["repeat"], "steps": steps,
            "seconds": measurement["seconds"], "cycles": cycles,
            "cycles_per_access": cycles / steps, "source_session": measurement["source_session"],
        })

    for name, rows, header in [
        ("memlat.csv", measurements, LATENCY_HEADER + ["source_session", "cpu_cycles"]),
        ("counters.csv", counters, list(counters[0])),
    ]:
        with (destination / name).open("w", encoding="utf-8", newline="") as file:
            writer = csv.DictWriter(file, fieldnames=header)
            writer.writeheader()
            writer.writerows(rows)
    # Экспорт событий остаётся рядом со сводкой; база VTune нужна только для нового отчёта.
    with (destination / "vtune-events.csv").open("w", encoding="utf-8", newline="") as file:
        writer = csv.DictWriter(file, fieldnames=list(next(iter(events.values()))))
        writer.writeheader()
        writer.writerows(events.values())
    if not args.quick:
        metadata_path = RESULTS / "metadata.json"
        metadata = json.loads(metadata_path.read_text(encoding="utf-8"))
        metadata["latency_source"] = "Native Windows; VTune runsa, ITT tasks"
        metadata["vtune"] = {
            "version": read_text(args.session[-1] / "version.txt").strip(),
            "event": "CPU_CLK_UNHALTED.THREAD", "sampling_period": 1000003,
            "task_count": len(counters), "sessions": [session.name for session in args.session],
            "method": "Sampled event estimate / exact number of dependent loads",
            "collection_log": "vtune-collection.txt",
        }
        metadata_path.write_text(json.dumps(metadata, ensure_ascii=False, indent=2), encoding="utf-8")
        (RESULTS / "vtune-collection.txt").write_text(
            "\n".join("Session: " + session.name + "\n" + read_text(session / "collect.log")
                      for session in args.session), encoding="utf-8")
        plot_results()
    print(f"Validated {len(counters)} VTune tasks: {destination}")


if __name__ == "__main__":
    main()
