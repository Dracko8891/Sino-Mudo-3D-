import test from "node:test";
import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { createProgressionEngine } from "../prototype/systems/progression-engine.mjs";
import { createSessionSaveStore } from "../prototype/systems/session-save-store.mjs";

const worldGraph = JSON.parse(readFileSync(new URL("../world/initial-wing.json", import.meta.url), "utf8"));
const progressionGraph = JSON.parse(readFileSync(new URL("../world/exploration-progression.json", import.meta.url), "utf8"));
const engine = createProgressionEngine({ worldGraph, progressionGraph });

function memoryStorage() {
  const data = new Map();
  return {
    getItem: key => data.has(key) ? data.get(key) : null,
    setItem: (key, value) => data.set(key, value),
    removeItem: key => data.delete(key),
    inspect: key => data.get(key)
  };
}
function validSnapshot() {
  return {
    progressionState: engine.createInitialState(),
    player: { x: 0, z: 9, level: 0, health: 100, resource: 100 },
    enemy: { health: 180 }
  };
}

test("save writes a versioned snapshot and load restores progression state", () => {
  const storage = memoryStorage();
  const store = createSessionSaveStore({ storage, progressionEngine: engine, now: () => 123456 });
  const saved = store.save(validSnapshot());
  assert.deepEqual(saved, { ok: true, savedAt: 123456 });
  const loaded = store.load();
  assert.equal(loaded.ok, true);
  assert.equal(loaded.snapshot.savedAt, 123456);
  assert.deepEqual(loaded.snapshot.progressionState, engine.createInitialState());
  assert.deepEqual(loaded.snapshot.player, validSnapshot().player);
  assert.deepEqual(loaded.snapshot.enemy, { health: 180 });
});

test("save rejects unknown or conceptual progression references", () => {
  const store = createSessionSaveStore({ storage: memoryStorage(), progressionEngine: engine });
  const snapshot = validSnapshot();
  snapshot.progressionState.currentRegionId = "archive";
  assert.equal(store.save(snapshot).reason, "invalid_snapshot");
});

test("save rejects out-of-range player and enemy values", () => {
  const store = createSessionSaveStore({ storage: memoryStorage(), progressionEngine: engine });
  const snapshot = validSnapshot();
  snapshot.player.health = 101;
  assert.ok(store.save(snapshot).errors.includes("invalid_player_health"));
  snapshot.player.health = 100;
  snapshot.enemy.health = 181;
  assert.ok(store.save(snapshot).errors.includes("invalid_enemy_health"));
});

test("load distinguishes missing, corrupt and unsupported saves", () => {
  const storage = memoryStorage();
  const store = createSessionSaveStore({ storage, progressionEngine: engine });
  assert.equal(store.load().reason, "save_not_found");
  storage.setItem("sino-mudo:session:v1", "{not-json");
  assert.equal(store.load().reason, "corrupt_save_data");
  storage.setItem("sino-mudo:session:v1", JSON.stringify({ schemaVersion: 99 }));
  assert.equal(store.load().reason, "invalid_save_data");
});

test("storage read, write and remove errors are reported without throwing", () => {
  const failing = {
    getItem() { throw new Error("read denied"); },
    setItem() { throw new Error("quota exceeded"); },
    removeItem() { throw new Error("remove denied"); }
  };
  const store = createSessionSaveStore({ storage: failing, progressionEngine: engine });
  assert.equal(store.save(validSnapshot()).reason, "storage_write_failed");
  assert.equal(store.load().reason, "storage_read_failed");
  assert.equal(store.clear().reason, "storage_remove_failed");
});

test("clear removes the save and subsequent load reports it missing", () => {
  const storage = memoryStorage();
  const store = createSessionSaveStore({ storage, progressionEngine: engine });
  assert.equal(store.save(validSnapshot()).ok, true);
  assert.deepEqual(store.clear(), { ok: true });
  assert.equal(store.load().reason, "save_not_found");
});

test("constructor rejects missing storage and progression dependencies", () => {
  assert.throws(() => createSessionSaveStore({}), /Storage-compatible/);
  assert.throws(() => createSessionSaveStore({ storage: memoryStorage() }), /progression engine/);
});
