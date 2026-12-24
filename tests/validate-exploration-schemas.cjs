const fs = require("node:fs");
const path = require("node:path");
const Ajv2020 = require("ajv/dist/2020");

const root = path.resolve(__dirname, "..");
const ajv = new Ajv2020({ allErrors: true, strict: true });
const cases = [
  ["exploration progression", "schemas/exploration-progression.schema.json", "world/exploration-progression.json"],
  ["exploration route", "schemas/exploration-route.schema.json", "world/initial-wing-exploration.json"],
  ["persistent save state", "schemas/save-state.schema.json", "world/save-state-fixture.json"]
];

let failed = false;
for (const [label, schemaPath, dataPath] of cases) {
  const schema = JSON.parse(fs.readFileSync(path.join(root, schemaPath), "utf8"));
  const data = JSON.parse(fs.readFileSync(path.join(root, dataPath), "utf8"));
  const validate = ajv.compile(schema);
  if (!validate(data)) {
    failed = true;
    console.error(`${label} does not conform to JSON Schema:`);
    for (const error of validate.errors ?? []) {
      console.error(`- ${error.instancePath || "/"}: ${error.message}`);
    }
  } else {
    console.log(`${label} conforms to JSON Schema draft 2020-12.`);
  }
}
if (failed) process.exit(1);
