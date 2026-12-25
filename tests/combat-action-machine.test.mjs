import test from "node:test";
import assert from "node:assert/strict";
import { createCombatActionMachine } from "../prototype/systems/combat-action-machine.mjs";

test("attack hit window opens only after startup and exactly once", () => {
  const machine = createCombatActionMachine();
  const started = machine.request("light", 1000);
  assert.equal(started.accepted, true);
  assert.deepEqual(machine.update(1099), []);
  assert.deepEqual(machine.update(1110).map(event => event.type), ["hit_window_open"]);
  assert.deepEqual(machine.update(1120), []);
  assert.equal(machine.snapshot(1120).phase, "active");
});

test("attack proceeds through recovery and completes at the configured duration", () => {
  const machine = createCombatActionMachine();
  machine.request("heavy", 0);
  assert.equal(machine.update(260)[0].type, "hit_window_open");
  assert.equal(machine.update(380)[0].type, "recovery_started");
  assert.equal(machine.snapshot(800).phase, "recovery");
  assert.equal(machine.update(850)[0].type, "completed");
  assert.equal(machine.snapshot(850).phase, "idle");
});

test("input buffer rejects requests before its configured window", () => {
  const machine = createCombatActionMachine();
  machine.request("light", 0);
  assert.deepEqual(machine.request("heavy", 50), { accepted: false, reason: "outside_buffer_window" });
});

test("one buffered action starts after the current action and preserves a unique id", () => {
  const machine = createCombatActionMachine();
  const first = machine.request("light", 0);
  const queued = machine.request("heavy", 180);
  assert.equal(queued.accepted, true);
  assert.equal(queued.buffered, true);
  assert.notEqual(first.attackId, queued.attackId);
  machine.update(380);
  assert.equal(machine.snapshot(380).actionId, "heavy");
  assert.equal(machine.snapshot(380).attackId, queued.attackId);
});

test("buffer is bounded to one action", () => {
  const machine = createCombatActionMachine();
  machine.request("light", 0);
  assert.equal(machine.request("heavy", 180).accepted, true);
  assert.deepEqual(machine.request("light", 190), { accepted: false, reason: "buffer_full" });
});

test("unknown actions are rejected and reset clears all action state", () => {
  const machine = createCombatActionMachine();
  assert.throws(() => machine.request("teleport", 0), /Unknown combat action/);
  machine.request("light", 0);
  machine.reset();
  assert.equal(machine.snapshot(0).busy, false);
});
