// node vault/scripts/task-brief.js <global-id>
// Executor step 0 in one call (owner 2026-11-15, transcript review of 60 executor runs: about 13 separate calls at every
// start to read the same role, protocol and task nodes; owner: "for the tasks the reading protocol can be bypassed").
// Runs `git status --short` and task-start.js (same refusals, same idempotence), then writes ONE file,
// Saved/Brief/<global-id>.md (git-ignored), holding everything the Executor reads before working:
//   - the tools to use instead of raw command lines (Tools/unreal/ue.js, mcp-client.js, capture, task scripts);
//   - the global task node, every open subtask node in full, one line per done or cancelled subtask;
//   - agent-executor, execution-protocol, verification-levels;
//   - for each role named by an open subtask (`- agent:`): its agent-<role> node and the nodes that role always reads
//     (cpp: build-toolchain; bp: bp-mcp-lessons and Tools/unreal/mcp-tool-sheet.md; capture: tool-capture; doc: _authoring;
//     art, 3d: art-3d-lessons).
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

const ROLE_EXTRAS = {
  cpp: ['build-toolchain'],
  bp: ['bp-mcp-lessons', 'file:Tools/unreal/mcp-tool-sheet.md'],
  capture: ['tool-capture'],
  doc: ['_authoring'],
  art: ['art-3d-lessons'],
  '3d': ['art-3d-lessons'],
};

const TOOLS = `## Tools: use these, never the raw command lines or a script of your own
- Build, tests, editor (same call from Bash and PowerShell, short answer; raw output in Saved/Logs/ue-last.log):
  \`node Tools/unreal/ue.js build\` | \`test <prefix> [--render]\` | \`py <script.py>\` | \`editor status|open|close\`
  (\`editor open\` returns when the MCP server answers: no sleep or polling loop; \`build\` refuses while the editor runs).
- Unreal MCP when the mcp__unreal tools are not loaded (usual: the editor was closed when you started):
  \`node Tools/unreal/mcp-client.js call <toolset> <tool> '<json>'\` | \`batch <calls.json>\` | \`describe <toolset> [filter] [--schema]\`
  | \`toolsets\` | \`tree <WBP>\` | \`brushes\`, or \`require\` it in a Node script. Never write your own JSON-RPC client.
- Captures: \`node Tools/capture/capture.js\` (game frames), \`node Tools/capture/sheet.js --out <png> [--crop x,y,w,h] [--zoom Z] <label>=<image> ...\`
  (comparison sheets, crops and zooms: no ffmpeg or Python image script by hand).
- Close a subtask: \`node vault/scripts/task-next.js <global> <subtask> <runs> "<result>"\`; the next open subtask is started
  by itself, its path is on the last line \`next: <path>\` (its node is already below).
- A vault node by id: \`node vault/scripts/path-of.js <id> [<id>...]\`.`;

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
