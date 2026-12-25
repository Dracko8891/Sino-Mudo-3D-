const MAX_PLAYER_HEALTH = 100;
const MAX_RESOURCE = 100;
const MAX_ENEMY_HEALTH = 180;

function validatePayload(payload, progressionEngine) {
  const errors = [];
  if (!payload || typeof payload !== "object" || Array.isArray(payload)) {
    return { valid: false, errors: ["payload_not_object"] };
  }
  if (payload.schemaVersion !== 1) errors.push("unsupported_save_version");
  if (!Number.isSafeInteger(payload.savedAt) || payload.savedAt < 0) errors.push("invalid_saved_at");

  const progression = progressionEngine.restoreState(payload.progressionState);
  if (!progression.ok) errors.push("invalid_progression_state");

  const player = payload.player;
  if (!player || typeof player !== "object") errors.push("missing_player_state");
  else {
    if (!Number.isFinite(player.x) || !Number.isFinite(player.z)) errors.push("invalid_player_position");
    if (![0, 1].includes(player.level)) errors.push("invalid_player_level");
    if (!Number.isFinite(player.health) || player.health < 0 || player.health > MAX_PLAYER_HEALTH) errors.push("invalid_player_health");
    if (!Number.isFinite(player.resource) || player.resource < 0 || player.resource > MAX_RESOURCE) errors.push("invalid_player_resource");
  }

  const enemy = payload.enemy;
  if (!enemy || typeof enemy !== "object" || !Number.isFinite(enemy.health) ||
      enemy.health < 0 || enemy.health > MAX_ENEMY_HEALTH) {
    errors.push("invalid_enemy_health");
  }
  return { valid: errors.length === 0, errors };
}

export function createSessionSaveStore({
  storage,
  progressionEngine,
  key = "sino-mudo:session:v1",
  now = () => Date.now()
} = {}) {
  if (!storage || typeof storage.getItem !== "function" ||
      typeof storage.setItem !== "function" || typeof storage.removeItem !== "function") {
    throw new TypeError("A Storage-compatible adapter is required.");
  }
  if (!progressionEngine || typeof progressionEngine.restoreState !== "function") {
    throw new TypeError("A progression engine with restoreState is required.");
  }
  if (typeof key !== "string" || key.length === 0) throw new TypeError("Save key must be a non-empty string.");
  if (typeof now !== "function") throw new TypeError("now must be a function.");

  function save(snapshot) {
    const payload = {
      schemaVersion: 1,
      savedAt: now(),
      progressionState: snapshot?.progressionState,
      player: snapshot?.player,
      enemy: snapshot?.enemy
    };
    const validation = validatePayload(payload, progressionEngine);
    if (!validation.valid) return { ok: false, reason: "invalid_snapshot", errors: validation.errors };
    try {
      storage.setItem(key, JSON.stringify(payload));
      return { ok: true, savedAt: payload.savedAt };
    } catch (error) {
      return { ok: false, reason: "storage_write_failed", message: String(error?.message ?? error) };
    }
  }

  function load() {
    let raw;
    try {
      raw = storage.getItem(key);
    } catch (error) {
      return { ok: false, reason: "storage_read_failed", message: String(error?.message ?? error) };
    }
    if (raw === null || raw === undefined) return { ok: false, reason: "save_not_found" };
    let payload;
    try {
      payload = JSON.parse(raw);
    } catch {
      return { ok: false, reason: "corrupt_save_data" };
    }
    const validation = validatePayload(payload, progressionEngine);
    if (!validation.valid) return { ok: false, reason: "invalid_save_data", errors: validation.errors };
    const restored = progressionEngine.restoreState(payload.progressionState);
    return {
      ok: true,
      snapshot: {
        schemaVersion: 1,
        savedAt: payload.savedAt,
        progressionState: restored.state,
        player: { ...payload.player },
        enemy: { ...payload.enemy }
      }
    };
  }

  function clear() {
    try {
      storage.removeItem(key);
      return { ok: true };
    } catch (error) {
      return { ok: false, reason: "storage_remove_failed", message: String(error?.message ?? error) };
    }
  }

  return Object.freeze({ save, load, clear });
}
