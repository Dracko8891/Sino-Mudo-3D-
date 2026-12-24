const unique = values => [...new Set(values ?? [])];

function cloneState(state) {
  return {
    schemaVersion: state.schemaVersion ?? 1,
    currentRegionId: state.currentRegionId,
    visitedRegionIds: unique(state.visitedRegionIds),
    abilityIds: unique(state.abilityIds),
    worldStateId: state.worldStateId,
    worldEventIds: unique(state.worldEventIds),
    unlockedShortcutIds: unique(state.unlockedShortcutIds),
    completedBeatIds: unique(state.completedBeatIds),
    checkpointId: state.checkpointId ?? null
  };
}

function missingRequirements(gate, state) {
  const abilities = gate.requires_abilities.filter(id => !state.abilityIds.includes(id));
  const worldStates = gate.requires_world_state.filter(id => id !== state.worldStateId);
  let events = [];
  if (gate.opens_when.startsWith("world_event_")) {
    const eventId = gate.opens_when.slice("world_event_".length);
    if (!state.worldEventIds.includes(eventId)) events.push(eventId);
  } else if (gate.opens_when !== "all_requirements_met") {
    throw new Error(`Unsupported gate condition: ${gate.opens_when}`);
  }
  return { abilities, worldStates, events };
}

export function createProgressionEngine({ progressionGraph, worldGraph }) {
  if (!progressionGraph || !worldGraph) throw new TypeError("Both progressionGraph and worldGraph are required.");

  const regions = new Map(progressionGraph.regions.map(item => [item.id, item]));
  const abilities = new Map(progressionGraph.abilities.map(item => [item.id, item]));
  const states = new Map(progressionGraph.world_states.map(item => [item.id, item]));
  const connections = new Map(progressionGraph.connections.map(item => [item.id, item]));
  const gates = new Map(progressionGraph.gates.map(item => [item.id, item]));
  const beats = new Map(progressionGraph.progression_beats.map(item => [item.id, item]));
  const physicalConnections = new Map(worldGraph.connections.map(item => [item.id, item]));

  const entryRegionId = worldGraph.entry_room;
  if (!regions.has(entryRegionId)) throw new Error(`Entry region is missing from progression graph: ${entryRegionId}`);
  if (!states.has(progressionGraph.rules.initial_world_state)) throw new Error("Initial world state is undefined.");

  function createInitialState() {
    return {
      schemaVersion: 1,
      currentRegionId: entryRegionId,
      visitedRegionIds: [entryRegionId],
      abilityIds: unique(progressionGraph.rules.initial_abilities),
      worldStateId: progressionGraph.rules.initial_world_state,
      worldEventIds: [],
      unlockedShortcutIds: [],
      completedBeatIds: [],
      checkpointId: null
    };
  }

  function evaluateGate(gateId, inputState) {
    const gate = gates.get(gateId);
    if (!gate) throw new Error(`Unknown gate: ${gateId}`);
    const state = cloneState(inputState);
    const missing = missingRequirements(gate, state);
    return {
      gateId,
      open: missing.abilities.length === 0 && missing.worldStates.length === 0 && missing.events.length === 0,
      missing
    };
  }

  function evaluateConnection(connectionId, inputState) {
    const connection = connections.get(connectionId);
    if (!connection) throw new Error(`Unknown progression connection: ${connectionId}`);
    const source = regions.get(connection.from);
    const target = regions.get(connection.to);
    if (!source || !target) throw new Error(`Connection endpoints are invalid: ${connectionId}`);

    if (connection.geometry_status === "conceptual_only" ||
        source.geometry_status === "conceptual_only" ||
        target.geometry_status === "conceptual_only") {
      return { connectionId, allowed: false, reason: "geometry_not_built" };
    }

    if (connection.source_connection_id) {
      const physical = physicalConnections.get(connection.source_connection_id);
      if (!physical) return { connectionId, allowed: false, reason: "physical_link_missing" };
    }

    if (connection.gate_id) {
      const gate = evaluateGate(connection.gate_id, inputState);
      return gate.open
        ? { connectionId, allowed: true, reason: "gate_open" }
        : { connectionId, allowed: false, reason: "gate_locked", missing: gate.missing };
    }

    return connection.initially_open
      ? { connectionId, allowed: true, reason: "initially_open" }
      : { connectionId, allowed: false, reason: "connection_locked" };
  }

  function enterRegion(connectionId, inputState) {
    const state = cloneState(inputState);
    const connection = connections.get(connectionId);
    if (!connection) throw new Error(`Unknown progression connection: ${connectionId}`);

    let targetRegionId;
    if (state.currentRegionId === connection.from) {
      targetRegionId = connection.to;
    } else if (state.currentRegionId === connection.to) {
      const physical = connection.source_connection_id
        ? physicalConnections.get(connection.source_connection_id)
        : null;
      if (!physical?.bidirectional) {
        return { ok: false, reason: "wrong_direction", state };
      }
      targetRegionId = connection.from;
    } else {
      return { ok: false, reason: "not_at_connection_endpoint", state };
    }

    const access = evaluateConnection(connectionId, state);
    if (!access.allowed) return { ok: false, ...access, state };

    state.currentRegionId = targetRegionId;
    state.visitedRegionIds = unique([...state.visitedRegionIds, targetRegionId]);
    return { ok: true, connectionId, enteredRegionId: targetRegionId, state };
  }

  function completeBeat(beatId, inputState) {
    const state = cloneState(inputState);
    const beat = beats.get(beatId);
    if (!beat) throw new Error(`Unknown progression beat: ${beatId}`);
    if (state.completedBeatIds.includes(beatId)) {
      return { ok: true, changed: false, reason: "already_completed", state };
    }
    if (state.currentRegionId !== beat.region_id) {
      return { ok: false, reason: "wrong_region", state };
    }

    const missingAbilities = (beat.requires_abilities ?? []).filter(id => !state.abilityIds.includes(id));
    const missingWorldStates = (beat.requires_world_state ?? []).filter(id => id !== state.worldStateId);
    if (missingAbilities.length || missingWorldStates.length) {
      return { ok: false, reason: "requirements_not_met", missing: { abilities: missingAbilities, worldStates: missingWorldStates }, state };
    }
    if (beat.grants_ability && !abilities.has(beat.grants_ability)) {
      return { ok: false, reason: "unknown_ability", state };
    }
    if (beat.set_world_state && !states.has(beat.set_world_state)) {
      return { ok: false, reason: "unknown_world_state", state };
    }

    state.completedBeatIds = unique([...state.completedBeatIds, beatId]);
    if (beat.grants_ability) state.abilityIds = unique([...state.abilityIds, beat.grants_ability]);
    if (beat.world_event) state.worldEventIds = unique([...state.worldEventIds, beat.world_event]);
    if (beat.set_world_state) state.worldStateId = beat.set_world_state;
    return { ok: true, changed: true, state };
  }

  function setCheckpoint(regionId, inputState) {
    const state = cloneState(inputState);
    const region = regions.get(regionId);
    if (!region) throw new Error(`Unknown checkpoint region: ${regionId}`);
    if (region.geometry_status !== "validated_runtime") {
      return { ok: false, reason: "checkpoint_region_not_runtime_validated", state };
    }
    if (state.currentRegionId !== regionId) {
      return { ok: false, reason: "player_not_in_checkpoint_region", state };
    }
    state.checkpointId = regionId;
    return { ok: true, state };
  }

  function validateState(inputState) {
    const state = cloneState(inputState);
    const errors = [];
    if (!regions.has(state.currentRegionId)) errors.push("unknown_current_region");
    if (!states.has(state.worldStateId)) errors.push("unknown_world_state");
    for (const id of state.visitedRegionIds) if (!regions.has(id)) errors.push(`unknown_visited_region:${id}`);
    for (const id of state.abilityIds) if (!abilities.has(id)) errors.push(`unknown_ability:${id}`);
    for (const id of state.completedBeatIds) if (!beats.has(id)) errors.push(`unknown_beat:${id}`);
    if (state.checkpointId && !regions.has(state.checkpointId)) errors.push("unknown_checkpoint");
    return { valid: errors.length === 0, errors };
  }

  return Object.freeze({ createInitialState, evaluateGate, evaluateConnection, enterRegion, completeBeat, setCheckpoint, validateState });
}
