#!/usr/bin/env node
// Rogue Rigs - one entry for the Unreal command lines the executors retyped in every task (owner 2026-11-15, transcript
// review of 60 executor runs: 110 builds, 39 test runs, 84 editor launch / process calls, 51 sleep loops and 29 headless
// Python runs, each hand-quoted for Bash or PowerShell, 34 of them failed on quoting, a running editor or a blocked sleep).
// Same call from Bash and PowerShell, no quoting of engine paths, and a short answer instead of the raw engine log.
// Node 18+, no dependencies. Engine folder: RR_UE_ROOT, default C:/Program Files/Epic Games/UE_5.8.
//
//   node Tools/unreal/ue.js build [--force]            build RogueRigsEditor Win64 Development (editor closed)
//   node Tools/unreal/ue.js test <prefix> [--render]   headless automation tests, e.g. RogueRigs.Dig (see build-toolchain
//                                                      for the test scope); --render = -RenderOffScreen (Niagara checks)
//   node Tools/unreal/ue.js py <script.py> [--render]  headless -ExecutePythonScript, prints the LogPython lines only
//   node Tools/unreal/ue.js assets <sheet.json>       icons, material instances, Blueprints and weapon entry from a JSON sheet
//                                                      (format: head of Tools/unreal/assets.py), instead of a script per asset
//   node Tools/unreal/ue.js editor status              process and MCP server state, one line
//   node Tools/unreal/ue.js editor open                launches the editor if needed and waits until the MCP server answers
//   node Tools/unreal/ue.js editor close [--kill]      asks the editor to close and waits for the process to end
// Options: --timeout <seconds> (build 1800, test 900, py 600, editor open 300, editor close 90), --raw (print every line).
//
// Output: `build OK (41s)`, or the compiler and linker error lines (file(line): error ...) and `build FAILED (exit 6)`.
//         `tests RogueRigs.Dig: 12 passed, 1 failed (48s)`, then each failed test with its error lines.
// Exit code: 0 done, 1 failed (build, a test, the script, the editor did not open or close), 2 bad arguments,
//            3 refused (build with the editor running: close it first, or --force).
// The full engine output of the last run is kept in Saved/Logs/ue-last.log (git-ignored) for the rare case it is needed.

const fs = require('fs');
const path = require('path');
const { spawn, spawnSync } = require('child_process');

const REPO = path.resolve(__dirname, '..', '..');
const UPROJECT = path.join(REPO, 'RogueRigs.uproject');
const UE = process.env.RR_UE_ROOT || 'C:/Program Files/Epic Games/UE_5.8';
const BUILD_BAT = path.join(UE, 'Engine', 'Build', 'BatchFiles', 'Build.bat');
const EDITOR = path.join(UE, 'Engine', 'Binaries', 'Win64', 'UnrealEditor.exe');
const EDITOR_CMD = path.join(UE, 'Engine', 'Binaries', 'Win64', 'UnrealEditor-Cmd.exe');
const MCP_URL = process.env.RR_MCP_URL || 'http://127.0.0.1:8000/mcp';
const LOG_DIR = path.join(REPO, 'Saved', 'Logs');
const LAST_LOG = path.join(LOG_DIR, 'ue-last.log');
const GAME_LOG = path.join(LOG_DIR, 'RogueRigs.log');

const argv = process.argv.slice(2);
const flag = (name) => { const i = argv.indexOf(name); if (i < 0) return false; argv.splice(i, 1); return true; };
const option = (name) => { const i = argv.indexOf(name); if (i < 0) return null; const v = argv[i + 1]; argv.splice(i, 2); return v; };
const RAW = flag('--raw');
const TIMEOUT = Number(option('--timeout')) || 0;
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const secs = (t0) => `${Math.round((Date.now() - t0) / 1000)}s`;
const bad = (msg) => { console.error(`ue: ${msg}`); process.exit(2); };

// Runs a child to its end, keeps its whole output in Saved/Logs/ue-last.log and returns { code, lines }.
function run(file, args, { shell = false, timeout }) {
  return new Promise((resolve) => {
    fs.mkdirSync(LOG_DIR, { recursive: true });
    const log = fs.createWriteStream(LAST_LOG);
    const child = shell
      ? spawn(`"${file}" ${args.map((a) => (/[\s"]/.test(a) ? `"${a}"` : a)).join(' ')}`, { shell: true, cwd: REPO, windowsHide: true })
      : spawn(file, args, { cwd: REPO, windowsHide: true });
    let buf = '';
    let timedOut = false;
    const lines = [];
    const feed = (d) => { log.write(d); buf += d; const parts = buf.split(/\r?\n/); buf = parts.pop(); for (const l of parts) { lines.push(l); if (RAW) console.log(l); } };
    child.stdout.on('data', feed);
    child.stderr.on('data', feed);
    const timer = setTimeout(() => { timedOut = true; spawnSync('taskkill', ['/PID', String(child.pid), '/T', '/F']); }, timeout * 1000);
    child.on('error', (e) => { clearTimeout(timer); log.end(); resolve({ code: 1, lines: [`cannot start ${file}: ${e.message}`], timedOut }); });
    child.on('close', (code) => { clearTimeout(timer); if (buf) lines.push(buf); log.end(); resolve({ code: code === null ? 1 : code, lines, timedOut }); });
  });
}

function editorPids() {
  const r = spawnSync('tasklist', ['/FI', 'IMAGENAME eq UnrealEditor.exe', '/FO', 'CSV', '/NH'], { encoding: 'utf8' });
  return [...String(r.stdout || '').matchAll(/"UnrealEditor\.exe","(\d+)"/gi)].map((m) => Number(m[1]));
}

async function mcpReady() {
  try {
    const r = await fetch(MCP_URL, {
      method: 'POST',
      headers: { 'content-type': 'application/json', accept: 'application/json, text/event-stream' },
      body: JSON.stringify({ jsonrpc: '2.0', id: 1, method: 'initialize', params: { protocolVersion: '2025-03-26', capabilities: {}, clientInfo: { name: 'rr-ue', version: '1' } } }),
      signal: AbortSignal.timeout(3000),
    });
    return r.ok;
  } catch { return false; }
}

const unique = (list) => [...new Set(list)];

async function build() {
  const force = flag('--force');
  const pids = editorPids();
  if (pids.length && !force) {
    console.error(`ue build: refused, the editor is running (pid ${pids.join(', ')}). Close it first: node Tools/unreal/ue.js editor close`);
    process.exit(3);
  }
  const t0 = Date.now();
  const r = await run(BUILD_BAT, ['RogueRigsEditor', 'Win64', 'Development', `-Project=${UPROJECT}`, '-WaitMutex'], { shell: true, timeout: TIMEOUT || 1800 });
  if (r.code === 0) { console.log(`build OK (${secs(t0)})`); return 0; }
  // compiler, linker and UBT errors; project warnings only (the engine-header C4996 warnings are expected)
  const errors = unique(r.lines.filter((l) => /\berror\b|fatal error|LNK\d{4}|Unable to build|ERROR:/i.test(l) && !/^\s*0 error/i.test(l)).map((l) => l.trim().replace(REPO + path.sep, '')));
  for (const l of errors.slice(0, 40)) console.log(l);
  if (errors.length > 40) console.log(`... ${errors.length - 40} more error lines in ${path.relative(REPO, LAST_LOG)}`);
  if (!errors.length) for (const l of r.lines.slice(-15)) console.log(l);
  console.log(`build FAILED (exit ${r.code}${r.timedOut ? ', timeout' : ''}, ${secs(t0)})`);
  return 1;
}

function headlessArgs(render) {
  return ['-unattended', render ? '-RenderOffScreen' : '-nullrhi', '-nosplash', '-nop4', '-nopause', '-stdout', '-FullStdOutLogOutput'];
}

async function test() {
  const render = flag('--render');
  const prefix = argv[1];
  if (!prefix) bad('usage: ue.js test <prefix> [--render], e.g. RogueRigs.Dig');
  const t0 = Date.now();
  const r = await run(EDITOR_CMD, [UPROJECT, `-ExecCmds=Automation RunTests ${prefix};Quit`, ...headlessArgs(render), '-log'], { timeout: TIMEOUT || 900 });
  // the engine log is the reference (build-toolchain); stdout carries the same lines when the log file is not from this run
  let lines = r.lines;
  try { if (fs.statSync(GAME_LOG).mtimeMs >= t0) lines = fs.readFileSync(GAME_LOG, 'utf8').split(/\r?\n/); } catch { /* stdout only */ }
  const done = new Map();
  for (const l of lines) {
    const m = l.match(/Test Completed\. Result=\{(\w+)\} Name=\{([^}]*)\} Path=\{([^}]*)\}/);
    if (m) done.set(m[3], { ok: m[1] === 'Success', name: m[2] });
  }
  const failed = [...done.entries()].filter(([, v]) => !v.ok);
  console.log(`tests ${prefix}: ${done.size - failed.length} passed, ${failed.length} failed (${secs(t0)})`);
  if (!done.size) {
    console.log(r.timedOut ? 'no test completed: timeout' : 'no test completed: unknown prefix, or the editor did not start (see Saved/Logs/ue-last.log)');
    for (const l of unique(lines.filter((x) => /Error:|Fatal|No automation tests matched/i.test(x))).slice(0, 10)) console.log(l.replace(/^\[[^\]]*\]\[\s*\d+\]/, '').trim());
    return 1;
  }
  const errorLines = lines.filter((l) => /LogAutomationController: Error:/.test(l) && !/Test Completed/.test(l)).map((l) => l.replace(/^.*LogAutomationController: Error:\s*/, '').trim());
  for (const [p, v] of failed) {
    console.log(`FAIL ${p}`);
    // the controller prints the errors of a test right before its "Test Completed" line, each one naming the test path or name
    for (const e of unique(errorLines.filter((x) => x.includes(p) || x.includes(v.name))).slice(0, 8)) console.log(`  ${e}`);
  }
  if (failed.length && !errorLines.some((x) => failed.some(([p, v]) => x.includes(p) || x.includes(v.name)))) {
    for (const e of unique(errorLines).slice(0, 20)) console.log(`  ${e}`);
  }
  return failed.length || r.timedOut ? 1 : 0;
}

async function py() {
  const render = flag('--render');
  const script = argv[1];
  if (!script || !fs.existsSync(script)) bad(`usage: ue.js py <script.py> [--render] (no file ${script || ''})`);
  const t0 = Date.now();
  const r = await run(EDITOR_CMD, [UPROJECT, `-ExecutePythonScript=${path.resolve(script)}`, ...headlessArgs(render)], { timeout: TIMEOUT || 600 });
  const out = r.lines.filter((l) => /LogPython:/.test(l)).map((l) => l.replace(/^.*LogPython:\s?/, ''));
  // the engine's own start-up lines (about 25 per run) and deprecation notices say nothing about the script
  const NOISE = /^(Python enabled via|Using Python \d|registering <class|Display: (No pip-enabled|Running start-up script))|DeprecationWarning:/;
  for (let i = out.length - 1; i >= 0; i--) if (NOISE.test(out[i])) out.splice(i, 1);
  for (const l of out.slice(0, 300)) console.log(l);
  if (out.length > 300) console.log(`... ${out.length - 300} more lines in ${path.relative(REPO, LAST_LOG)}`);
  const failed = r.code !== 0 || out.some((l) => /^Error: |Traceback \(most recent call last\)/.test(l));
  console.log(`py ${failed ? 'FAILED' : 'OK'} (exit ${r.code}${r.timedOut ? ', timeout' : ''}, ${secs(t0)})`);
  return failed ? 1 : 0;
}

// The sheet replaces the setup_*.py and import_*_icon.py scripts written again for each weapon.
async function assets() {
  const sheet = argv[1];
  if (!sheet || !fs.existsSync(sheet)) bad(`usage: ue.js assets <sheet.json> (no file ${sheet || ''})`);
  try { JSON.parse(fs.readFileSync(sheet, 'utf8').replace(/^\uFEFF/, '')); } catch (e) { bad(`${sheet}: ${e.message}`); }
  process.env.RR_ASSETS = path.resolve(sheet);
  argv[1] = path.join(__dirname, 'assets.py');
  return py();
}

async function editor() {
  const kill = flag('--kill');
  const action = argv[1];
  const pids = editorPids();
  if (action === 'status') {
    console.log(pids.length ? `editor: running (pid ${pids.join(', ')}), mcp: ${(await mcpReady()) ? 'ready' : 'not answering'}` : 'editor: closed');
    return 0;
  }
  if (action === 'open') {
    const t0 = Date.now();
    if (pids.length && (await mcpReady())) { console.log(`editor: already open (pid ${pids.join(', ')}), mcp ready`); return 0; }
    if (!pids.length) spawn(EDITOR, [UPROJECT], { detached: true, stdio: 'ignore', cwd: REPO }).unref();
    const limit = (TIMEOUT || 300) * 1000;
    while (Date.now() - t0 < limit) {
      await sleep(3000);
      if (await mcpReady()) { console.log(`editor: open, mcp ready (${secs(t0)})`); return 0; }
      if (Date.now() - t0 > 20000 && !editorPids().length) { console.log('editor: the process ended before the MCP server answered (crash or build needed: see Saved/Logs/RogueRigs.log)'); return 1; }
    }
    console.log(`editor: running but the MCP server does not answer after ${secs(t0)} (${MCP_URL})`);
    return 1;
  }
  if (action === 'close') {
    if (!pids.length) { console.log('editor: already closed'); return 0; }
    const t0 = Date.now();
    spawnSync('powershell.exe', ['-NoProfile', '-Command', 'Get-Process UnrealEditor -ErrorAction SilentlyContinue | ForEach-Object { $_.CloseMainWindow() | Out-Null }']);
    const limit = (TIMEOUT || 90) * 1000;
    while (Date.now() - t0 < limit) {
      await sleep(2000);
      if (!editorPids().length) { console.log(`editor: closed (${secs(t0)})`); return 0; }
    }
    if (kill) {
      spawnSync('taskkill', ['/IM', 'UnrealEditor.exe', '/F']);
      await sleep(2000);
      console.log(editorPids().length ? 'editor: still running after taskkill' : 'editor: killed (unsaved changes are lost)');
      return editorPids().length ? 1 : 0;
    }
    console.log(`editor: still running after ${secs(t0)}: a save prompt is probably open (answer Save), or pass --kill to drop unsaved changes`);
    return 1;
  }
  bad('usage: ue.js editor status | open | close [--kill]');
}

(async () => {
  const modes = { build, test, py, assets, editor };
  const mode = modes[argv[0]];
  if (!mode) bad('usage: ue.js build [--force] | test <prefix> [--render] | py <script.py> [--render] | assets <sheet.json> | editor status|open|close [--kill]  (options: --timeout <s>, --raw)');
  process.exit(await mode());
})().catch((e) => { console.error(`ue: ${e.stack || e.message}`); process.exit(1); });
