export function createWardenCombatAI({
  telegraphMs = 650,
  attackMs = 140,
  recoveryMs = 900,
  cooldownMs = 2600,
  engageRange = 4.8
} = {}) {
  for (const [name, value] of Object.entries({ telegraphMs, attackMs, recoveryMs, cooldownMs, engageRange })) {
    if (!Number.isFinite(value) || value < 0) throw new RangeError(`Invalid ${name}`);
  }
  let phase = "idle";
  let phaseEndsAt = 0;
  let nextAttackAt = 0;
  let attackId = 0;
  let lastStartedAt = null;

  function begin(now, source) {
    attackId += 1;
    lastStartedAt = now;
    phase = "telegraph";
    phaseEndsAt = now + telegraphMs;
    nextAttackAt = now + cooldownMs;
    return { type: "telegraph_started", attackId, source, at: now, endsAt: phaseEndsAt };
  }

  function trigger(now) {
    if (!Number.isFinite(now)) throw new TypeError("now must be finite");
    if (phase !== "idle") return { accepted: false, reason: "warden_busy" };
    return { accepted: true, event: begin(now, "manual") };
  }

  function update(now, { enabled = false, distance = Infinity } = {}) {
    if (!Number.isFinite(now)) throw new TypeError("now must be finite");
    const events = [];
    if (phase === "idle" && enabled && distance <= engageRange && now >= nextAttackAt) {
      events.push(begin(now, "ai"));
    }
    let guard = 0;
    while (phase !== "idle" && guard++ < 4 && now >= phaseEndsAt) {
      if (phase === "telegraph") {
        phase = "attack";
        phaseEndsAt += attackMs;
        events.push({ type: "strike", attackId, at: now });
      } else if (phase === "attack") {
        phase = "recover";
        phaseEndsAt += recoveryMs;
        events.push({ type: "recovery_started", attackId, at: now, endsAt: phaseEndsAt });
      } else if (phase === "recover") {
        const completedId = attackId;
        phase = "idle";
        events.push({ type: "completed", attackId: completedId, at: now });
      }
    }
    return events;
  }

  function interrupt(now) {
    if (!Number.isFinite(now)) throw new TypeError("now must be finite");
    if (phase !== "telegraph" && phase !== "attack") return false;
    phase = "recover";
    phaseEndsAt = now + recoveryMs;
    return true;
  }

  function snapshot() {
    return Object.freeze({ phase, attackId, phaseEndsAt, nextAttackAt, lastStartedAt });
  }

  function reset() {
    phase = "idle";
    phaseEndsAt = 0;
    nextAttackAt = 0;
    attackId = 0;
    lastStartedAt = null;
  }

  return Object.freeze({ trigger, update, interrupt, snapshot, reset });
}
