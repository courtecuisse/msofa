#!/usr/bin/env python3
"""Generate seam-safe cylindrical UV coordinates for a triangular OBJ mesh."""

from __future__ import annotations

import argparse
import math
from pathlib import Path


def parse_index(value: str, count: int) -> int:
    index = int(value)
    return index - 1 if index > 0 else count + index


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("input", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--u-repeat", type=float, default=3.0)
    parser.add_argument("--v-repeat", type=float, default=2.0)
    args = parser.parse_args()

    lines = args.input.read_text(encoding="utf-8").splitlines()
    vertices = [tuple(map(float, line.split()[1:4])) for line in lines if line.startswith("v ")]
    if not vertices:
        raise SystemExit("OBJ contains no vertices")

    xmin, ymin, zmin = (min(p[i] for p in vertices) for i in range(3))
    xmax, ymax, zmax = (max(p[i] for p in vertices) for i in range(3))
    cx = 0.5 * (xmin + xmax)
    cz = 0.5 * (zmin + zmax)
    height = max(ymax - ymin, 1e-12)

    base_uv = []
    for x, y, z in vertices:
        u = (math.atan2(z - cz, x - cx) / (2.0 * math.pi) + 0.5) * args.u_repeat
        v = ((y - ymin) / height) * args.v_repeat
        base_uv.append((u, v))

    new_uv: list[tuple[float, float]] = []
    uv_ids: dict[tuple[int, int], int] = {}
    rewritten: dict[int, str] = {}

    for line_number, line in enumerate(lines):
        if not line.startswith("f "):
            continue
        fields = line.split()
        corners = []
        for field in fields[1:]:
            parts = field.split("/")
            vertex = parse_index(parts[0], len(vertices))
            normal = parts[2] if len(parts) > 2 else ""
            corners.append((vertex, normal))

        raw_u = [base_uv[vertex][0] for vertex, _ in corners]
        period = args.u_repeat
        if period > 0 and max(raw_u) - min(raw_u) > 0.5 * period:
            raw_u = [u + period if u < 0.5 * period else u for u in raw_u]

        face = []
        for (vertex, normal), u in zip(corners, raw_u):
            offset = int(round((u - base_uv[vertex][0]) / period)) if period else 0
            key = (vertex, offset)
            if key not in uv_ids:
                uv_ids[key] = len(new_uv) + 1
                new_uv.append((u, base_uv[vertex][1]))
            texture = uv_ids[key]
            face.append(f"{vertex + 1}/{texture}/{normal}" if normal else f"{vertex + 1}/{texture}")
        rewritten[line_number] = "f " + " ".join(face)

    output = []
    inserted = False
    for line_number, line in enumerate(lines):
        if line.startswith("vt "):
            continue
        if line.startswith("f ") and not inserted:
            output.extend(f"vt {u:.8f} {v:.8f}" for u, v in new_uv)
            inserted = True
        output.append(rewritten.get(line_number, line))
    args.output.write_text("\n".join(output) + "\n", encoding="utf-8")
    print(f"{len(vertices)} vertices, {len(new_uv)} seam-safe UV coordinates")


if __name__ == "__main__":
    main()
