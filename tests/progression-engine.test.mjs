import test from "node:test";
import assert from "node:assert/strict";
import fs from "node:fs";
import { createProgressionEngine } from "../prototype/systems/progression-engine.mjs";

const progressionGraph = JSON.parse(fs.readFileSync("world/exploration-progression.json", "utf8"));
const worldGraph = JSON.parse(fs.readFileSync("world/initial-wing.json", "utf8"));
const engine = createProgressionEngine({ progressionGraph, worldGraph });

function enter(state, connectionId) {
  const result = engine.enterRegion(connectionId, state);
  assert.equal(result.ok, true, `Expected traversal via ${connectionId}, got ${result.reason}`);
  return result.state;
}

test("initial state is deterministic and starts at the entry", () => {
  const state = engine.createInitialState();
  assert.equal(state.currentRegionId, "entrance_vestibule");
  assert.deepEqual(state.visitedRegionIds, ["entrance_vestibule"]);
  assert.equal(state.worldStateId, "silent");
  assert.deepEqual(engine.validateState(state), { valid: true, errors: [] });
});

test("ability gate reports missing requirements without mutating state", () => {
  const state = engine.createInitialState();
  const before = structuredClone(state);
  const gate = engine.evaluateGate("archive_seal", state);
  assert.equal(gate.open, false);
  assert.deepEqual(gate.missing.abilities, ["resonance_sense"]);
  assert.deepEqual(state, before);
});

test("player can traverse the validated logical route and acquire resonance sense", () => {
  let state = engine.createInitialState();
  state = enter(state, "entry_hall");
  state = enter(state, "hall_chapel");
  assert.equal(state.currentRegionId, "chapel_north");

  const wrongRegion = engine.completeBeat("P02", { ...state, currentRegionId: "great_hall" });
  assert.equal(wrongRegion.ok, false);
  assert.equal(wrongRegion.reason, "wrong_region");

  const acquired = engine.completeBeat("P02", state);
  assert.equal(acquired.ok, true);
  assert.ok(acquired.state.abilityIds.includes("resonance_sense"));
  assert.equal(engine.evaluateGate("archive_seal", acquired.state).open, true);
});

test("conceptual archive remains physically inaccessible even after its gate opens", () => {
  let state = engine.createInitialState();
  state = enter(state, "entry_hall");
  state = enter(state, "hall_chapel");
  state = engine.completeBeat("P02", state).state;
  state = enter(state, "hall_chapel");
  const result = engine.enterRegion("hall_archive", state);
  assert.equal(result.ok, false);
  assert.equal(result.reason, "geometry_not_built");
});

test("progression beat application is idempotent", () => {
  let state = engine.createInitialState();
  state = enter(state, "entry_hall");
  state = enter(state, "hall_chapel");
  const first = engine.completeBeat("P02", state);
  const second = engine.completeBeat("P02", first.state);
  assert.equal(first.changed, true);
  assert.equal(second.changed, false);
  assert.equal(second.reason, "already_completed");
  assert.equal(second.state.abilityIds.filter(id => id === "resonance_sense").length, 1);
});

test("world-event gates remain closed until the event is recorded", () => {
  const state = {
    ...engine.createInitialState(),
    currentRegionId: "pendulum_tower",
    visitedRegionIds: ["entrance_vestibule", "pendulum_tower"],
    abilityIds: ["resonance_sense", "mechanism_attunement", "veil_step"]
  };
  assert.equal(engine.evaluateGate("counterweight_lift", state).open, false);
  const completed = engine.completeBeat("P09", state);
  assert.equal(completed.ok, true);
  assert.ok(completed.state.worldEventIds.includes("counterweight_activated"));
  assert.equal(engine.evaluateGate("counterweight_lift", completed.state).open, true);
});

test("world-state gate checks both ability and active world state", () => {
  const base = {
    ...engine.createInitialState(),
    abilityIds: ["veil_step"]
  };
  assert.equal(engine.evaluateGate("crypt_veil", base).open, false);
  const changed = engine.completeBeat("P10", {
    ...base,
    currentRegionId: "pendulum_tower",
    visitedRegionIds: ["entrance_vestibule", "pendulum_tower"]
  });
  assert.equal(changed.ok, true);
  assert.equal(changed.state.worldStateId, "resonance_veiled");
  assert.equal(engine.evaluateGate("crypt_veil", changed.state).open, true);
});

test("checkpoint cannot be committed in provisional or conceptual geometry", () => {
  const state = engine.createInitialState();
  const rejected = engine.setCheckpoint("entrance_vestibule", state);
  assert.equal(rejected.ok, false);
  assert.equal(rejected.reason, "checkpoint_region_not_runtime_validated");
});

test("checkpoint is accepted only after the region is runtime validated", () => {
  const approvedGraph = structuredClone(progressionGraph);
  approvedGraph.regions.find(region => region.id === "entrance_vestibule").geometry_status = "validated_runtime";
  const approvedEngine = createProgressionEngine({ progressionGraph: approvedGraph, worldGraph });
  const state = approvedEngine.createInitialState();
  const saved = approvedEngine.setCheckpoint("entrance_vestibule", state);
  assert.equal(saved.ok, true);
  assert.equal(saved.state.checkpointId, "entrance_vestibule");
});

test("state validator rejects unknown IDs", () => {
  const invalid = {
    ...engine.createInitialState(),
    abilityIds: ["not_a_real_ability"],
    currentRegionId: "missing_room"
  };
  const result = engine.validateState(invalid);
  assert.equal(result.valid, false);
  assert.ok(result.errors.includes("unknown_current_region"));
  assert.ok(result.errors.includes("unknown_ability:not_a_real_ability"));
});


test("valid versioned save state restores without mutation", () => {
  const state = engine.createInitialState();
  const restored = engine.restoreState(state);
  assert.equal(restored.ok, true);
  assert.deepEqual(restored.state, state);
  assert.notEqual(restored.state, state);
});

test("restore rejects unknown world events, shortcuts and conceptual current regions", () => {
  const invalid = {
    ...engine.createInitialState(),
    currentRegionId: "archive_of_voices",
    visitedRegionIds: ["entrance_vestibule", "archive_of_voices"],
    worldEventIds: ["invented_event"],
    unlockedShortcutIds: ["invented_shortcut"]
  };
  const restored = engine.restoreState(invalid);
  assert.equal(restored.ok, false);
  assert.equal(restored.reason, "invalid_save_state");
  assert.ok(restored.errors.includes("current_region_is_conceptual"));
  assert.ok(restored.errors.includes("unknown_world_event:invented_event"));
  assert.ok(restored.errors.includes("unknown_shortcut:invented_shortcut"));
});

test("restore rejects unsupported save versions", () => {
  const restored = engine.restoreState({ ...engine.createInitialState(), schemaVersion: 2 });
  assert.equal(restored.ok, false);
  assert.equal(restored.reason, "unsupported_save_version");
});


test("restore rejects a current region missing from the visited set", () => {
  const invalid = {
    ...engine.createInitialState(),
    currentRegionId: "great_hall"
  };
  const restored = engine.restoreState(invalid);
  assert.equal(restored.ok, false);
  assert.ok(restored.errors.includes("current_region_not_marked_visited"));
});
