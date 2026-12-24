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

// Route nodes assigned to rooms must sit inside the room bounds and at its walkable elevation.
for (const node of route.nodes) {
  if (!node.room_id) continue;
  const room = rooms.get(node.room_id);
  const level = levels.get(room.level_id);
  assert.ok(node.position.x >= room.bounds.x_min && node.position.x <= room.bounds.x_max,
    `Node ${node.id} is outside room ${room.id} on X`);
  assert.ok(node.position.z >= room.bounds.z_min && node.position.z <= room.bounds.z_max,
    `Node ${node.id} is outside room ${room.id} on Z`);
  assert.equal(node.position.y, level.elevation + 0.55,
    `Node ${node.id} is not at the expected walkable elevation for ${room.id}`);
}

// Every authored route edge must connect the rooms represented by its adjacent route nodes.
for (let i = 1; i < route.steps.length; i++) {
  const step = route.steps[i];
  if (!step.via_connection) continue;
  const previousNode = nodes.get(route.steps[i - 1].node_id);
  const currentNode = nodes.get(step.node_id);
  const source = connections.get(step.via_connection);
  assert.ok(previousNode && currentNode && source, `Incomplete route edge at step ${step.id}`);

  if (source.vertical_transition) {
    assert.equal(previousNode.connection_id, step.via_connection,
      `Previous node must identify the vertical connector at step ${step.id}`);
    assert.equal(currentNode.connection_id, step.via_connection,
      `Current node must identify the vertical connector at step ${step.id}`);
  } else {
    const forward = previousNode.room_id === source.from && currentNode.room_id === source.to;
    const reverse = source.bidirectional && previousNode.room_id === source.to && currentNode.room_id === source.from;
    assert.ok(forward || reverse, `Route step ${step.id} does not match the physical connection endpoints`);
  }
}

// The stair route must trace the individual tread tops instead of drawing a straight line between floors.
const stairConnection = connections.get("main_stair");
const stairRoute = route.connections?.main_stair;
const stairBase = nodes.get("stair_base");
const stairTop = nodes.get("stair_top");
assert.ok(stairConnection?.stair && stairRoute, "Main stair metadata and route must exist");
assert.equal(stairRoute.geometry, "stair_tread_centerline", "Main stair route must identify its tread centerline");
assert.equal(stairRoute.waypoints?.length, stairConnection.stair.riser_count,
  "Stair waypoint count must match the riser count");
const expectedRise = stairConnection.stair.floor_to_floor / stairConnection.stair.riser_count;
for (let i = 0; i < stairRoute.waypoints.length; i++) {
  const point = stairRoute.waypoints[i];
  assert.ok(Number.isFinite(point.x) && Number.isFinite(point.y) && Number.isFinite(point.z),
    `Invalid stair waypoint ${i + 1}`);
  assert.equal(point.x, stairBase.position.x, `Stair waypoint ${i + 1} deviates from stair centerline`);
  assert.ok(Math.abs(point.y - (stairBase.position.y + (i + 1) * expectedRise)) < 0.00001,
    `Stair waypoint ${i + 1} has incorrect elevation`);
  assert.ok(Math.abs(point.z - (stairBase.position.z - i * stairConnection.stair.tread)) < 0.00001,
    `Stair waypoint ${i + 1} has incorrect tread position`);
}
const lastStairPoint = stairRoute.waypoints.at(-1);
assert.equal(lastStairPoint.y, stairTop.position.y, "Last tread must meet the upper landing elevation");

// Static guard: the viewer must consume waypoints, not only the portal endpoints.
const prototype = fs.readFileSync("prototype/architecture-diagnostic.html", "utf8");
assert.ok(prototype.includes("connection.waypoints"), "Architecture viewer must render explicit stair waypoints");
assert.ok(prototype.includes("routeNext"), "Architecture viewer must expose route step navigation");
assert.ok(prototype.includes("initial-wing-exploration.json"), "Architecture viewer must load the authoritative route data");

assert.equal(route.steps[0].node_id, "entry", "Exploration route must start at the entry node");
assert.equal(route.steps.at(-1).node_id, "east_gallery", "Exploration route must close at the upper east gallery");

console.log(`Exploration route OK: ${route.nodes.length} nodes, ${route.steps.length} steps, ${Object.keys(route.connections ?? {}).length} portal mappings, ${stairRoute.waypoints.length} stair waypoints.`);
