export function createCombatActionMachine({
  actions = {
    light: { startupMs: 110, activeMs: 100, recoveryMs: 170 },
    heavy: { startupMs: 260, activeMs: 120, recoveryMs: 470 }
  },
  bufferWindowMs = 280
} = {}) {
  const definitions = new Map(Object.entries(actions));
  let serial = 0;
  let current = null;
  let buffered = null;

  function begin(actionId, now, attackId = ++serial) {
    const definition = definitions.get(actionId);
    if (!definition) throw new Error(`Unknown combat action: ${actionId}`);
    current = {
      actionId, attackId, startedAt: now,
      startupEndsAt: now + definition.startupMs,
      activeEndsAt: now + definition.startupMs + definition.activeMs,
      endsAt: now + definition.startupMs + definition.activeMs + definition.recoveryMs,
      phase: "startup", hitWindowEmitted: false
    };
    return current;
  }

  function request(actionId, now) {
    if (!definitions.has(actionId)) throw new Error(`Unknown combat action: ${actionId}`);
    if (!current) {
      const action = begin(actionId, now);
      return { accepted: true, buffered: false, attackId: action.attackId };
    }
    if (buffered || now > current.endsAt - bufferWindowMs) {
      return { accepted: false, reason: buffered ? "buffer_full" : "outside_buffer_window" };
    }
    const attackId = ++serial;
    buffered = { actionId, attackId, expiresAt: now + bufferWindowMs };
    return { accepted: true, buffered: true, attackId };
  }

  function update(now) {
    const events = [];
    let guard = 0;
    while (current && guard++ < 3) {
      if (!current.hitWindowEmitted && now >= current.startupEndsAt) {
        current.hitWindowEmitted = true;
        current.phase = "active";
        events.push({ type: "hit_window_open", actionId: current.actionId, attackId: current.attackId });
      }
      if (now >= current.activeEndsAt && current.phase === "active") {
        current.phase = "recovery";
        events.push({ type: "recovery_started", actionId: current.actionId, attackId: current.attackId });
      }
      if (now < current.endsAt) break;
      events.push({ type: "completed", actionId: current.actionId, attackId: current.attackId });
      current = null;
      if (buffered) {
        const next = buffered;
        buffered = null;
        if (now <= next.expiresAt + 1) begin(next.actionId, Math.max(now, 0), next.attackId);
      }
    }
    return events;
  }

  function snapshot(now = 0) {
    if (!current) return { busy: false, phase: "idle", actionId: null, attackId: null, bufferedActionId: buffered?.actionId ?? null, remainingMs: 0 };
    return {
      busy: true, phase: current.phase, actionId: current.actionId, attackId: current.attackId,
      bufferedActionId: buffered?.actionId ?? null,
      remainingMs: Math.max(0, current.endsAt - now)
    };
  }

  function reset() { current = null; buffered = null; serial = 0; }
  return Object.freeze({ request, update, snapshot, reset });
}
