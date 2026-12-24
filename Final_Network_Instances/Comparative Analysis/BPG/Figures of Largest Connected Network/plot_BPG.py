#!/usr/bin/env python3
"""
Recreate the Brazilian Power Grid (BPG) benchmark figures.

Requirements: Python 3.9+, numpy, scipy, matplotlib.
Example (run from the main BPG folder):

    python plot_BPG.py --source-data "Source Data" \
        --network-file "Brazilian_Grid_Largest_Component.txt" \
        --output-dir "Figures of Largest Connected Network"

Default paths are resolved from the script location, so running the
script directly from VS Code or another working directory works.
Place it in BPG/Figures of Largest Connected Network/ or in BPG/.
If the original largest-component TXT is absent, BPG_AT_K4/BPG_AT_K4.txt
is supported using the verified original node numbering and voltage
group mapping. The original source-data archive is also accepted.
The gray Brazil country outline is ENABLED BY DEFAULT. On the first
run, the script downloads the Natural Earth 1:50m country boundary ZIP
and caches it at ~/.cache/bpg/. Subsequent runs can use the local copy.
--boundary-zip accepts a locally downloaded Natural Earth country ZIP.
--no-boundary explicitly disables the country outline for offline use.
--download-boundary is retained for compatibility (the default).

Output: Brazilian_grid_nodes.png and Brazilian_grid_edges.png.

The benchmark TXT has no geographic feature IDs. We recover a candidate
GIS-to-node mapping by matching all 951 node types and 1,399 ordered
endpoint/voltage-group triples, rather than plotting every raw feature.
Some original line geometries are not uniquely identifiable: among
matching raw features, the first shapefile record is used consistently.
"""

import argparse
import io
import re
import struct
from collections import Counter, defaultdict
from pathlib import Path
from urllib.request import urlopen
from zipfile import ZipFile

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.collections import LineCollection
from matplotlib.lines import Line2D
from matplotlib.patches import FancyArrowPatch, PathPatch
from matplotlib.path import Path as MplPath
import numpy as np
from scipy.spatial import cKDTree

LAYERS = {
    "hydroelectric_plant": "Hydroelectric_-_Existing_Power_Plants",
    "fossil_plant": "Fossil_Thermoelectric_-_Existing_Power_Plants",
    "nuclear_plant": "Nuclear_Thermoelectric_-_Existing_Power_Plants",
    "substation": "Electrical_Substation_-_in_operation",
}
LINE_LAYER = "Transmission_Line_-_in_operation"
NODE_STYLE = {
    "hydroelectric_plant": ("Hydroelectric plants", "#1645e6", 25),
    "fossil_plant": ("Fossil thermoelectric plants", "#e31a1c", 29),
    "nuclear_plant": ("Nuclear thermoelectric plants", "#762a83", 29),
    "substation": ("Electrical substations", "#008000", 16),
}
VOLTAGE_STYLE = {
    1: ("0–200 kV", "#2845dc"),
    2: ("201–400 kV", "#198b31"),
    3: ("401–600 kV", "#ec9600"),
    4: ("601–800 kV", "#e52728"),
}
NE_NAME = "ne_50m_admin_0_countries"
NE_URL = "https://naturalearth.s3.amazonaws.com/50m_cultural/ne_50m_admin_0_countries.zip"
EXPECTED_NODES = {"hydroelectric_plant": 40, "fossil_plant": 14,
                  "nuclear_plant": 0, "substation": 897}
EXPECTED_GROUPS = {1: 2, 2: 976, 3: 416, 4: 5}


def source_bytes(source, filename):
    """Read one exact basename from an extracted folder or ZIP."""
    if source.is_dir():
        matches = [p for p in source.rglob(filename) if p.name == filename]
        if len(matches) != 1:
            raise ValueError(f"Expected one {filename} in {source}; found {len(matches)}")
        return matches[0].read_bytes()
    with ZipFile(source) as archive:
        matches = [n for n in archive.namelist()
                   if not n.startswith("__MACOSX/") and Path(n).name == filename]
        if len(matches) != 1:
            raise ValueError(f"Expected one {filename} in {source}; found {len(matches)}")
        return archive.read(matches[0])


def shape_records(blob):
    """Read 2D point, polyline and polygon records, retaining multipart geometry.

    Supports the shape types used in these EPE files and the Natural Earth
    boundary layer. Record order is preserved; no GIS dependency is needed.
    """
    if len(blob) < 100 or struct.unpack_from(">i", blob, 0)[0] != 9994:
        raise ValueError("Invalid shapefile header")
    i = 100
    while i < len(blob):
        _, words = struct.unpack_from(">ii", blob, i)
        size = 2 * words
        data = blob[i+8:i+8+size]
        if len(data) != size:
            raise ValueError("Truncated shapefile record")
        kind = struct.unpack_from("<i", data, 0)[0]
        if kind == 0:
            yield None
        elif kind == 1:
            yield np.array(struct.unpack_from("<dd", data, 4))
        elif kind in (3, 5):
            n_parts, n_points = struct.unpack_from("<ii", data, 36)
            starts = struct.unpack_from("<" + "i"*n_parts, data, 44)
            starts = (*starts, n_points)
            points = np.frombuffer(data, dtype="<f8", offset=44+4*n_parts,
                                   count=2*n_points).reshape(n_points, 2)
            yield [points[a:b].copy() for a, b in zip(starts, starts[1:])]
        else:
            raise ValueError(f"Unsupported shapefile geometry type {kind}")
        i += 8 + size


def dbf_rows(blob):
    """Read attribute records in shapefile order; keep deleted row position."""
    n = struct.unpack_from("<I", blob, 4)[0]
    header, size = struct.unpack_from("<HH", blob, 8)
    fields, offset = [], 1
    for i in range(32, header-1, 32):
        if blob[i] == 13:
            break
        descriptor = blob[i:i+32]
        name = descriptor[:11].split(b"\x00")[0].decode("ascii")
        width = descriptor[16]
        fields.append((name, offset, width))
        offset += width
    result = []
    for j in range(n):
        record = blob[header+j*size:header+(j+1)*size]
        if record[:1] == b"*":
            result.append(None)
        else:
            result.append({name: record[o:o+w].decode("utf-8", "replace").strip()
                           for name, o, w in fields})
    return result


def voltage_group(voltage):
    if not 0 <= voltage <= 800:
        raise ValueError(f"Voltage outside the benchmark classification: {voltage}")
    if voltage <= 200:
        return 1
    if voltage <= 400:
        return 2
    if voltage <= 600:
        return 3
    return 4


def read_benchmark(path):
    """Read the original numbered component or the equivalent BPG_AT_K4 file."""
    content = path.read_text(encoding="utf-8-sig")
    if "Nodes:" not in content or "Arcs by Voltage Group:" not in content:
        return read_at_benchmark(content, path)
    node_text, edge_text = content.split("Nodes:", 1)[1].split("Arcs by Voltage Group:", 1)
    nodes = {}
    for row in node_text.splitlines():
        if row.strip():
            node, kind = row.split()
            if int(node) in nodes:
                raise ValueError(f"Duplicate benchmark node {node}")
            nodes[int(node)] = kind
    edges, group = [], None
    for row in edge_text.splitlines():
        row = row.strip()
        match = re.fullmatch(r"Group([1-4]):", row)
        if match:
            group = int(match.group(1))
        elif re.fullmatch(r"\d+\s+\d+", row):
            a, b = map(int, row.split())
            if group is None or a not in nodes or b not in nodes:
                raise ValueError(f"Invalid benchmark edge: {row}")
            edges.append((a, b, group))
    if set(nodes) != set(range(951)) or any(
            Counter(nodes.values())[k] != n for k, n in EXPECTED_NODES.items()):
        raise ValueError("Unexpected benchmark node IDs or node class counts")
    if len(edges) != 1399 or Counter(g for a,b,g in edges) != EXPECTED_GROUPS:
        raise ValueError("Unexpected benchmark edge counts")
    return nodes, edges


def read_at_benchmark(content, path):
    """Recover the original numbering and voltage groups from BPG_AT_K4.

    The original BPG numbering is hydro 0..39, fossil 40..53, and
    substations 54..950. The supplied AT file preserves this numbering
    and all line rows, but orders classes by size for code execution.
    """
    if not re.search(r"^Classes\s+4\s*$", content, re.M):
        raise ValueError(f"Unsupported benchmark format: {path}. Use the original "
                         "Brazilian_Grid_Largest_Component.txt or BPG_AT_K4.txt.")
    # AT file groups 1,2,3,4 are original voltage groups 1,4,3,2.
    original_group = {1: 1, 2: 4, 3: 3, 4: 2}
    nodes = {i: ("hydroelectric_plant" if i < 40 else
                 "fossil_plant" if i < 54 else "substation")
             for i in range(951)}
    edges, current = [], None
    for line in content.splitlines():
        line = line.strip()
        match = re.fullmatch(r"Group([1-4])", line)
        if match:
            current = original_group[int(match.group(1))]
        elif re.fullmatch(r"\d+\s+\d+", line):
            u, v = map(int, line.split())
            if current is None or u not in nodes or v not in nodes:
                raise ValueError(f"Invalid BPG_AT_K4 edge: {line}")
            edges.append((u, v, current))
    if len(edges) != 1399 or Counter(g for _, _, g in edges) != EXPECTED_GROUPS:
        raise ValueError("BPG_AT_K4 does not match the expected original voltage counts")
    if {i for u,v,_ in edges for i in (u,v)} != set(nodes):
        raise ValueError("BPG_AT_K4 does not contain all original numbered nodes")
    print("Using BPG_AT_K4.txt; restored original voltage-group numbering.")
    return nodes, edges


def largest_component(n, pairs):
    adjacency = [set() for _ in range(n)]
    for a, b in pairs:
        if a != b:
            adjacency[a].add(b)
            adjacency[b].add(a)
    visited, largest = set(), set()
    for node in range(n):
        if node in visited:
            continue
        component, stack = {node}, [node]
        visited.add(node)
        while stack:
            for other in adjacency[stack.pop()] - visited:
                visited.add(other)
                component.add(other)
                stack.append(other)
        if len(component) > len(largest):
            largest = component
    return largest


def load_gis(source):
    # Layer order follows the numbered benchmark's node-type order.
    coordinates, types = [], []
    for kind, layer in LAYERS.items():
        records = list(shape_records(source_bytes(source, layer+".shp")))
        if any(not isinstance(row, np.ndarray) or row.shape != (2,) for row in records):
            raise ValueError(f"Unexpected point geometry in {layer}")
        coordinates.extend(records)
        types.extend([kind]*len(records))
    lines = list(shape_records(source_bytes(source, LINE_LAYER+".shp")))
    table = dbf_rows(source_bytes(source, LINE_LAYER+".dbf"))
    if len(lines) != len(table):
        raise ValueError("GIS line shapes and attribute rows disagree")
    voltages = [float(row["Tensao"]) for row in table]
    endpoints = np.asarray([(parts[0][0], parts[-1][-1]) for parts in lines])
    coordinates = np.asarray(coordinates)
    # Use the original SIRGAS 2000 geographic coordinates (degrees).
    # The nearest-point hypothesis is verified against every benchmark edge.
    _, pairs = cKDTree(coordinates).query(endpoints)
    return coordinates, types, lines, voltages, pairs


def recover_mapping(nodes, edges, coordinates, types, lines, voltages, pairs):
    """Match all benchmark endpoint/voltage triples to GIS records.

    The nearest-endpoint candidate graph has a 952-node component. Test
    omissions of the one excess hydroelectric feature; preserve original
    shapefile feature order within each type. Require one uniquely matching
    mapping and reject any result with missing or misclassified edges.
    """
    component = largest_component(len(coordinates), pairs)
    observed = Counter(types[i] for i in component)
    excess = observed - Counter(nodes.values())
    if len(component) == len(nodes) and not excess:
        candidates = [None]
    elif len(component) == len(nodes)+1 and sum(excess.values()) == 1:
        extra_type = next(iter(excess))
        candidates = [i for i in sorted(component) if types[i] == extra_type]
    else:
        raise ValueError(f"Unexpected nearest-endpoint candidate composition: {observed}")

    target = Counter(edges)
    groups = [voltage_group(v) for v in voltages]
    solutions = []
    for omit in candidates:
        retained = sorted(component - ({omit} if omit is not None else set()))
        if len(retained) != len(nodes):
            continue
        if any(types[old] != nodes[new] for new, old in enumerate(retained)):
            continue
        index = {old: new for new, old in enumerate(retained)}
        matching = defaultdict(list)
        for i, (a, b) in enumerate(pairs):
            if a == b or a not in index or b not in index:
                continue
            key = (index[a], index[b], groups[i])
            if key in target:
                matching[key].append(i)
        if all(len(matching[k]) >= count for k, count in target.items()):
            solutions.append((retained, matching, omit))

    if len(solutions) != 1:
        raise ValueError(f"Expected a unique fully matching mapping; found {len(solutions)}. "
                         "Check the source archive and original benchmark file.")
    retained, matching, omit = solutions[0]
    selected, consumed = [], Counter()
    for key in edges:
        # Deterministic first unused raw feature matching the exact triple.
        raw_id = matching[key][consumed[key]]
        consumed[key] += 1
        selected.append(raw_id)
    assert len(selected) == 1399 and len(set(selected)) == 1399
    ambiguous = sum(len(matching[key]) > target[key] for key in target)
    print(f"Nearest-endpoint GIS component: {len(component)} points")
    print("Unique matching 951-node mapping found.")
    print(f"Verified benchmark line records: {len(edges)} / 1399")
    print(f"Records with multiple matching raw geometries: {ambiguous}")
    return coordinates[retained], selected


def brazil_boundary(path):
    """Read Brazil's polygons from a local Natural Earth country ZIP."""
    with ZipFile(path) as z:
        shapes = [n for n in z.namelist() if n.endswith(".shp") and not n.startswith("__MACOSX")]
        if len(shapes) != 1:
            raise ValueError("Supply the Natural Earth Admin 0 Countries shapefile ZIP")
        name = shapes[0]
        polygons = list(shape_records(z.read(name)))
        table = dbf_rows(z.read(name[:-4]+".dbf"))
    if len(polygons) != len(table):
        raise ValueError("Boundary shapefile attributes do not match its geometry")
    brazil = []
    for shape, attrs in zip(polygons, table):
        if attrs and any(attrs.get(k, "").upper() in ("BRA", "BRAZIL")
                         for k in ("ADMIN", "SOVEREIGNT", "ADM0_A3", "ISO_A3", "NAME", "NAME_LONG")):
            brazil.extend(shape or [])
    if not brazil:
        raise ValueError("Brazil was not found in the boundary dataset")
    return brazil


def add_boundary(ax, rings):
    if not rings:
        return
    vertices, codes = [], []
    for ring in rings:
        if not np.array_equal(ring[0], ring[-1]):
            ring = np.vstack([ring, ring[0]])
        vertices.extend(ring)
        codes.extend([MplPath.MOVETO] + [MplPath.LINETO]*(len(ring)-2) + [MplPath.CLOSEPOLY])
    ax.add_patch(PathPatch(MplPath(vertices, codes), facecolor="#d0d0d0",
                           edgecolor="black", linewidth=0.8, zorder=0))


def make_axes(title, xy, selected_parts, rings):
    fig, ax = plt.subplots(figsize=(11, 10.5), layout="constrained")
    add_boundary(ax, rings)
    extent = np.vstack([xy, *selected_parts, *rings])
    lo, hi = extent.min(axis=0), extent.max(axis=0)
    pad = (hi-lo)*0.05 + 0.1
    ax.set_xlim(lo[0]-pad[0], hi[0]+pad[0])
    ax.set_ylim(lo[1]-pad[1], hi[1]+pad[1])
    ax.set_aspect("equal", adjustable="box")
    ax.set_xlabel("Longitude")
    ax.set_ylabel("Latitude")
    ax.set_title(title, fontsize=18)
    ax.set_xticks([])
    ax.set_yticks([])
    if rings:
        ax.text(0.99, 0.01, "Boundary: Natural Earth", transform=ax.transAxes,
                fontsize=7, ha="right", va="bottom", color="#555555")
    return fig, ax


def save(fig, path):
    fig.savefig(path, dpi=250, bbox_inches="tight", facecolor="white")
    plt.close(fig)
    print(f"Saved {path}")


def main():
    # The script is normally saved in BPG/Figures of Largest Connected Network/.
    # Do not use the terminal's current working directory for default paths.
    script_dir = Path(__file__).resolve().parent
    bpg_root = (script_dir.parent if script_dir.name == "Figures of Largest Connected Network"
                else script_dir)
    source_folder = bpg_root / "Source Data"
    default_source = source_folder if source_folder.exists() else bpg_root / "Source Data.zip"
    network_candidates = (
        bpg_root / "Brazilian_Grid_Largest_Component.txt",
        source_folder / "Brazilian_Grid_Largest_Component.txt",
        bpg_root / "BPG_AT_K4" / "BPG_AT_K4.txt",
    )
    default_network = next((p for p in network_candidates if p.is_file()), network_candidates[0])
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source-data", type=Path, default=default_source)
    parser.add_argument("--network-file", type=Path, default=default_network)
    parser.add_argument("--output-dir", type=Path,
                        default=bpg_root / "Figures of Largest Connected Network")
    parser.add_argument("--boundary-zip", type=Path,
                        help="Local Natural Earth 1:50m Admin 0 Countries ZIP")
    map_options = parser.add_mutually_exclusive_group()
    map_options.add_argument("--download-boundary", dest="use_boundary",
                             action="store_true",
                             help="Enable the gray Brazil outline (default)")
    map_options.add_argument("--no-boundary", dest="use_boundary",
                             action="store_false",
                             help="Disable the country outline for offline plotting")
    parser.set_defaults(use_boundary=True)
    parser.add_argument("--bidirectional-arrows", action="store_true",
                        help="Show two arrowheads per physical link in the node figure")
    args = parser.parse_args()
    if not args.source_data.exists():
        parser.error(f"Source data not found: {args.source_data}. "
                     "Place Source Data or Source Data.zip in the BPG folder, "
                     "or supply --source-data.")
    if not args.network_file.is_file():
        parser.error("Benchmark file not found. Checked default locations:\n  "
                     + "\n  ".join(str(p) for p in network_candidates)
                     + f"\nRequested file: {args.network_file}. "
                     "Supply --network-file with the actual path if needed.")
    args.output_dir.mkdir(parents=True, exist_ok=True)

    nodes, edges = read_benchmark(args.network_file)
    coords, types, raw_lines, volts, pairs = load_gis(args.source_data)
    xy, selected = recover_mapping(nodes, edges, coords, types, raw_lines, volts, pairs)

    boundary = None
    if args.use_boundary:
        boundary = args.boundary_zip
        if boundary is None:
            zip_name = NE_NAME + ".zip"
            cache = Path.home() / ".cache" / "bpg" / zip_name
            candidates = (args.output_dir / zip_name, bpg_root / zip_name,
                          source_folder / zip_name, cache)
            boundary = next((p for p in candidates if p.is_file()), cache)
            if not boundary.is_file():
                print("Downloading Natural Earth country outline...")
                try:
                    with urlopen(NE_URL, timeout=45) as response:
                        payload = response.read()
                    # Validate the downloaded archive before caching it.
                    with ZipFile(io.BytesIO(payload)) as z:
                        if z.testzip() is not None:
                            raise ValueError("Corrupted boundary archive")
                    boundary.parent.mkdir(parents=True, exist_ok=True)
                    boundary.write_bytes(payload)
                except Exception as exc:
                    raise RuntimeError(
                        f"Could not download the country boundary. Download the ZIP manually from "
                        f"{NE_URL}, put it in the Figures of Largest Connected Network folder "
                        "or provide --boundary-zip. Use --no-boundary only if you want a plot "
                        "without the gray outline.") from exc
        print(f"Using country outline: {boundary}")
    rings = brazil_boundary(boundary) if boundary is not None else []

    segments = [part for feature in selected for part in raw_lines[feature]]
    # Plot the 1,399 benchmark records, with their original voltage classes.
    fig, ax = make_axes("Brazilian Electrical Transmission Lines by Voltage Group (kV)",
                        xy, segments, rings)
    handles = []
    for group, (label, color) in VOLTAGE_STYLE.items():
        indices = [selected[i] for i, e in enumerate(edges) if e[2] == group]
        parts = [p for j in indices for p in raw_lines[j]]
        ax.add_collection(LineCollection(parts, colors=color, linewidths=0.85,
                                         alpha=0.95, zorder=2))
        handles.append(Line2D([0],[0], color=color, lw=1.7,
                              label=f"Group{group} ({label}): {len(indices)}"))
    ax.scatter(xy[:,0], xy[:,1], s=8, color="black", linewidths=0, zorder=3)
    ax.legend(handles=handles, title="Voltage groups", loc="upper left",
              fontsize=10, framealpha=0.95)
    save(fig, args.output_dir / "Brazilian_grid_edges.png")

    # Node classification uses straight links for clarity (like the reference).
    # Optional double-headed arrows indicate the symmetric directed 2T form.
    title = ("Brazilian Grid Network (Bidirected Representation)"
             if args.bidirectional_arrows else "Brazilian Grid Network by Node Type")
    fig, ax = make_axes(title, xy, segments, rings)
    links = [(xy[a], xy[b]) for a,b,_ in edges]
    if args.bidirectional_arrows:
        for a,b in links:
            ax.add_patch(FancyArrowPatch(a,b,arrowstyle="<->", color="#929292",
                                         linewidth=0.38, mutation_scale=4,
                                         shrinkA=2.4, shrinkB=2.4,
                                         alpha=0.65, zorder=1))
    else:
        ax.add_collection(LineCollection(links, colors="#929292",
                                         linewidths=0.45, alpha=0.65, zorder=1))
    # Put substations below plant markers so rare classes remain visible.
    handles = []
    for kind in ("substation", "hydroelectric_plant", "fossil_plant", "nuclear_plant"):
        label, color, size = NODE_STYLE[kind]
        indices = [i for i in range(len(nodes)) if nodes[i] == kind]
        if not indices:
            continue
        ax.scatter(xy[indices,0],xy[indices,1],s=size,color=color,
                   linewidths=0.2,edgecolors="white",zorder=3 if kind=="substation" else 4)
        handles.append(Line2D([0],[0],marker="o",color="none",markerfacecolor=color,
                              markeredgecolor="none",markersize=7,
                              label=f"{label} ({len(indices)})"))
    # Legend order: hydro, fossil, substation (nuclear has zero nodes).
    ax.legend(handles=handles[1:]+handles[:1], loc="upper right", fontsize=10,
              title="Node types",framealpha=0.95)
    save(fig, args.output_dir / "Brazilian_grid_nodes.png")


if __name__ == "__main__":
    main()
