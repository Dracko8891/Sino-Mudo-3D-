import fs from "node:fs";
import path from "node:path";
import { fileURLToPath } from "node:url";

const here = path.dirname(fileURLToPath(import.meta.url));
const graphPath = path.resolve(here, "../world/initial-wing.json");
const data = JSON.parse(fs.readFileSync(graphPath, "utf8"));
const strict = process.argv.includes("--strict");
const EPS = 0.001;

const issues = [];
const levels = new Map(data.levels.map(level => [level.id, level]));
const rooms = new Map(data.rooms.map(room => [room.id, room]));

function overlapLength(aMin, aMax, bMin, bMax) {
  return Math.max(0, Math.min(aMax, bMax) - Math.max(aMin, bMin));
}

function footprintOverlap(a, b) {
  const x = overlapLength(a.bounds.x_min, a.bounds.x_max, b.bounds.x_min, b.bounds.x_max);
  const z = overlapLength(a.bounds.z_min, a.bounds.z_max, b.bounds.z_min, b.bounds.z_max);
  return x > EPS && z > EPS ? { area: x * z, x, z } : null;
}

for (const room of data.rooms) {
  if (!levels.has(room.level_id)) {
    issues.push({ severity: "ERROR", code: "UNKNOWN_LEVEL", subject: room.id, detail: room.level_id });
  }
}

for (let i = 0; i < data.rooms.length; i += 1) {
  for (let j = i + 1; j < data.rooms.length; j += 1) {
    const a = data.rooms[i];
    const b = data.rooms[j];
    const levelA = levels.get(a.level_id);
    const levelB = levels.get(b.level_id);
    if (!levelA || !levelB || levelA.elevation === levelB.elevation) continue;

    const lower = levelA.elevation < levelB.elevation ? a : b;
    const upper = lower === a ? b : a;
    const lowerLevel = levels.get(lower.level_id);
    const upperLevel = levels.get(upper.level_id);
    const footprint = footprintOverlap(lower, upper);
    if (!footprint) continue;

    const lowerTop = lowerLevel.elevation + lower.clear_height;
    if (lowerTop <= upperLevel.elevation + EPS) continue;

    const declaredClass = lower.volume_class;
    const opening = (upper.floor_openings ?? upper.exclusions ?? []).some(item => {
      const bnd = item.bounds;
      if (!bnd) return false;
      const ix = overlapLength(lower.bounds.x_min, lower.bounds.x_max, bnd.x_min, bnd.x_max);
      const iz = overlapLength(lower.bounds.z_min, lower.bounds.z_max, bnd.z_min, bnd.z_max);
      return ix * iz >= footprint.area - EPS;
    });

    if (declaredClass === "double_height" || declaredClass === "atrium" || declaredClass === "open_to_above") {
      if (!opening) {
        issues.push({
          severity: "BLOCKER",
          code: "DOUBLE_HEIGHT_WITHOUT_FLOOR_VOID",
          subject: `${lower.id} -> ${upper.id}`,
          detail: "Double-height/open volume overlaps an upper room footprint without a covering-floor opening that resolves the overlap."
        });
      }
    } else {
      issues.push({
        severity: "BLOCKER",
        code: "UNRESOLVED_VERTICAL_OVERLAP",
        subject: `${lower.id} -> ${upper.id}`,
        detail: `Lower volume reaches ${lowerTop.toFixed(3)} m; upper level starts at ${upperLevel.elevation.toFixed(3)} m; overlapping plan area ${footprint.area.toFixed(2)} m². Classify and dimension the space before approval.`
      });
    }
  }
}

for (const edge of data.connections) {
  const portal = edge.portal ?? {};
  if (!(Number.isFinite(portal.width) && portal.width > 0 && Number.isFinite(portal.height) && portal.height > 0)) {
    issues.push({
      severity: "BLOCKER",
      code: "PORTAL_DIMENSIONS_MISSING",
      subject: edge.id,
      detail: "Portal center exists, but positive clear width and height are not recorded."
    });
  }
  if (edge.vertical_transition && edge.type === "stair") {
    const stair = edge.stair ?? {};
    for (const field of ["landing_bottom", "landing_top", "head_clearance"]) {
      if (!(Number.isFinite(stair[field]) && stair[field] > 0)) {
        issues.push({
          severity: "BLOCKER",
          code: "STAIR_CLEARANCE_DATA_MISSING",
          subject: edge.id,
          detail: `Missing measured positive stair field: ${field}.`
        });
      }
    }
  }
}

const counts = issues.reduce((acc, issue) => {
  acc[issue.severity] = (acc[issue.severity] ?? 0) + 1;
  return acc;
}, {});

console.log(`Architecture audit: ${issues.length} issue(s).`);
console.log(`Blockers: ${counts.BLOCKER ?? 0}; errors: ${counts.ERROR ?? 0}.`);
for (const issue of issues) {
  console.log(`[${issue.severity}] ${issue.code} | ${issue.subject} | ${issue.detail}`);
}

if (strict && issues.length > 0) {
  process.exitCode = 1;
} else if (issues.length > 0) {
  console.log("RESULT: BLOCKED (report-only mode; use --strict to fail CI).");
} else {
  console.log("RESULT: PASS");
}
