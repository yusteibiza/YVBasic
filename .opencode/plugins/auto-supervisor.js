// AutoSupervisor Plugin for OpenCode 2.x
// This plugin watches for idle or turn completion events on the main session
// and automatically sends a continuation message if there are pending tasks.
// It also provides simple enable/disable via the "active" option.

module.exports = function (ctx) {
  const active = ctx.options?.active !== false; // default true
  const log = [];
  const MAX_RETRIES = 3;

  // Helper to send a continuation message
  async function sendContinue(sessionId) {
    const message = 'Continúa con la siguiente tarea pendiente del plan de desarrollo. No esperes mi confirmación';
    let attempts = 0;
    while (attempts <= MAX_RETRIES) {
      try {
        // Attempt to post a message to the session
        await ctx.session.postMessage(sessionId, { content: message });
        log.push(`✅ Sent continuation to ${sessionId}`);
        return;
      } catch (e) {
        attempts++;
        log.push(`❌ Failed attempt ${attempts} to send continuation to ${sessionId}: ${e.message}`);
        if (attempts > MAX_RETRIES) {
          log.push(`💢 Giving up after ${MAX_RETRIES} retries`);
          return;
        }
        // Wait a short back‑off before retrying
        await new Promise(r => setTimeout(r, 500 * attempts));
      }
    }
  }

  // Retrieve pending tasks from the session plan
  async function hasPendingTasks(sessionId) {
    try {
      const plan = await ctx.session.getPlan(sessionId);
      // The plan structure is not strictly defined; try common shapes
      if (!plan) return false;
      if (Array.isArray(plan.pending)) return plan.pending.length > 0;
      if (Array.isArray(plan.tasks)) {
        return plan.tasks.some(t => t.status === 'pending');
      }
      return false;
    } catch (e) {
      log.push(`⚠️ Error fetching plan for ${sessionId}: ${e.message}`);
      return false;
    }
  }

  // Hook into the session idle event (OpenCode 2.x)
  ctx.session.hook('idle', async (event) => {
    if (!active) return;
    const sessionId = event.sessionID;
    const pending = await hasPendingTasks(sessionId);
    if (pending) {
      await sendContinue(sessionId);
    }
  });

  // Also hook into explicit turn completion (if available)
  ctx.session.hook('turn.completed', async (event) => {
    if (!active) return;
    const sessionId = event.sessionID;
    const pending = await hasPendingTasks(sessionId);
    if (pending) {
      await sendContinue(sessionId);
    }
  });

  // Log on shutdown
  ctx.session.hook('shutdown', () => {
    console.log('AutoSupervisor log:', log.join('\n'));
  });

  // Return a cleanup function
  return () => {
    log.push('AutoSupervisor stopped');
  };
};
