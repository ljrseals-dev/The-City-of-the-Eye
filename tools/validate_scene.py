#!/usr/bin/env python3
"""Validate the authored Outer Circuit Gate scene using only the Python stdlib."""
from __future__ import annotations
import json, math, sys
from pathlib import Path

def validate(path: Path) -> list[str]:
    data = json.loads(path.read_text(encoding="utf-8"))
    errors: list[str] = []
    if data.get("schema_version") != 1: errors.append("schema_version must be 1")
    if data.get("units") != "metres": errors.append("units must be metres")
    world = data.get("world", {})
    width, height = world.get("width"), world.get("height")
    if not all(isinstance(v, (int, float)) and math.isfinite(v) and v > 0 for v in (width, height)):
        return errors + ["world width and height must be finite positive numbers"]
    gravity = world.get("gravity", [])
    if len(gravity) != 2 or not all(isinstance(v, (int, float)) and math.isfinite(v) for v in gravity):
        errors.append("world.gravity must contain two finite numbers")
    restitution = world.get("restitution")
    if not isinstance(restitution, (int, float)) or not 0 <= restitution <= 1:
        errors.append("world.restitution must be in [0, 1]")
    spawn = data.get("spawn", [])
    if len(spawn) != 2 or not all(isinstance(v, (int, float)) and math.isfinite(v) for v in spawn):
        errors.append("spawn must contain two finite coordinates")
    elif not (0 <= spawn[0] <= width and 0 <= spawn[1] <= height):
        errors.append("spawn must be inside world bounds")
    seen: set[str] = set()
    for kind, entries in (("circle", data.get("circle_obstacles", [])), ("rectangle", data.get("rectangles", []))):
        for item in entries:
            oid = item.get("id", "")
            if not oid or oid in seen:
                errors.append(f"{kind} collider ID is empty or duplicated: {oid!r}")
                continue
            seen.add(oid)
            center = item.get("center", [])
            dims = [item.get("radius")] if kind == "circle" else item.get("half_extents", [])
            expected = 1 if kind == "circle" else 2
            if len(center) != 2 or len(dims) != expected:
                errors.append(f"{kind} collider {oid} has invalid coordinate/dimension shape")
                continue
            vals = [*center, *dims]
            if not all(isinstance(v, (int, float)) and math.isfinite(v) for v in vals):
                errors.append(f"{kind} collider {oid} has non-finite values")
                continue
            if min(dims) <= 0:
                errors.append(f"{kind} collider {oid} dimensions must be positive")
                continue
            ex, ez = (dims[0], dims[0]) if kind == "circle" else dims
            if center[0]-ex < 0 or center[1]-ez < 0 or center[0]+ex > width or center[1]+ez > height:
                errors.append(f"{kind} collider {oid} exceeds world bounds")
    if data.get("goal", {}).get("not_a_collider") is not True:
        errors.append("goal must explicitly remain a trigger, not a physics collider")
    if not data.get("source_revision"): errors.append("source_revision is required")
    if data.get("design_status") != "authored-prototype-not-canonical-final-level":
        errors.append("design_status must identify this as a prototype")
    return errors

if __name__ == "__main__":
    path = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("game/content/modules/outer_circuit_gate.scene.json")
    problems = validate(path)
    if problems:
        print("\\n".join(f"ERROR: {problem}" for problem in problems), file=sys.stderr)
        raise SystemExit(1)
    print(f"Valid scene: {path}")
