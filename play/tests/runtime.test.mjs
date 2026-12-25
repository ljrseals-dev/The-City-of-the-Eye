import test from "node:test";
import assert from "node:assert/strict";
import { readFile } from "node:fs/promises";
import { createGame, stepGame, restartGame, replay } from "../../game/runtime.mjs";
const scene = JSON.parse(await readFile(new URL("../../game/content/modules/outer_circuit_gate.scene.json", import.meta.url), "utf8"));
test("scene creates a deterministic initial player state", () => {
  const a=createGame(scene,123), b=createGame(scene,123);
  assert.deepEqual(a,b); assert.equal(a.status,"playing"); assert.equal(a.lives,3);
});
test("movement advances the marble and collision keeps it out of a wall", () => {
  const s=createGame(scene,9), x=s.x;
  for(let i=0;i<100;i++)stepGame(s,{right:true},scene);
  assert.ok(s.x>x+1); assert.ok(Number.isFinite(s.vx));
  const wall=createGame(scene,9); wall.x=15.6; wall.z=11; wall.vx=8;
  for(let i=0;i<10;i++)stepGame(wall,{right:true},scene);
  assert.ok(wall.x<17,"marble should be deflected by the gate pillar");
});
test("fracture contact consumes integrity and final contact loses", () => {
  const s=createGame(scene,4); s.x=31.5;s.z=18;
  stepGame(s,{},scene); assert.equal(s.lives,2); assert.equal(s.status,"playing");
  s.x=31.5;s.z=18;stepGame(s,{},scene);s.x=31.5;s.z=18;stepGame(s,{},scene);
  assert.equal(s.lives,0);assert.equal(s.status,"lost");
});
test("goal trigger wins and restart restores the initial state", () => {
  const s=createGame(scene,42);s.x=54;s.z=18;stepGame(s,{right:true},scene);
  assert.equal(s.status,"won");
  restartGame(scene,s);assert.equal(s.status,"playing");assert.equal(s.lives,3);
  assert.deepEqual([s.x,s.z],scene.spawn);
});
test("same seed and input log produce byte-for-byte equivalent state", () => {
  const inputs=Array.from({length:250},(_,i)=>({right:i<140,up:i>=30&&i<80,down:i>=180}));
  assert.deepEqual(replay(scene,777,inputs),replay(scene,777,inputs));
});
test("invalid timestep is rejected", () => {
  const s=createGame(scene,1);assert.throws(()=>stepGame(s,{},scene,0.2),RangeError);
});
