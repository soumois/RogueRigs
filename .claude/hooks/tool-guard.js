#!/usr/bin/env node
// Rogue Rigs - PreToolUse guard (owner 2026-11-15): refuses the raw command lines and throwaway scripts the crew tools
// replace, and answers with the tool to use, so an agent corrects itself in one turn. Documentation alone did not work:
// mcp-client.js existed from 2026-11-13 and later executor runs still rewrote a JSON-RPC client in a scratchpad.
// Wired in .claude/settings.json on Bash, PowerShell and Write; applies to the main session and to every sub-agent.
//
// Input: the hook JSON on stdin ({ tool_name, tool_input }). Exit 0 = let the call through; exit 2 = refused, and the
// text on stderr is what the agent reads. Any error in this script lets the call through (it must never block work).
// Escape hatch: a command holding the word `rr-raw` (a comment is enough: `# rr-raw: ue.js fails on ...`) is never
// refused; use it only when the crew tool itself fails, and say why.
// Test: node .claude/hooks/tool-guard.js --self-test

const UE = 'node Tools/unreal/ue.js';
const MCP = 'node Tools/unreal/mcp-client.js';
const RAW = ' If that tool itself fails, rerun your command with a comment holding `rr-raw` and the reason.';

// Each rule: test(command) -> true when the raw form is being RUN (not merely quoted in a grep or a commit message).
const SHELL_RULES = [
  { name: 'build',
    test: (c) => /Build\.bat\b[^|;&]*\bRogueRigsEditor\b/i.test(c),
    say: `Use \`${UE} build\` instead of the raw Build.bat line: same build, short answer (error lines only), no quoting.` },
  { name: 'tests',
    test: (c) => /UnrealEditor(-Cmd)?(\.exe)?\b[\s\S]*Automation\s+RunTests/i.test(c),
    say: `Use \`${UE} test <prefix>\` (add --render for Niagara checks) instead of the raw UnrealEditor-Cmd test line: it prints the passed and failed counts and the error lines of each failed test.` },
  { name: 'python',
    test: (c) => /UnrealEditor(-Cmd)?(\.exe)?\b[\s\S]*-ExecutePythonScript=/i.test(c),
    say: `Use \`${UE} py <script.py>\` instead of the raw -ExecutePythonScript line: it prints only the LogPython lines.` },
  { name: 'editor-open',
    test: (c) => /Start-Process[^|;]*UnrealEditor\.exe/i.test(c) && !/-game\b/i.test(c),
    say: `Use \`${UE} editor open\` instead of Start-Process: it launches the editor and returns when the MCP server answers.` },
  { name: 'editor-close',
    test: (c) => /CloseMainWindow|Stop-Process[^|;]*UnrealEditor|taskkill[^|;&]*UnrealEditor/i.test(c),
    say: `Use \`${UE} editor close\` (and \`${UE} editor status\`) instead of closing the process by hand; a blocked close reports the save prompt.` },
  { name: 'mcp-wait',
    test: (c) => /(until|while|for)\b[\s\S]*(curl|Invoke-WebRequest|iwr)[\s\S]*:8000\/mcp/i.test(c),
    say: `Use \`${UE} editor open\` (or \`editor status\`) instead of a polling loop on the MCP port: it waits for the server itself.` },
  { name: 'mcp-scratch',
    test: (c) => /\bnode\b[^|;&]*(scratchpad|Saved[\\/]Scratch)[^|;&]*[\\/](mcp|rpc|lib)\.js\b/i.test(c) || /\bnode\s+(\.[\\/])?(mcp|rpc)\.js\b/i.test(c),
    say: `Use \`${MCP}\` (call | batch <calls.json> | describe <toolset> [filter] | toolsets | tree | brushes), or require it in your script, instead of a JSON-RPC client of your own.` },
];

function check(input) {
  const tool = input.tool_name;
  const ti = input.tool_input || {};
  if (tool === 'Bash' || tool === 'PowerShell') {
    const c = String(ti.command || '');
    if (/\brr-raw\b/.test(c)) return null;
    for (const r of SHELL_RULES) if (r.test(c)) return `${r.say}${RAW}`;
    return null;
  }
  if (tool === 'Write') {
    const file = String(ti.file_path || '').replace(/\\/g, '/');
    const text = String(ti.content || '');
    // a new JSON-RPC client of the editor MCP server, anywhere but the shared one
    if (/:8000\/mcp/.test(text) && /jsonrpc|tools\/call/.test(text) && /\.(js|mjs|cjs|py|ps1)$/i.test(file) && !/Tools\/unreal\//.test(file) && !/\.claude\/hooks\//.test(file) && !/\brr-raw\b/.test(text)) {
      return `Do not write a JSON-RPC client of the Unreal MCP server: \`const mcp = require('<repo>/Tools/unreal/mcp-client.js')\` gives call, json, getProps, setProps and the UMG helpers, and \`${MCP} batch <calls.json>\` runs a list of calls. If mcp-client.js itself fails, put a comment holding \`rr-raw\` and the reason in the file.`;
    }
  }
  return null;
}

function selfTest() {
  const sh = (command, tool = 'Bash') => check({ tool_name: tool, tool_input: { command } });
  const cases = [
    [true, sh(`& 'C:/Program Files/Epic Games/UE_5.8/Engine/Build/BatchFiles/Build.bat' RogueRigsEditor Win64 Development '-Project=C:/Workspace/RogueRigs/RogueRigs.uproject' -WaitMutex`, 'PowerShell')],
    [true, sh(`timeout 900 powershell.exe -NoProfile -Command "& 'C:/x/UnrealEditor-Cmd.exe' 'C:/Workspace/RogueRigs/RogueRigs.uproject' '-ExecCmds=Automation RunTests RogueRigs.Dig;Quit' -unattended -nullrhi"`)],
    [true, sh(`& "C:/x/UnrealEditor-Cmd.exe" "C:/Workspace/RogueRigs/RogueRigs.uproject" -ExecutePythonScript="C:/tmp/probe.py" -unattended`, 'PowerShell')],
    [true, sh(`Start-Process "C:/x/UnrealEditor.exe" -ArgumentList '"C:/Workspace/RogueRigs/RogueRigs.uproject"'`, 'PowerShell')],
    [true, sh(`Get-Process UnrealEditor -ErrorAction SilentlyContinue | ForEach-Object { $_.CloseMainWindow() | Out-Null }`, 'PowerShell')],
    [true, sh(`until curl -s -o /dev/null http://127.0.0.1:8000/mcp; do sleep 3; done`)],
    [true, sh(`node C:/Users/x/AppData/Local/Temp/claude/abc/def/scratchpad/mcp.js c1.json`)],
    [true, sh(`cd /c/tmp/scratchpad && node mcp.js call x`)],
    [true, check({ tool_name: 'Write', tool_input: { file_path: 'C:/tmp/scratchpad/mcp.js', content: `fetch('http://127.0.0.1:8000/mcp', { body: JSON.stringify({ jsonrpc: '2.0', method: 'tools/call' }) })` } })],
    [false, sh(`node Tools/unreal/ue.js build`)],
    [false, sh(`node Tools/unreal/ue.js test RogueRigs.Dig`)],
    [false, sh(`node Tools/unreal/mcp-client.js call asset save_assets '{"asset_paths":[]}'`)],
    [false, sh(`grep -n "Build.bat" vault/reference/tech/pipelines/build-toolchain.md`)],
    [false, sh(`git commit -m "doc: the Build.bat line moved" -- a.md`)],
    [false, sh(`node Tools/capture/capture.js --name t1 --map /Game/RogueRigs/Maps/L_MainMenu`)],
    [false, sh(`MSYS_NO_PATHCONV=1 "C:/x/UnrealEditor.exe" "C:/Workspace/RogueRigs/RogueRigs.uproject" /Game/Maps/L_ArenaM1 -game -windowed -ExecCmds="rr.Debug.SpawnNear"`)],
    [false, sh(`& 'C:/x/Build.bat' RogueRigsEditor Win64 Development # rr-raw: ue.js build crashes on spawn`, 'PowerShell')],
    [false, sh(`Get-Process UnrealEditor* -ErrorAction SilentlyContinue | Select-Object Name,Id`, 'PowerShell')],
    [false, check({ tool_name: 'Write', tool_input: { file_path: 'C:/tmp/scratchpad/bp_crate.js', content: `const c = require('C:/Workspace/RogueRigs/Tools/unreal/mcp-client.js'); c.call('asset', 'save_assets', {})` } })],
    [false, check({ tool_name: 'Read', tool_input: { file_path: 'x' } })],
  ];
  let bad = 0;
  cases.forEach(([want, got], i) => { if (!!got !== want) { bad++; console.log(`case ${i + 1}: expected ${want ? 'refused' : 'allowed'}, got ${got ? 'refused' : 'allowed'}`); } });
  console.log(bad ? `${bad} of ${cases.length} cases FAILED` : `tool-guard: ${cases.length} cases OK`);
  process.exit(bad ? 1 : 0);
}

if (process.argv.includes('--self-test')) selfTest();
else {
  let data = '';
  process.stdin.setEncoding('utf8');
  process.stdin.on('data', (d) => { data += d; });
  process.stdin.on('end', () => {
    let msg = null;
    try { msg = check(JSON.parse(data)); } catch { /* unreadable input: never block */ }
    if (msg) { process.stderr.write(`tool-guard: ${msg}\n`); process.exit(2); }
    process.exit(0);
  });
}
