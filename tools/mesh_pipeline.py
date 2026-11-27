#!/usr/bin/env python3
"""Validate legacy VTK/VTU tetra meshes and write an oriented ASCII VTU."""

from __future__ import annotations

import argparse
from pathlib import Path
import xml.etree.ElementTree as ET


def read_legacy(path: Path):
    tokens = path.read_text().split()
    p = tokens.index("POINTS")
    count = int(tokens[p + 1])
    values = list(map(float, tokens[p + 3 : p + 3 + 3 * count]))
    points = [tuple(values[i : i + 3]) for i in range(0, len(values), 3)]
    marker = "CELLS" if "CELLS" in tokens else "POLYGONS"
    c = tokens.index(marker)
    cell_count = int(tokens[c + 1])
    cursor = c + 3
    cells = []
    for _ in range(cell_count):
        size = int(tokens[cursor])
        cells.append(list(map(int, tokens[cursor + 1 : cursor + 1 + size])))
        cursor += size + 1
    return points, cells


def _array(parent, name=None):
    for array in parent.findall("DataArray"):
        if name is None or array.get("Name") == name:
            if array.get("format", "ascii") != "ascii":
                raise ValueError("only ASCII VTU arrays are supported by this tool")
            return array
    raise ValueError(f"missing DataArray {name or ''}")


def read_vtu(path: Path):
    piece = ET.parse(path).getroot().find("./UnstructuredGrid/Piece")
    if piece is None:
        raise ValueError("expected VTK UnstructuredGrid/Piece")
    values = list(map(float, (_array(piece.find("Points")).text or "").split()))
    points = [tuple(values[i : i + 3]) for i in range(0, len(values), 3)]
    cells_node = piece.find("Cells")
    connectivity = list(map(int, (_array(cells_node, "connectivity").text or "").split()))
    offsets = list(map(int, (_array(cells_node, "offsets").text or "").split()))
    types = list(map(int, (_array(cells_node, "types").text or "").split()))
    cells, begin = [], 0
    for end, cell_type in zip(offsets, types):
        if cell_type in (5, 10):
            cells.append(connectivity[begin:end])
        begin = end
    return points, cells


def signed_six_volume(points, cell):
    a, b, c, d = (points[i] for i in cell)
    ab = tuple(b[i] - a[i] for i in range(3))
    ac = tuple(c[i] - a[i] for i in range(3))
    ad = tuple(d[i] - a[i] for i in range(3))
    cross = (ac[1] * ad[2] - ac[2] * ad[1],
             ac[2] * ad[0] - ac[0] * ad[2],
             ac[0] * ad[1] - ac[1] * ad[0])
    return sum(ab[i] * cross[i] for i in range(3))


def validate(points, cells, fix_orientation=False):
    positive = inverted = degenerate = 0
    for cell in cells:
        if any(index < 0 or index >= len(points) for index in cell):
            raise ValueError(f"cell contains an invalid point index: {cell}")
        if len(cell) != 4:
            continue
        volume6 = signed_six_volume(points, cell)
        if abs(volume6) < 1e-12:
            degenerate += 1
        elif volume6 < 0:
            inverted += 1
            if fix_orientation:
                cell[2], cell[3] = cell[3], cell[2]
        else:
            positive += 1
    return positive, inverted, degenerate


def write_vtu(path: Path, points, cells):
    connectivity = [index for cell in cells for index in cell]
    offsets, total = [], 0
    for cell in cells:
        total += len(cell)
        offsets.append(total)
    types = [10 if len(cell) == 4 else 5 for cell in cells]
    root = ET.Element("VTKFile", type="UnstructuredGrid", version="1.0",
                      byte_order="LittleEndian", header_type="UInt64")
    grid = ET.SubElement(root, "UnstructuredGrid")
    piece = ET.SubElement(grid, "Piece", NumberOfPoints=str(len(points)),
                          NumberOfCells=str(len(cells)))
    points_node = ET.SubElement(piece, "Points")
    ET.SubElement(points_node, "DataArray", type="Float64",
                  NumberOfComponents="3", format="ascii").text = " ".join(
                      f"{v:.17g}" for point in points for v in point)
    cells_node = ET.SubElement(piece, "Cells")
    for name, vtk_type, values in (
        ("connectivity", "Int64", connectivity),
        ("offsets", "Int64", offsets),
        ("types", "UInt8", types),
    ):
        ET.SubElement(cells_node, "DataArray", type=vtk_type, Name=name,
                      format="ascii").text = " ".join(map(str, values))
    ET.indent(root)
    ET.ElementTree(root).write(path, encoding="utf-8", xml_declaration=True)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("input", type=Path)
    parser.add_argument("output", type=Path, nargs="?")
    parser.add_argument("--fix-orientation", action="store_true")
    args = parser.parse_args()
    points, cells = (read_vtu(args.input) if args.input.suffix == ".vtu"
                     else read_legacy(args.input))
    counts = validate(points, cells, args.fix_orientation)
    tetra_count = sum(len(cell) == 4 for cell in cells)
    print(f"points={len(points)} cells={len(cells)} tetrahedra={tetra_count} "
          f"positive={counts[0]} inverted={counts[1]} degenerate={counts[2]}")
    if args.output:
        if args.output.suffix != ".vtu":
            raise ValueError("output must use the .vtu extension")
        write_vtu(args.output, points, cells)


if __name__ == "__main__":
    main()
