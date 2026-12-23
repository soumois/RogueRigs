// Project part of task-brief.js, which is shared by the crew kit: roles and tools of this project.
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
  \`node Tools/unreal/ue.js build\` | \`test <prefix> [--render]\` | \`py <script.py>\` | \`assets <sheet.json>\` | \`editor status|open|close\`
  (\`editor open\` returns when the MCP server answers: no sleep or polling loop; \`build\` refuses while the editor runs).
- Icon import, material instance, Blueprint with its components and defaults, weapon catalogue entry: write a JSON sheet and run
  \`node Tools/unreal/ue.js assets <sheet.json>\` (format: head of Tools/unreal/assets.py), never a new setup_*.py or import_*_icon.py.
- Unreal MCP when the mcp__unreal tools are not loaded (usual: the editor was closed when you started):
  \`node Tools/unreal/mcp-client.js call <toolset> <tool> '<json>'\` | \`batch <calls.json>\` | \`describe <toolset> [filter] [--schema]\`
  | \`toolsets\` | \`tree <WBP>\` | \`brushes\`, or \`require\` it in a Node script. Never write your own JSON-RPC client.
- Captures: \`node Tools/capture/capture.js\` (game frames), \`node Tools/capture/sheet.js --out <png> [--crop x,y,w,h] [--zoom Z] <label>=<image> ...\`
  (comparison sheets, crops and zooms: no ffmpeg or Python image script by hand).
- Close a subtask: \`node vault/scripts/task-next.js <global> <subtask> <runs> "<result>"\`; the next open subtask is started
  by itself, its path is on the last line \`next: <path>\` (its node is already below).
- A vault node by id: \`node vault/scripts/path-of.js <id> [<id>...]\`.`;

module.exports = { ROLE_EXTRAS, TOOLS };
