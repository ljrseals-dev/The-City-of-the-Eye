#!/usr/bin/env python3
"""Export City ground-plane scene JSON to deterministic Wavefront OBJ + MTL."""
from __future__ import annotations

import argparse
import json
import math
from pathlib import Path
from typing import TextIO


def _fmt(value: float) -> str:
    return f"{value:.6f}"


class ObjWriter:
    def __init__(self, stream: TextIO) -> None:
        self.stream = stream
        self.vertex_count = 0

    def vertex(self, x: float, y: float, z: float) -> int:
        self.stream.write(f"v {_fmt(x)} {_fmt(y)} {_fmt(z)}\n")
        self.vertex_count += 1
        return self.vertex_count

    def face(self, *indices: int) -> None:
        self.stream.write("f " + " ".join(str(i) for i in indices) + "\n")

    def group(self, name: str, material: str) -> None:
        self.stream.write(f"\ng {name}\nusemtl {material}\n")


def add_box(obj: ObjWriter, name: str, material: str,
            cx: float, cz: float, hx: float, hz: float,
            y0: float, y1: float) -> None:
    obj.group(name, material)
    points = [
        (cx-hx,y0,cz-hz),(cx+hx,y0,cz-hz),(cx+hx,y0,cz+hz),(cx-hx,y0,cz+hz),
        (cx-hx,y1,cz-hz),(cx+hx,y1,cz-hz),(cx+hx,y1,cz+hz),(cx-hx,y1,cz+hz),
    ]
    ids = [obj.vertex(*p) for p in points]
    for face in ((0,3,2,1),(4,5,6,7),(0,1,5,4),(1,2,6,5),(2,3,7,6),(3,0,4,7)):
        obj.face(*(ids[i] for i in face))


def add_cylinder(obj: ObjWriter, name: str, material: str,
                 cx: float, cz: float, radius: float, height: float,
                 segments: int) -> None:
    obj.group(name, material)
    bottom, top = [], []
    for i in range(segments):
        angle = 2.0 * math.pi * i / segments
        x, z = cx + radius * math.cos(angle), cz + radius * math.sin(angle)
        bottom.append(obj.vertex(x, 0.0, z))
        top.append(obj.vertex(x, height, z))
    for i in range(segments):
        j = (i + 1) % segments
        obj.face(bottom[i], bottom[j], top[j], top[i])
    obj.face(*reversed(bottom))
    obj.face(*top)


def add_sphere(obj: ObjWriter, name: str, material: str,
               cx: float, cy: float, cz: float, radius: float,
               segments: int, rings: int) -> None:
    obj.group(name, material)
    grid: list[list[int]] = []
    for row in range(rings + 1):
        phi = math.pi * row / rings
        ring_ids = []
        for col in range(segments):
            theta = 2.0 * math.pi * col / segments
            ring_ids.append(obj.vertex(
                cx + radius * math.sin(phi) * math.cos(theta),
                cy + radius * math.cos(phi),
                cz + radius * math.sin(phi) * math.sin(theta),
            ))
        grid.append(ring_ids)
    for row in range(rings):
        for col in range(segments):
            nxt = (col + 1) % segments
            obj.face(grid[row][col], grid[row+1][col],
                     grid[row+1][nxt], grid[row][nxt])


def add_vertical_torus(obj: ObjWriter, name: str, material: str,
                       cx: float, cy: float, cz: float,
                       major_radius: float, tube_radius: float,
                       major_segments: int, tube_segments: int) -> None:
    """Torus in the YZ plane; its axis points along X."""
    obj.group(name, material)
    grid: list[list[int]] = []
    for i in range(major_segments):
        theta = 2.0 * math.pi * i / major_segments
        row = []
        for j in range(tube_segments):
            phi = 2.0 * math.pi * j / tube_segments
            radial = major_radius + tube_radius * math.cos(phi)
            row.append(obj.vertex(
                cx + tube_radius * math.sin(phi),
                cy + radial * math.cos(theta),
                cz + radial * math.sin(theta),
            ))
        grid.append(row)
    for i in range(major_segments):
        ni = (i + 1) % major_segments
        for j in range(tube_segments):
            nj = (j + 1) % tube_segments
            obj.face(grid[i][j], grid[ni][j], grid[ni][nj], grid[i][nj])


def export_scene(scene_path: Path, output_path: Path, wall_height: float = 2.8,
                 segments: int = 24) -> tuple[int, int]:
    scene = json.loads(scene_path.read_text(encoding="utf-8"))
    if scene.get("units") != "metres" or scene.get("schema_version") != 1:
        raise ValueError("expected schema_version 1 scene with metre units")
    if wall_height <= 0 or segments < 8:
        raise ValueError("wall_height must be positive and segments must be >= 8")
    world = scene["world"]
    width, depth = float(world["width"]), float(world["height"])
    output_path.parent.mkdir(parents=True, exist_ok=True)
    mtl_path = output_path.with_suffix(".mtl")
    with output_path.open("w", encoding="utf-8", newline="\n") as stream:
        stream.write("# Generated from canonical scene JSON; coordinates are metres.\n")
        stream.write(f"mtllib {mtl_path.name}\n")
        obj = ObjWriter(stream)

        obj.group("ground_plane", "obsidian")
        floor = [
            obj.vertex(0,0,0), obj.vertex(width,0,0),
            obj.vertex(width,0,depth), obj.vertex(0,0,depth),
        ]
        obj.face(*floor)

        for item in scene.get("rectangles", []):
            cx, cz = item["center"]
            hx, hz = item["half_extents"]
            add_box(obj, item["id"], "basalt", cx, cz, hx, hz, 0.0, wall_height)

        for item in scene.get("circle_obstacles", []):
            cx, cz = item["center"]
            add_cylinder(obj, item["id"], "gold_trim", cx, cz,
                         float(item["radius"]), wall_height, segments)

        spawn_x, spawn_z = scene["spawn"]
        marble_radius = float(scene.get("simulation", {}).get("marble_radius", 0.45))
        add_sphere(obj, "calibrator_marble_spawn", "glass_cyan",
                   spawn_x, marble_radius, spawn_z, marble_radius,
                   segments, max(6, segments // 2))

        goal = scene.get("goal", {})
        goal_x, goal_z = goal.get("center", [width - 4.0, depth / 2.0])
        goal_radius = float(goal.get("radius", 2.0))
        add_vertical_torus(obj, "outer_gate_exit_iris", "portal_blue",
                           goal_x, wall_height * 0.95, goal_z,
                           goal_radius, 0.22, segments * 2, 8)
        # A smaller ceremonial arch marks the first gate. It is visual-only.
        add_vertical_torus(obj, "outer_circuit_arch_visual", "gold_trim",
                           20.0, wall_height * 0.95, depth / 2.0,
                           3.2, 0.16, segments * 2, 8)

        vertex_count = obj.vertex_count
    mtl_path.write_text(
        "# City of the Eye prototype materials\n"
        "newmtl obsidian\nKd 0.055 0.075 0.105\nKs 0.25 0.25 0.30\nNs 48\n"
        "newmtl basalt\nKd 0.16 0.19 0.24\nKs 0.18 0.18 0.20\nNs 24\n"
        "newmtl gold_trim\nKd 0.72 0.48 0.12\nKs 0.75 0.62 0.30\nNs 96\n"
        "newmtl glass_cyan\nKd 0.08 0.68 0.82\nKs 0.85 0.95 1.0\nNs 128\n"
        "newmtl portal_blue\nKd 0.08 0.22 0.85\nKs 0.55 0.75 1.0\nNs 100\n",
        encoding="utf-8", newline="\n"
    )
    camera = scene.get("camera", {})
    camera_path = output_path.with_suffix(".camera.json")
    camera_path.write_text(json.dumps({
        "schema_version": 1,
        "profile": camera.get("profile", "human-eye"),
        "horizontal_fov_deg": camera.get("horizontal_fov_deg", 110.0),
        "peripheral_fov_horizontal_deg": camera.get("peripheral_fov_horizontal_deg", 200.0),
        "position": [width * 0.5, 22.0, -depth * 0.85],
        "target": [width * 0.5, 0.0, depth * 0.5],
        "up": [0.0, 1.0, 0.0],
        "focus_target": camera.get("focus_target", "marble-and-next-traversable-opening"),
        "exposure_adaptation": camera.get("exposure_adaptation", "bounded"),
        "motion_policy": camera.get("motion_policy", "comfort-clamped"),
        "rendering_status": "metadata-only-no-engine-rhi-bound",
    }, indent=2) + "\n", encoding="utf-8", newline="\n")
    return vertex_count, output_path.stat().st_size


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--scene", type=Path, default=Path("game/content/modules/outer_circuit_gate.scene.json"))
    parser.add_argument("--output", type=Path, default=Path("build/outer_circuit_gate.obj"))
    parser.add_argument("--wall-height", type=float, default=2.8)
    parser.add_argument("--segments", type=int, default=24)
    args = parser.parse_args()
    vertices, size = export_scene(args.scene, args.output, args.wall_height, args.segments)
    print(f"Exported {vertices} vertices to {args.output} ({size} bytes)")
    print(f"Materials: {args.output.with_suffix('.mtl')}")
    print(f"Camera metadata: {args.output.with_suffix('.camera.json')}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
