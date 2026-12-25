// Deterministic, renderer-independent Outer Circuit Gate simulation.
// Fixed-step units are metres and seconds. No network, clock, or ambient randomness.
export const FIXED_DT = 0.01;
export const HAZARDS = [
  { id: "fracture-seam-west", x: 31.5, z: 18, radius: 1.05 },
  { id: "fracture-seam-east", x: 42.5, z: 18, radius: 1.05 }
];
const clamp = (v, lo, hi) => Math.max(lo, Math.min(hi, v));
const length = (x, z) => Math.hypot(x, z);

export function createGame(scene, seed = 1) {
  if (!scene?.world || !Array.isArray(scene.rectangles) || !Array.isArray(scene.circle_obstacles)) {
    throw new TypeError("A validated Outer Circuit Gate scene is required");
  }
  const [x, z] = scene.spawn;
  return {
    x, z, vx: 0, vz: 0, lives: 3, status: "playing", elapsed: 0,
    seed: seed >>> 0, tick: 0, sceneId: scene.scene_id, lastEvent: "Reach the iris. Avoid the fracture seams."
  };
}
export function restartGame(scene, state) {
  const fresh = createGame(scene, state.seed);
  Object.assign(state, fresh);
  state.lastEvent = "Calibration restarted.";
  return state;
}
function resolveCircle(state, obstacle, radius) {
  let dx = state.x - obstacle.center[0], dz = state.z - obstacle.center[1];
  let d = length(dx, dz), min = radius + obstacle.radius;
  if (d >= min) return;
  if (d < 1e-9) { dx = 1; dz = 0; d = 1; }
  const nx = dx / d, nz = dz / d;
  const push = min - d;
  state.x += nx * push; state.z += nz * push;
  const vn = state.vx * nx + state.vz * nz;
  if (vn < 0) { state.vx -= 1.55 * vn * nx; state.vz -= 1.55 * vn * nz; }
}
function resolveRect(state, rect, radius) {
  const [cx, cz] = rect.center, [hx, hz] = rect.half_extents;
  const qx = clamp(state.x, cx - hx, cx + hx), qz = clamp(state.z, cz - hz, cz + hz);
  let dx = state.x - qx, dz = state.z - qz;
  if (Math.abs(dx) < 1e-9 && Math.abs(dz) < 1e-9) {
    const px = hx + radius - Math.abs(state.x - cx);
    const pz = hz + radius - Math.abs(state.z - cz);
    if (px < pz) { dx = state.x < cx ? -1 : 1; dz = 0; }
    else { dx = 0; dz = state.z < cz ? -1 : 1; }
  }
  const d = length(dx, dz);
  if (d >= radius) return;
  const nx = dx / (d || 1), nz = dz / (d || 1);
  const push = radius - d;
  state.x += nx * push; state.z += nz * push;
  const vn = state.vx * nx + state.vz * nz;
  if (vn < 0) { state.vx -= 1.7 * vn * nx; state.vz -= 1.7 * vn * nz; }
}
export function stepGame(state, input, scene, dt = FIXED_DT) {
  if (state.status !== "playing") return state;
  if (!Number.isFinite(dt) || dt <= 0 || dt > 0.05) throw new RangeError("dt must be in (0, 0.05]");
  const radius = scene.simulation?.marble_radius ?? 0.45;
  const ix = clamp((input?.right ? 1 : 0) - (input?.left ? 1 : 0), -1, 1);
  const iz = clamp((input?.up ? 1 : 0) - (input?.down ? 1 : 0), -1, 1);
  const mag = length(ix, iz) || 1;
  const accel = 17.5;
  state.vx += (ix / mag) * accel * dt;
  state.vz += (iz / mag) * accel * dt;
  const damping = Math.exp(-(scene.simulation?.linear_damping_per_second ?? 0.08) * dt);
  state.vx *= damping; state.vz *= damping;
  const speed = length(state.vx, state.vz), maxSpeed = 8.5;
  if (speed > maxSpeed) { state.vx *= maxSpeed / speed; state.vz *= maxSpeed / speed; }
  state.x += state.vx * dt; state.z += state.vz * dt;
  for (const r of scene.rectangles) resolveRect(state, r, radius);
  for (const c of scene.circle_obstacles) resolveCircle(state, c, radius);
  state.elapsed += dt; state.tick += 1;
  for (const h of HAZARDS) {
    if (length(state.x - h.x, state.z - h.z) < h.radius + radius * 0.35) {
      state.lives -= 1;
      if (state.lives <= 0) {
        state.status = "lost"; state.lastEvent = "Calibration failed. No integrity remains.";
      } else {
        state.x = scene.spawn[0]; state.z = scene.spawn[1]; state.vx = 0; state.vz = 0;
        state.lastEvent = `Fracture seam contact. ${state.lives} integrity ${state.lives === 1 ? "unit" : "units"} remain.`;
      }
      return state;
    }
  }
  const goal = scene.goal;
  if (length(state.x - goal.center[0], state.z - goal.center[1]) <= goal.radius) {
    state.status = "won"; state.lastEvent = "Outer Circuit Gate calibrated. Module 1 complete.";
  } else if (state.elapsed >= 150) {
    state.status = "lost"; state.lastEvent = "Calibration window expired. Restart to try again.";
  }
  return state;
}
export function replay(scene, seed, inputs) {
  const state = createGame(scene, seed);
  for (const input of inputs) stepGame(state, input, scene);
  return { ...state };
}
