import fs from "node:fs";
import assert from "node:assert/strict";

const world = JSON.parse(fs.readFileSync("world/initial-wing.json", "utf8"));
const route = JSON.parse(fs.readFileSync("world/initial-wing-exploration.json", "utf8"));

const rooms = new Map(world.rooms.map(room => [room.id, room]));
const levels = new Map(world.levels.map(level => [level.id, level]));
const connections = new Map(world.connections.map(connection => [connection.id, connection]));
const nodes = new Map();

assert.equal(route.world_id, "initial_wing", "Route must target the initial wing");
assert.ok(route.nodes.length > 0, "Route must contain nodes");
assert.ok(route.steps.length > 1, "Route must contain at least two steps");

for (const node of route.nodes) {
  assert.ok(node.id && !nodes.has(node.id), `Duplicate or empty node ID: ${node.id}`);
  nodes.set(node.id, node);

  for (const axis of ["x", "y", "z"]) {
    assert.ok(Number.isFinite(node.position?.[axis]), `Invalid ${axis} coordinate for node ${node.id}`);
  }

  if (node.room_id) {
    assert.ok(rooms.has(node.room_id), `Unknown room ${node.room_id} in node ${node.id}`);
  }
  if (node.connection_id) {
    assert.ok(connections.has(node.connection_id), `Unknown connection ${node.connection_id} in node ${node.id}`);
  }
}

for (const [connectionId, portalData] of Object.entries(route.connections ?? {})) {
  const source = connections.get(connectionId);
  assert.ok(source, `Unknown portal connection: ${connectionId}`);

  if (source.vertical_transition) {
    assert.equal(portalData.portal, null, `Vertical connection ${connectionId} must use explicit stair waypoints, not a flat portal point`);
    continue;
  }

  assert.ok(portalData.portal, `Missing portal coordinates for ${connectionId}`);
  for (const axis of ["x", "y", "z"]) {
    assert.ok(Number.isFinite(portalData.portal[axis]), `Invalid portal ${axis} for ${connectionId}`);
  }
  assert.equal(portalData.portal.x, source.portal.x, `Portal X mismatch for ${connectionId}`);
  assert.equal(portalData.portal.z, source.portal.z, `Portal Z mismatch for ${connectionId}`);

  const fromRoom = rooms.get(source.from);
  const toRoom = rooms.get(source.to);
  assert.ok(fromRoom && toRoom, `Connection endpoints missing for ${connectionId}`);
  const fromLevel = levels.get(fromRoom.level_id);
  const toLevel = levels.get(toRoom.level_id);
  assert.ok(fromLevel && toLevel, `Level metadata missing for ${connectionId}`);
  assert.equal(fromLevel.elevation, toLevel.elevation, `Non-vertical connection crosses elevations: ${connectionId}`);
  assert.equal(portalData.portal.y, fromLevel.elevation + 0.55, `Portal elevation mismatch for ${connectionId}`);
}

for (const step of route.steps) {
  assert.ok(nodes.has(step.node_id), `Unknown route node ${step.node_id} in step ${step.id}`);
  if (step.via_connection) {
    assert.ok(connections.has(step.via_connection), `Unknown connection ${step.via_connection} in step ${step.id}`);
    assert.ok(route.connections?.[step.via_connection], `Missing route portal mapping for ${step.via_connection}`);
  }
}

assert.equal(route.steps[0].node_id, "entry", "Exploration route must start at the entry node");
assert.equal(route.steps.at(-1).node_id, "east_gallery", "Exploration route must close at the upper east gallery");

console.log(`Exploration route OK: ${route.nodes.length} nodes, ${route.steps.length} steps, ${Object.keys(route.connections ?? {}).length} portal mappings.`);
