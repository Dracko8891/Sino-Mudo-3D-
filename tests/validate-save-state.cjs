const fs = require("node:fs");
const path = require("node:path");
const Ajv2020 = require("ajv/dist/2020");

const root = path.resolve(__dirname, "..");
const read = file => JSON.parse(fs.readFileSync(path.join(root, file), "utf8"));
const schema = read("schemas/save-state.schema.json");
const save = read("world/save-state-fixture.json");
const progression = read("world/exploration-progression.json");
const ajv = new Ajv2020({ allErrors: true, strict: true });
const validate = ajv.compile(schema);

if (!validate(save)) {
  console.error("Save-state fixture does not conform to JSON Schema:");
  for (const error of validate.errors ?? []) console.error(`- ${error.instancePath || "/"}: ${error.message}`);
  process.exit(1);
}

const regions = new Map(progression.regions.map(item => [item.id, item]));
const abilities = new Set(progression.abilities.map(item => item.id));
const states = new Set(progression.world_states.map(item => item.id));
const beats = new Set(progression.progression_beats.map(item => item.id));
const shortcuts = new Set(progression.connections.filter(item => item.kind === "shortcut").map(item => item.id));
const events = new Set(progression.progression_beats.flatMap(item => item.world_event ? [item.world_event] : []));

const errors = [];
if (!regions.has(save.currentRegionId)) errors.push("unknown_current_region");
else if (regions.get(save.currentRegionId).geometry_status === "conceptual_only") errors.push("current_region_is_conceptual");
if (!states.has(save.worldStateId)) errors.push("unknown_world_state");
for (const id of save.visitedRegionIds) {
  const region = regions.get(id);
  if (!region) errors.push(`unknown_visited_region:${id}`);
  else if (region.geometry_status === "conceptual_only") errors.push(`visited_region_is_conceptual:${id}`);
}
if (!save.visitedRegionIds.includes(save.currentRegionId)) errors.push("current_region_not_marked_visited");
for (const id of save.abilityIds) if (!abilities.has(id)) errors.push(`unknown_ability:${id}`);
for (const id of save.completedBeatIds) if (!beats.has(id)) errors.push(`unknown_beat:${id}`);
for (const id of save.worldEventIds) if (!events.has(id)) errors.push(`unknown_world_event:${id}`);
for (const id of save.unlockedShortcutIds) if (!shortcuts.has(id)) errors.push(`unknown_shortcut:${id}`);
if (save.checkpointId) {
  const checkpoint = regions.get(save.checkpointId);
  if (!checkpoint) errors.push("unknown_checkpoint");
  else if (checkpoint.geometry_status !== "validated_runtime") errors.push("checkpoint_not_runtime_validated");
}
if (errors.length) {
  console.error("Save-state semantic validation failed:");
  for (const error of errors) console.error(`- ${error}`);
  process.exit(1);
}
console.log("Save-state fixture conforms to JSON Schema and progression references.");
