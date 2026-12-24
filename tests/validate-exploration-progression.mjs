import fs from "node:fs";
import assert from "node:assert/strict";

const world = JSON.parse(fs.readFileSync("world/initial-wing.json", "utf8"));
const graph = JSON.parse(fs.readFileSync("world/exploration-progression.json", "utf8"));

const regions = new Map(graph.regions.map(region => [region.id, region]));
const abilities = new Map(graph.abilities.map(ability => [ability.id, ability]));
const states = new Map(graph.world_states.map(state => [state.id, state]));
const connections = new Map(graph.connections.map(connection => [connection.id, connection]));
const gates = new Map(graph.gates.map(gate => [gate.id, gate]));
const physical = new Map(world.connections.map(connection => [connection.id, connection]));

assert.equal(graph.rules.initial_world_state, "silent");
assert.ok(states.has(graph.rules.initial_world_state), "Initial world state must exist");
assert.equal(graph.world_states.filter(state => state.default).length, 1, "Exactly one world state must be the default");

for (const region of graph.regions) {
  assert.ok(region.id && region.name, "Every region needs an ID and name");
  assert.ok(graph.rules.geometry_status_values.includes(region.geometry_status), `Unknown geometry status for ${region.id}`);
  if (region.geometry_status === "prototype_room") {
    assert.ok(region.source_room_id, `Prototype region ${region.id} must reference a physical room`);
    assert.ok(world.rooms.some(room => room.id === region.source_room_id), `Unknown physical room for ${region.id}`);
  } else {
    assert.equal(region.source_room_id, null, `Conceptual region ${region.id} must not claim a physical room`);
  }
}

for (const ability of graph.abilities) {
  assert.ok(regions.has(ability.acquired_at), `Ability ${ability.id} has unknown acquisition region`);
}
for (const connection of graph.connections) {
  assert.ok(regions.has(connection.from) && regions.has(connection.to), `Connection ${connection.id} has unknown endpoints`);
  if (connection.gate_id) assert.ok(gates.has(connection.gate_id), `Connection ${connection.id} has unknown gate`);
  if (connection.source_connection_id) {
    const source = physical.get(connection.source_connection_id);
    assert.ok(source, `Unknown physical source connection ${connection.source_connection_id}`);
    assert.equal(source.from, connection.from, `Physical source mismatch for ${connection.id}`);
    assert.equal(source.to, connection.to, `Physical destination mismatch for ${connection.id}`);
  }
}
for (const gate of graph.gates) {
  const connection = connections.get(gate.connection_id);
  assert.ok(connection, `Gate ${gate.id} references unknown connection`);
  assert.equal(connection.gate_id, gate.id, `Gate mapping mismatch for ${gate.id}`);
  for (const abilityId of gate.requires_abilities) assert.ok(abilities.has(abilityId), `Gate ${gate.id} requires unknown ability ${abilityId}`);
  for (const stateId of gate.requires_world_state) assert.ok(states.has(stateId), `Gate ${gate.id} requires unknown world state ${stateId}`);
}
for (const beat of graph.progression_beats) {
  assert.ok(regions.has(beat.region_id), `Beat ${beat.id} references unknown region`);
  for (const abilityId of beat.requires_abilities ?? []) assert.ok(abilities.has(abilityId), `Beat ${beat.id} requires unknown ability ${abilityId}`);
  for (const stateId of beat.requires_world_state ?? []) assert.ok(states.has(stateId), `Beat ${beat.id} requires unknown world state ${stateId}`);
  if (beat.set_world_state) assert.ok(states.has(beat.set_world_state), `Beat ${beat.id} sets unknown world state`);
  if (beat.grants_ability) {
    assert.ok(abilities.has(beat.grants_ability), `Beat ${beat.id} grants unknown ability`);
    assert.equal(abilities.get(beat.grants_ability).acquired_at, beat.region_id,
      `Ability ${beat.grants_ability} must be acquired in the beat's region`);
  }
}

// Validate the intended capability chain without pretending the conceptual regions are physically built.
const grants = graph.progression_beats.filter(beat => beat.grants_ability).map(beat => beat.grants_ability);
assert.deepEqual(grants, ["resonance_sense", "mechanism_attunement", "veil_step"]);
assert.ok(graph.gates.find(gate => gate.id === "archive_seal").requires_abilities.includes("resonance_sense"));
assert.ok(graph.gates.find(gate => gate.id === "workshop_lock").requires_abilities.includes("mechanism_attunement"));
assert.ok(graph.gates.find(gate => gate.id === "tower_gap").requires_abilities.includes("veil_step"));
assert.ok(graph.gates.find(gate => gate.id === "crypt_veil").requires_world_state.includes("resonance_veiled"));

// Simulate the intended unlock chain to detect inaccessible conceptual regions and softlocks.
const acquired = new Set(graph.rules.initial_abilities);
const events = new Set();
const visited = new Set(["entrance_vestibule"]);
let activeState = graph.rules.initial_world_state;
let changed = true;
while (changed) {
  changed = false;
  for (const regionId of [...visited]) {
    for (const ability of graph.abilities) {
      if (ability.acquired_at === regionId && !acquired.has(ability.id)) {
        acquired.add(ability.id);
        changed = true;
      }
    }
    for (const beat of graph.progression_beats) {
      if (beat.region_id !== regionId) continue;
      const requirementsMet = (beat.requires_abilities ?? []).every(id => acquired.has(id)) &&
        (beat.requires_world_state ?? []).every(id => id === activeState);
      if (requirementsMet && beat.world_event && !events.has(beat.world_event)) {
        events.add(beat.world_event);
        changed = true;
      }
      if (requirementsMet && beat.set_world_state && activeState !== beat.set_world_state) {
        activeState = beat.set_world_state;
        changed = true;
      }
    }
  }
  for (const connection of graph.connections) {
    if (!visited.has(connection.from)) continue;
    let open = connection.initially_open === true;
    if (connection.gate_id) {
      const gate = gates.get(connection.gate_id);
      const abilitiesMet = gate.requires_abilities.every(id => acquired.has(id));
      const statesMet = gate.requires_world_state.every(id => id === activeState);
      const eventMet = !gate.opens_when.startsWith("world_event_") ||
        events.has(gate.opens_when.slice("world_event_".length));
      open = abilitiesMet && statesMet && eventMet;
    }
    if (open && !visited.has(connection.to)) {
      visited.add(connection.to);
      changed = true;
    }
  }
}
assert.equal(visited.size, regions.size,
  `Progression contains unreachable regions: ${[...regions.keys()].filter(id => !visited.has(id)).join(", ")}`);
assert.ok(acquired.has("resonance_sense") && acquired.has("mechanism_attunement") && acquired.has("veil_step"),
  "All traversal abilities must be obtainable in the intended progression");
assert.ok(events.has("counterweight_activated"), "Tower event must be reachable and activate the return shortcut");
assert.equal(activeState, "resonance_veiled", "Alternate world state must be activated by an explicit progression beat");
assert.ok(graph.progression_beats.some(beat => beat.set_world_state === "resonance_veiled"),
  "Alternate world state needs an explicit activation beat");

console.log(`Progression graph OK: ${regions.size} regions reachable, ${connections.size} connections, ${gates.size} gates, ${grants.length} ability unlocks.`);
