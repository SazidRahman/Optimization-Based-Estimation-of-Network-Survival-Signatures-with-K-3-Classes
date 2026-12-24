#!/usr/bin/env python3
"""Reproduce the two European Substation Network (ESN) benchmark figures.

Requires Python 3.9+ and matplotlib 3.6+. Run:
    python plot_ESN.py --data-dir "Source Data" --output-dir "Figures"

The input directory must contain buses_raw.csv, buses_refined.csv,
lines_refined.csv, and lines_raw(1).csv (or lines_raw.csv).
No network access, GIS library, or basemap tiles are required.
"""

import argparse
import csv
import math
from collections import Counter, defaultdict
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.collections import LineCollection
from matplotlib.lines import Line2D

REGIONS = {
    "Group1": ("Western Europe", "#9e0142"),
    "Group2": ("Central Europe", "#f98e52"),
    "Group3": ("Eastern Europe", "#5e4fa2"),
    "Group4": ("Southern Europe", "#1b9e77"),
}
LENGTH_CLASSES = {
    1: ("L ≤ 25 km", "#1f77b4"),
    2: ("25 < L ≤ 50 km", "#2ca02c"),
    3: ("50 < L < 75 km", "#a65628"),
    4: ("L ≥ 75 km", "#984ea3"),
}
BACKGROUND = "#b5d8e2"


def read_csv(path):
    with path.open(encoding="utf-8-sig", newline="") as f:
        return list(csv.DictReader(f))


def read_raw_lines(path):
    """The original WKT is single-quoted and internally comma-separated.

    Split only the eight delimiters preceding geometry. This preserves
    every vertex instead of treating geometry coordinates as CSV fields.
    """
    with path.open(encoding="utf-8-sig") as f:
        fields = next(f).rstrip("\r\n").split(",")
        expected = [
            "line_id", "bus0", "bus1", "voltage", "circuits", "length",
            "underground", "under_construction", "geometry",
        ]
        if fields != expected:
            raise ValueError(f"Unexpected raw line header: {fields}")
        rows = []
        for number, line in enumerate(f, start=2):
            if not line.strip():
                continue
            values = line.rstrip("\r\n").split(",", 8)
            if len(values) != len(fields):
                raise ValueError(f"Malformed raw line at row {number}")
            rows.append(dict(zip(fields, values)))
        return rows


def parse_linestring(text):
    """Parse full 2D WKT LINESTRING into (longitude, latitude) vertices."""
    text = text.strip().strip("'").strip('"').strip()
    head, opening, remainder = text.partition("(")
    if head.strip().upper() != "LINESTRING" or not opening or not remainder.endswith(")"):
        raise ValueError(f"Incomplete or unsupported geometry: {text[:100]}")
    vertices = []
    for point in remainder[:-1].split(","):
        xy = point.strip().split()
        if len(xy) != 2:
            raise ValueError(f"Expected 2D coordinates: {point}")
        x, y = map(float, xy)
        if not math.isfinite(x) or not math.isfinite(y):
            raise ValueError("Nonfinite geometry coordinate")
        vertices.append((x, y))
    if len(vertices) < 2:
        raise ValueError("LINESTRING requires at least two vertices")
    return vertices


def edge_class(length_m):
    # Use the recorded length, not the distance between plotted endpoints.
    km = float(length_m) / 1000.0
    if not math.isfinite(km) or km < 0:
        raise ValueError(f"Invalid transmission-line length: {length_m}")
    if km <= 25:
        return 1
    if km <= 50:
        return 2
    if km < 75:
        return 3
    return 4


def components(bus_ids, lines):
    """Find connected components using undirected adjacency."""
    graph = {bus: set() for bus in bus_ids}
    for line in lines:
        u, v = line["bus0"], line["bus1"]
        if u not in graph or v not in graph:
            raise ValueError(f"Line {line['line_id']} refers to an unknown bus")
        graph[u].add(v)
        graph[v].add(u)
    visited = set()
    result = []
    for bus in graph:
        if bus in visited:
            continue
        current = {bus}
        visited.add(bus)
        stack = [bus]
        while stack:
            for neighbor in graph[stack.pop()] - visited:
                visited.add(neighbor)
                current.add(neighbor)
                stack.append(neighbor)
        result.append(current)
    return sorted(result, key=len, reverse=True)


def unique_by(rows, key):
    result = {}
    for row in rows:
        k = row[key]
        if k in result:
            raise ValueError(f"Duplicate {key}: {k}")
        result[k] = row
    return result


def setup_axes(buses, segments, title):
    fig, ax = plt.subplots(figsize=(12, 8), layout="constrained", facecolor="white")
    ax.set_facecolor(BACKGROUND)
    xs = [float(bus["x"]) for bus in buses]
    ys = [float(bus["y"]) for bus in buses]
    for segment in segments:
        xs.extend(x for x, _ in segment)
        ys.extend(y for _, y in segment)
    dx, dy = max(xs) - min(xs), max(ys) - min(ys)
    pad_x, pad_y = max(0.4, 0.06 * dx), max(0.4, 0.06 * dy)
    ax.set_xlim(min(xs) - pad_x, max(xs) + pad_x)
    ax.set_ylim(min(ys) - pad_y, max(ys) + pad_y)
    # Same scale in longitude and latitude degrees, like the examples.
    ax.set_aspect("equal", adjustable="box")
    ax.set_xlabel("Longitude (°)", fontsize=12)
    ax.set_ylabel("Latitude (°)", fontsize=12)
    ax.set_title(title, fontsize=17, pad=12)
    return fig, ax


def save_figure(fig, path):
    fig.savefig(path, dpi=250, bbox_inches="tight", facecolor=fig.get_facecolor())
    plt.close(fig)
    print(f"Saved {path}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--data-dir", type=Path, default=Path("."))
    parser.add_argument("--output-dir", type=Path, default=Path("."))
    parser.add_argument("--raw-lines", type=Path,
                        help="Optional explicit path to the raw line CSV")
    args = parser.parse_args()
    root = args.data_dir
    raw_line_path = args.raw_lines
    if raw_line_path is None:
        raw_line_path = root / "lines_raw(1).csv"
        if not raw_line_path.exists():
            raw_line_path = root / "lines_raw.csv"

    buses_raw = read_csv(root / "buses_raw.csv")
    buses = read_csv(root / "buses_refined.csv")
    lines = read_csv(root / "lines_refined.csv")
    lines_raw = read_raw_lines(raw_line_path)

    bus_index = unique_by(buses, "bus_id")
    raw_bus_index = unique_by(buses_raw, "bus_id")
    raw_line_index = unique_by(lines_raw, "line_id")
    line_index = unique_by(lines, "line_id")

    raw_components = components(raw_bus_index, lines_raw)
    largest = raw_components[0]
    raw_largest_line_ids = {
        line["line_id"] for line in lines_raw
        if line["bus0"] in largest and line["bus1"] in largest
    }
    if set(bus_index) != largest or set(line_index) != raw_largest_line_ids:
        raise ValueError("Refined CSVs do not match the largest raw component")
    if len(buses) != 845 or len(lines) != 1099:
        raise ValueError(f"Unexpected ESN benchmark size: {len(buses)}, {len(lines)}")

    region_counts = Counter()
    for bus in buses:
        group = bus["group"]
        if group not in REGIONS or bus["region"] != REGIONS[group][0]:
            raise ValueError(f"Unexpected bus classification: {group}, {bus['region']}")
        for field in ("x", "y"):
            if float(bus[field]) != float(raw_bus_index[bus["bus_id"]][field]):
                raise ValueError(f"Refined bus coordinates differ from raw: {bus['bus_id']}")
        region_counts[group] += 1

    segments, by_length = [], defaultdict(list)
    for line in lines:
        # The refined geometry field is truncated; recover the full WKT
        # from the original record using the unique source line_id.
        original = raw_line_index[line["line_id"]]
        for field in ("bus0", "bus1"):
            if line[field] != original[field]:
                raise ValueError(f"Endpoint mismatch on line {line['line_id']}")
        if not math.isclose(float(line["length"]), float(original["length"]),
                            rel_tol=1e-12, abs_tol=1e-9):
            raise ValueError(f"Length mismatch on line {line['line_id']}")
        polyline = parse_linestring(original["geometry"])
        segments.append(polyline)
        by_length[edge_class(line["length"])].append(polyline)

    # A display may show overlapping lines, but every input record,
    # including repeated endpoint pairs, is included independently.
    assert sum(map(len, by_length.values())) == len(lines)
    assert sum(region_counts.values()) == len(buses)
    print(f"Raw network: {len(buses_raw)} buses, {len(lines_raw)} line records, "
          f"{len(raw_components)} undirected connected components")
    print(f"Largest component: {len(buses)} buses, {len(lines)} line records")
    print("Node groups:", dict(region_counts))
    print("Length classes:", {c: len(by_length[c]) for c in LENGTH_CLASSES})

    args.output_dir.mkdir(parents=True, exist_ok=True)

    # Figure 1: node classes, with neutral transmission lines.
    fig, ax = setup_axes(buses, segments,
                         "European Substation Network – Geographic Node Classes")
    ax.add_collection(LineCollection(segments, colors="#687985",
                                     linewidths=0.55, alpha=0.70, zorder=1))
    for group, (name, color) in REGIONS.items():
        members = [row for row in buses if row["group"] == group]
        ax.scatter([float(r["x"]) for r in members],
                   [float(r["y"]) for r in members],
                   s=22, color=color, edgecolors="white", linewidths=0.22,
                   zorder=3, label=f"{name} ({len(members)})")
    ax.legend(title="Geographic region", loc="upper left", framealpha=0.94,
              fontsize=10, title_fontsize=11)
    save_figure(fig, args.output_dir / "ESN_nodes.png")

    # Figure 2: length classes, with small neutral bus markers.
    fig, ax = setup_axes(buses, segments,
                         "European Substation Network – Transmission Line Lengths")
    handles = []
    for group, (label, color) in LENGTH_CLASSES.items():
        ax.add_collection(LineCollection(by_length[group], colors=color,
                                         linewidths=1.1, alpha=0.95, zorder=2))
        handles.append(Line2D([0], [0], color=color, lw=2,
                              label=f"{label} ({len(by_length[group])})"))
    ax.scatter([float(r["x"]) for r in buses],
               [float(r["y"]) for r in buses],
               s=6, color="#23394a", alpha=0.75, linewidths=0, zorder=3)
    ax.legend(handles=handles, title="Line length", loc="upper left",
              framealpha=0.94, fontsize=10, title_fontsize=11)
    save_figure(fig, args.output_dir / "ESN_edges.png")


if __name__ == "__main__":
    main()
