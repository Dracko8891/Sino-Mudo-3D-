import test from "node:test";
import assert from "node:assert/strict";
import { createWardenCombatAI } from "../prototype/systems/warden-combat-ai.mjs";

test("manual attack exposes a telegraph before the strike window", () => {
  const ai = createWardenCombatAI();
  const started = ai.trigger(1000);
  assert.equal(started.accepted, true);
  assert.equal(ai.snapshot().phase, "telegraph");
  assert.deepEqual(ai.update(1649), []);
  assert.equal(ai.update(1650)[0].type, "strike");
  assert.equal(ai.snapshot().phase, "attack");
});

test("attack advances through recovery and returns to idle", () => {
  const ai = createWardenCombatAI();
  ai.trigger(0);
  assert.equal(ai.update(650)[0].type, "strike");
  assert.equal(ai.update(790)[0].type, "recovery_started");
  assert.equal(ai.snapshot().phase, "recover");
  assert.equal(ai.update(1690)[0].type, "completed");
  assert.equal(ai.snapshot().phase, "idle");
});

test("AI starts only inside engage range and respects cooldown", () => {
  const ai = createWardenCombatAI();
  assert.deepEqual(ai.update(0, { enabled: true, distance: 5 }), []);
  assert.equal(ai.snapshot().phase, "idle");
  const started = ai.update(10, { enabled: true, distance: 4 });
  assert.equal(started[0].type, "telegraph_started");
  assert.equal(started[0].source, "ai");
  assert.equal(ai.snapshot().phase, "telegraph");
  ai.update(660);
  ai.update(800);
  ai.update(1700);
  assert.deepEqual(ai.update(2599, { enabled: true, distance: 4 }), []);
  assert.equal(ai.snapshot().phase, "idle");
  ai.update(2610, { enabled: true, distance: 4 });
  assert.equal(ai.snapshot().phase, "telegraph");
});

test("a valid player hit interrupts a pending telegraph", () => {
  const ai = createWardenCombatAI({ recoveryMs: 300 });
  ai.trigger(0);
  assert.equal(ai.interrupt(200), true);
  assert.equal(ai.snapshot().phase, "recover");
  assert.deepEqual(ai.update(499), []);
  assert.equal(ai.update(500)[0].type, "completed");
});

test("busy triggers are rejected and reset clears all timing state", () => {
  const ai = createWardenCombatAI();
  ai.trigger(100);
  assert.deepEqual(ai.trigger(120), { accepted: false, reason: "warden_busy" });
  ai.reset();
  assert.deepEqual(ai.snapshot(), { phase: "idle", attackId: 0, phaseEndsAt: 0, nextAttackAt: 0, lastStartedAt: null });
});

test("invalid timings are rejected", () => {
  assert.throws(() => createWardenCombatAI({ telegraphMs: -1 }), /Invalid telegraphMs/);
});
