const fs = require("node:fs");
const path = require("node:path");
const Ajv2020 = require("ajv/dist/2020");

const root = path.resolve(__dirname, "..");
const schema = JSON.parse(fs.readFileSync(path.join(root, "schemas/world-graph.schema.json"), "utf8"));
const data = JSON.parse(fs.readFileSync(path.join(root, "world/initial-wing.json"), "utf8"));
const ajv = new Ajv2020({ allErrors: true, strict: true });
const validate = ajv.compile(schema);

if (!validate(data)) {
  console.error("World graph does not conform to the JSON Schema:");
  for (const error of validate.errors ?? []) {
    console.error(`- ${error.instancePath || "/"}: ${error.message}`);
  }
  process.exit(1);
}

console.log("World graph conforms to JSON Schema draft 2020-12.");
