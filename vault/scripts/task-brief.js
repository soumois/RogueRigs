// node vault/scripts/task-brief.js <global-id>
// Executor step 0 in one call (owner 2026-11-15, transcript review of 60 executor runs: about 13 separate calls at every
// start to read the same role, protocol and task nodes; owner: "for the tasks the reading protocol can be bypassed").
// Runs `git status --short` and task-start.js (same refusals, same idempotence), then writes ONE file,
// Saved/Brief/<global-id>.md (git-ignored), holding everything the Executor reads before working:
//   - the tools to use instead of raw command lines (brief-config.js of the project, tools of the crew kit);
//   - the global task node, every open subtask node in full, one line per done or cancelled subtask;
//   - agent-executor, execution-protocol, verification-levels;
//   - for each role named by an open subtask (`- agent:`): its agent-<role> node and the nodes that role always reads
//     (ROLE_EXTRAS of brief-config.js).
// Role and protocol nodes are copied without frontmatter and without their "## Relations" section (links only); a node
// they link is still resolved with path-of.js when the work needs it.
// Output: the modified files of `git status --short` (20 lines at most), the task-start.js lines, then last
// `brief: <absolute path> (<size>)`. Read that file once with the Read tool; it replaces the separate reads.
// Exit code: 0 done, 1 task-start.js refused or failed (its message is printed, no brief is written), 2 bad arguments.
const fs = require('fs');
const path = require('path');
const { spawnSync } = require('child_process');
const { idMap } = require('./path-of');

const ROOT = path.resolve(__dirname, '..', '..');
const TASKS = path.join(ROOT, 'vault', 'reference', 'tasks');
const globalId = (process.argv[2] || '').replace(/\.md$/, '');
if (!globalId) { console.error('usage: task-brief.js <global-id>'); process.exit(2); }

// What differs between projects: { ROLE_EXTRAS: { role: [node ids] }, TOOLS: '## Tools ...' }
const { ROLE_EXTRAS, TOOLS: PROJECT_TOOLS } = require('./brief-config');
const KIT = process.env.CREW_KIT || 'C:/Workspace/crew-kit';
const TOOLS = !fs.existsSync(KIT) ? PROJECT_TOOLS : `${PROJECT_TOOLS}
- Wait for a job (never a sleep to look at it again): \`node ${KIT}/wait.js --agent --in <log> --until "<regex>" [--pid <n>]\`, or \`--pid <n>\` |
  \`--exists <file>\` | \`--count <folder> <n>\`. It stops on an error line. On "run the same command again", do so: your cache is kept.
- Several frames at once: \`node ${KIT}/shots.js sheet --out <png> <folder|video|label=image> ...\` (one labelled image, frames that look the same left out),
  \`check <folder>\` (black, flat or frozen frames, without looking), \`diff <before> <after> [--out <png>]\` (what changed and where).`;

// git status: what is already modified (partial work of this task, or another agent's files)
const st = spawnSync('git', ['status', '--short'], { cwd: ROOT, encoding: 'utf8' });
const dirty = String(st.stdout || '').split(/\r?\n/).filter(Boolean);
console.log(dirty.length ? `git status: ${dirty.length} modified or untracked` : 'git status: clean');
for (const l of dirty.slice(0, 20)) console.log('  ' + l);
if (dirty.length > 20) console.log(`  ... ${dirty.length - 20} more`);

const start = spawnSync(process.execPath, [path.join(__dirname, 'task-start.js'), globalId], { cwd: ROOT, encoding: 'utf8' });
const startOut = (String(start.stdout || '') + String(start.stderr || '')).trimEnd();
if (startOut) console.log(startOut);
if (start.status !== 0) process.exit(1);

const read = f => fs.readFileSync(f, 'utf8');
const status = s => ((s.match(/^status: (.*)$/m) || [])[1] || '').trim();
const field = (s, k) => ((s.match(new RegExp('^- ' + k + ': (.*)$', 'm')) || [])[1] || '').trim();
const rel = f => path.relative(ROOT, f).replace(/\\/g, '/');
const body = s => s.replace(/^---\r?\n[\s\S]*?\r?\n---\r?\n/, '');
const noRelations = s => s.split(/^## Relations\s*$/m)[0].trimEnd();

const globalFile = path.join(TASKS, globalId + '.md');
const g = read(globalFile);
const section = (g.split(/^## Subtasks\s*$/m)[1] || '').split(/^## /m)[0];
const subs = [...section.matchAll(/^\d+\.\s+(task-\d+-\d+-[a-z0-9-]+)(?=\s|$)/gm)].map(m => m[1]);
const current = ((startOut.match(/^next: (.*)$/m) || [])[1] || '').trim();

const parts = [];
const add = (title, file, text) => parts.push(`\n\n===== ${title} (${file}) =====\n${text.trim()}`);
const ids = idMap();
const roles = [];
const doneLines = [];
add(`GLOBAL TASK ${globalId}, status ${status(g)}`, rel(globalFile), g);
for (const id of subs) {
  const f = path.join(TASKS, globalId, id + '.md');
  if (!fs.existsSync(f)) { doneLines.push(`- ${id}: node missing`); continue; }
  const s = read(f);
  if (['done', 'cancelled'].includes(status(s))) { doneLines.push(`- ${id}: ${status(s)}. ${field(s, 'result').slice(0, 300)}`); continue; }
  const role = field(s, 'agent');
  if (role && !roles.includes(role)) roles.push(role);
  add(`SUBTASK ${id}, status ${status(s)}${path.resolve(current) === f ? ', CURRENT' : ''}`, rel(f), s);
}
if (doneLines.length) parts.push(`\n\n===== SUBTASKS ALREADY CLOSED (not to redo) =====\n${doneLines.join('\n')}`);

const seen = new Set();
const missing = [];
const addNode = id => {
  if (seen.has(id)) return;
  seen.add(id);
  if (id.startsWith('file:')) {
    const f = path.join(ROOT, id.slice(5));
    if (fs.existsSync(f)) add(id.slice(5), id.slice(5), read(f)); else missing.push(id.slice(5));
    return;
  }
  if (!ids[id]) { missing.push(id); return; }
  add(`NODE ${id}`, ids[id], noRelations(body(read(path.join(ROOT, ids[id])))));
};
['agent-executor', 'execution-protocol', 'verification-levels'].forEach(addNode);
for (const role of roles) {
  if (role !== 'executor') addNode('agent-' + role);
  (ROLE_EXTRAS[role] || []).forEach(addNode);
}

const head = `# Executor brief: ${globalId}
Written by vault/scripts/task-brief.js on ${new Date().toISOString().slice(0, 19)}Z. It holds the nodes you read before working, as they are now:
do not open them again one by one. Roles of the open subtasks: ${roles.join(', ') || 'none'}. Current subtask: ${current ? rel(path.resolve(current)) : 'none'}.
The task nodes change as you close subtasks (task-next.js); this copy does not. A node linked below and not copied is
resolved with path-of.js only when the work needs it.

${TOOLS}`;
const out = path.join(ROOT, 'Saved', 'Brief', globalId + '.md');
fs.mkdirSync(path.dirname(out), { recursive: true });
const text = head + parts.join('') + '\n';
fs.writeFileSync(out, text);
for (const m of missing) console.log(`brief: no node or file ${m} (skipped)`);
console.log(`brief: ${out} (${Math.round(text.length / 1024)} KB, about ${Math.round(text.length / 4000)}k tokens${text.length > 90000 ? ', ' + text.split('\n').length + ' lines: read it in two parts with offset and limit' : ''})`);
