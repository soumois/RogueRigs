#!/usr/bin/env node
// Context of an agent run at its last turn, and the relay's choice after an executor stops on an owner wait
// (owner 2026-11-22, task-584; rule in execution-protocol step 5.8).
// Usage: node vault/scripts/agent-context.js <agent-id or its first 8+ characters> [<global-id>]
// Prints one line: `<agent-id> <type> "<description>": last turn <N>k tokens, peak <P>k, <T> turns`, then, with a
// global id, `<global-id>: family <f>, level <l>` and the verdict `fresh executor (<reasons>)` or `resume the same executor`.
// Fresh when the context of the last turn is over cost-rates.json freshExecutor.contextTokens (120k) or the global is
// complex (family in freshExecutor.complexFamilies or verification_level in freshExecutor.complexLevels); values
// provisional, owner 2026-11-22. Without a global id the verdict uses the context only.
// Read only, called by the relay after an owner wait; never during a run (no mid-run handover, task-508).
// Source: the agent transcript (~/.claude/projects/<slug>/<session>/subagents/agent-<id>.jsonl, plus extraProjectSlugs);
// once the transcript is gone, the trace saved in usage-snapshot.json. Machine-local, nothing is sent anywhere.
const fs = require('fs'), path = require('path'), os = require('os');

const [idArg, globalArg] = process.argv.slice(2);
if (!idArg || idArg.length < 8) { console.error('Usage: node vault/scripts/agent-context.js <agent-id (8+ characters)> [<global-id>]'); process.exit(1); }
const repo = path.resolve(__dirname, '..', '..');
const RATES = JSON.parse(fs.readFileSync(path.join(__dirname, 'cost-rates.json'), 'utf8'));
const FRESH = RATES.freshExecutor || {};
const limit = FRESH.contextTokens || 120000;
const k = n => Math.round(n / 1000) + 'k';

const slugs = [repo.replace(/[:\\/ ]/g, '-'), ...(RATES.extraProjectSlugs || [])].filter((s, i, all) => all.indexOf(s) === i);
let found = null;
for (const s of slugs) {
  const dir = path.join(os.homedir(), '.claude', 'projects', s);
  if (!fs.existsSync(dir)) continue;
  for (const session of fs.readdirSync(dir)) {
    const sub = path.join(dir, session, 'subagents');
    if (!fs.existsSync(sub)) continue;
    const f = fs.readdirSync(sub).find(n => n.startsWith('agent-' + idArg) && n.endsWith('.jsonl'));
    if (f) { found = { file: path.join(sub, f), id: f.slice(6, -6) }; break; }
  }
  if (found) break;
}

let rec;
if (found) {
  let meta = {};
  try { meta = JSON.parse(fs.readFileSync(found.file.replace(/\.jsonl$/, '.meta.json'), 'utf8')); } catch {}
  const byId = new Map();
  for (const line of fs.readFileSync(found.file, 'utf8').split('\n')) {
    if (!line) continue;
    let j; try { j = JSON.parse(line); } catch { continue; }
    const m = j.message;
    if (j.type !== 'assistant' || !m || !m.id || !m.usage) continue;
    const u = m.usage;
    byId.delete(m.id); // last entry per message id, kept in the order of its last write
    byId.set(m.id, (u.input_tokens || 0) + (u.cache_creation_input_tokens || 0) + (u.cache_read_input_tokens || 0));
  }
  const ctx = [...byId.values()];
  rec = { id: found.id, type: meta.agentType || 'agent', desc: meta.description || '', last: ctx.length ? ctx[ctx.length - 1] : 0, peak: Math.max(0, ...ctx), turns: ctx.length, source: 'transcript' };
} else {
  const snap = JSON.parse(fs.readFileSync(path.join(__dirname, 'usage-snapshot.json'), 'utf8'));
  const r = (snap.records || []).find(x => x.kind === 'agent' && String(x.id).startsWith(idArg));
  if (!r) { console.error(`No agent ${idArg}: no transcript and no snapshot record.`); process.exit(2); }
  const turns = (r.agentTrace && r.agentTrace.turns) || [];
  rec = { id: r.id, type: r.type, desc: r.desc, last: turns.length ? turns[turns.length - 1].contextTokens : r.peakCtx, peak: r.peakCtx, turns: r.calls,
    source: turns.length ? 'snapshot trace' : 'snapshot peak (no trace: last turn unknown)' };
}
console.log(`${rec.id} ${rec.type} "${rec.desc}": last turn ${k(rec.last)} tokens, peak ${k(rec.peak)}, ${rec.turns} turns (${rec.source})`);

const reasons = [];
if (rec.last > limit) reasons.push(`context ${k(rec.last)} > ${k(limit)}`);
if (globalArg) {
  const id = globalArg.replace(/\.md$/, '');
  const file = path.join(repo, 'vault', 'reference', 'tasks', id + '.md');
  if (!fs.existsSync(file)) { console.error(`No global node vault/reference/tasks/${id}.md`); process.exit(2); }
  const text = fs.readFileSync(file, 'utf8');
  const field = n => ((text.match(new RegExp(`^- ${n}: *(.*)$`, 'm')) || [])[1] || 'none').trim();
  const family = field('family'), level = field('verification_level');
  console.log(`${id}: family ${family}, level ${level}`);
  if ((FRESH.complexFamilies || ['gros']).includes(family) || (FRESH.complexLevels || ['exploratory']).includes(level)) reasons.push(`complex: ${family}/${level}`);
}
console.log(reasons.length ? `fresh executor (${reasons.join('; ')})` : `resume the same executor (context ${k(rec.last)} <= ${k(limit)}${globalArg ? ', not complex' : ''})`);
