import fs from "node:fs";
import assert from "node:assert/strict";

const file = new URL("../world/initial-wing.json", import.meta.url);
const data = JSON.parse(fs.readFileSync(file, "utf8"));

assert.equal(data.schema_version, "1.0", "Unsupported castle graph schema");
assert.equal(data.unit, "meter", "The blockout unit must remain explicit");
assert.ok(Array.isArray(data.levels) && data.levels.length >= 2, "At least two levels are required");

const levels = new Map(data.levels.map(level => [level.id, level]));
const rooms = new Map(data.rooms.map(room => [room.id, room]));
assert.equal(rooms.size, data.rooms.length, "Room IDs must be unique");

for (const room of data.rooms) {
  assert.ok(levels.has(room.level_id), `Unknown level in room ${room.id}`);
  const b = room.bounds;
  assert.ok(Number.isFinite(b.x_min) && Number.isFinite(b.x_max) && b.x_max > b.x_min, `Invalid X bounds: ${room.id}`);
  assert.ok(Number.isFinite(b.z_min) && Number.isFinite(b.z_max) && b.z_max > b.z_min, `Invalid Z bounds: ${room.id}`);
  assert.ok(Number.isFinite(room.clear_height) && room.clear_height > 0, `Invalid clear height: ${room.id}`);
}

const connectionIds = new Set();
const graph = new Map([...rooms.keys()].map(id => [id, []]));
for (const edge of data.connections) {
  assert.ok(!connectionIds.has(edge.id), `Duplicate connection ID: ${edge.id}`);
  connectionIds.add(edge.id);
  assert.ok(rooms.has(edge.from), `Unknown source room: ${edge.from}`);
  assert.ok(rooms.has(edge.to), `Unknown destination room: ${edge.to}`);
  assert.notEqual(edge.from, edge.to, `Self-connection is not allowed: ${edge.id}`);
  assert.ok(Number.isFinite(edge.portal?.x) && Number.isFinite(edge.portal?.z), `Missing portal coordinates: ${edge.id}`);

  const from = rooms.get(edge.from);
  const to = rooms.get(edge.to);
  const fromLevel = levels.get(from.level_id);
  const toLevel = levels.get(to.level_id);
  const isVertical = fromLevel.elevation !== toLevel.elevation;

  assert.equal(edge.vertical_transition, isVertical, `Vertical transition flag mismatch: ${edge.id}`);
  if (isVertical) {
    assert.ok(["stair","lift","ladder","ramp"].includes(edge.type), `Unsupported vertical connector: ${edge.id}`);
    assert.ok(edge.stair && edge.stair.riser_count > 0 && edge.stair.tread > 0, `Missing stair specification: ${edge.id}`);
    assert.ok(edge.stair.opening, `Missing stairwell opening: ${edge.id}`);
    const riseTotal = edge.stair.riser_count * edge.stair.riser;
    assert.ok(Math.abs(riseTotal - edge.stair.floor_to_floor) < 0.02, `Stair risers do not reach the next level: ${edge.id}`);
  } else {
    assert.equal(from.level_id, to.level_id, `Same-floor edge has inconsistent level IDs: ${edge.id}`);
  }

  graph.get(edge.from).push(edge.to);
  if (edge.bidirectional) graph.get(edge.to).push(edge.from);
}

assert.ok(rooms.has(data.entry_room), "Entry room does not exist");
const visited = new Set([data.entry_room]);
const queue = [data.entry_room];
while (queue.length) {
  const current = queue.shift();
  for (const next of graph.get(current)) {
    if (!visited.has(next)) {
      visited.add(next);
      queue.push(next);
    }
  }
}
for (const id of data.required_reachable_rooms) {
  assert.ok(visited.has(id), `Required room is unreachable in graph: ${id}`);
}

const stair = data.connections.find(edge => edge.id === "main_stair");
assert.ok(stair, "Main stair connection is required");
assert.equal(stair.stair.riser_count, 29, "The prototype stair count changed; revalidate human scale");
assert.ok(stair.stair.width >= 1.2, "Main stair is narrower than the prototype minimum");

console.log(`Castle graph OK: ${rooms.size} rooms, ${connectionIds.size} connections, ${visited.size} reachable rooms.`);
