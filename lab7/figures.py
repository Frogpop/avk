"""Построение трёх графиков в SVG без сторонних пакетов."""

import html
import math

from result_files import RESULTS, timing_medians

COLORS = ("#1565c0", "#d84315", "#2e7d32", "#7b1fa2")


def draw_figure(filename, panels, logarithmic=False, bars=False):
    height = 330 * len(panels)
    elements = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="960" height="{height}">',
        '<rect width="100%" height="100%" fill="white"/>',
    ]

    def label(x, y, value, size=13):
        text = html.escape(str(value))
        elements.append(
            f'<text x="{x}" y="{y}" font-size="{size}" ' f'font-family="sans-serif">{text}</text>'
        )

    for panel_index, (title, series) in enumerate(panels):
        left, top = 80, 45 + panel_index * 330
        width, plot_height = 650, 220
        all_points = [point for _, points in series for point in points]
        x_values = sorted({x for x, _ in all_points})
        maximum_y = max(y for _, y in all_points) * 1.12 or 1
        axis_values = [math.log2(x) if logarithmic else x for x in x_values]

        def x_position(value):
            if bars:
                return left + (x_values.index(value) + 0.5) * width / len(x_values)

            coordinate = math.log2(value) if logarithmic else value
            span = max(axis_values) - min(axis_values) or 1
            return left + (coordinate - min(axis_values)) / span * width

        def y_position(value):
            return top + plot_height * (1 - value / maximum_y)

        label(left, top - 18, title, size=17)
        label(10, top - 8, "ns/op")
        for tick in range(6):
            value = tick * maximum_y / 5
            position = y_position(value)
            elements.append(f'<path d="M{left},{position}h{width}" stroke="#ddd"/>')
            label(10, position + 4, f"{value:.2f}")

        for value in x_values:
            if len(x_values) <= 12 or value % 10 == 0:
                label(x_position(value) - 12, top + plot_height + 23, value)

        for series_index, (name, points) in enumerate(series):
            color = COLORS[series_index % len(COLORS)]
            label(755, top + series_index * 22, name)
            elements.append(
                f'<rect x="738" y="{top + series_index * 22 - 10}" '
                f'width="10" height="10" fill="{color}"/>'
            )

            if bars:
                bar_width = width / len(x_values) / (len(series) + 1)
                for x, y in points:
                    offset = (series_index - len(series) / 2) * bar_width
                    elements.append(
                        f'<rect x="{x_position(x) + offset}" y="{y_position(y)}" '
                        f'width="{bar_width - 2}" height="{plot_height * y / maximum_y}" '
                        f'fill="{color}"/>'
                    )
            else:
                coordinates = " ".join(f"{x_position(x)},{y_position(y)}" for x, y in points)
                elements.append(
                    f'<polyline points="{coordinates}" fill="none" '
                    f'stroke="{color}" stroke-width="2"/>'
                )

    elements.append("</svg>")
    (RESULTS / filename).write_text("\n".join(elements), encoding="utf-8")


def main():
    medians = {}
    for key, value in timing_medians().items():
        part, variant, dataset, size, parameter = key
        medians[part, variant, dataset, int(size), int(parameter)] = value

    threshold_panels = []
    for size in (1000000, 1000):
        for dataset in ("random", "sorted"):
            series = []
            for variant in ("if", "ternary", "multiply", "all"):
                points = [(p, medians["A", variant, dataset, size, p]) for p in range(0, 101, 5)]
                series.append((variant, points))
            threshold_panels.append((f"A: {dataset}, N={size}; X = P", series))
    draw_figure("branch-time.svg", threshold_panels)

    small_panels = []
    for function in ("abs", "relu", "max"):
        series = []
        for variant in ("if", "ternary", "mask"):
            points = []
            for index, dataset in enumerate(("random", "predictable", "alternating")):
                points.append((index, medians["B", function + "_" + variant, dataset, 262144, 0]))
            series.append((variant, points))
        title = f"B: {function}; 0=random, 1=predictable, 2=alternating"
        small_panels.append((title, series))
    draw_figure("small-branches.svg", small_panels, bars=True)

    series = []
    for variant in ("branchy", "branchless", "prefetch", "eytzinger"):
        points = []
        for power in range(10, 23, 2):
            size = 1 << power
            points.append((size, medians["D", variant, "random", size, power]))
        series.append((variant, points))
    draw_figure("binary-search.svg", [("D: X = array elements (log2)", series)], logarithmic=True)


if __name__ == "__main__":
    main()
