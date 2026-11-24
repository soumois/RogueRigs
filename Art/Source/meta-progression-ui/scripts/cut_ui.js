// Cuts the task-594-02 Kie.ai images (flat magenta background) into the UI textures of the meta-progression screens.
// Run from the repo root: node Art/Source/meta-progression-ui/scripts/cut_ui.js
// Sources: Art/Source/meta-progression-ui/<run>-1.png (run ids below, prompts in ../prompts/).
// Outputs: Art/UI/Meta/T_Meta_*.png (keyed, trimmed) through Tools/art/ui_icon_prepare.js; 2 x 2 icon sheets are split
// into quadrants first (Saved/Scratch/meta-ui-cut/, temporary).
const fs = require('fs');
const path = require('path');
const { execFileSync } = require('child_process');
const { decodePng, encodePng } = require('../../../../Tools/art/ui_icon_prepare');

const SRC = 'Art/Source/meta-progression-ui';
const OUT = 'Art/UI/Meta';
const TMP = 'Saved/Scratch/meta-ui-cut';
const RUNS = JSON.parse(fs.readFileSync(path.join(__dirname, 'runs.json'), 'utf8'));
fs.mkdirSync(OUT, { recursive: true });
fs.mkdirSync(TMP, { recursive: true });

function prep(input, name, extra) {
  const out = path.join(OUT, `T_Meta_${name}.png`);
  const line = execFileSync('node', ['Tools/art/ui_icon_prepare.js', '--in', input, '--name', name.toLowerCase(), '--out', out, ...extra]).toString().trim();
  console.log(line);
}

function quadrants(file) {
  const img = decodePng(file);
  const W = img.width, H = img.height, hw = W >> 1, hh = H >> 1;
  return [[0, 0], [hw, 0], [0, hh], [hw, hh]].map(([x0, y0], k) => {
    const data = new Uint8Array(hw * hh * 4);
    for (let y = 0; y < hh; y++) data.set(img.data.subarray(((y0 + y) * W + x0) * 4, ((y0 + y) * W + x0 + hw) * 4), y * hw * 4);
    const out = path.join(TMP, `${path.basename(file, '.png')}-q${k}.png`);
    encodePng(out, { width: hw, height: hh, data });
    return out;
  });
}

const src = (run) => path.join(SRC, `${run}-1.png`);
// Logo and plates keep their aspect; --naive on the logo keeps its violet crystal opaque (the difference key eats violet).
prep(src(RUNS.logo), 'Logo', ['--keep-aspect', '--size', '1024', '--margin', '0.01', ...(RUNS.logoNaive ? ['--naive'] : [])]);
prep(src(RUNS.panelFrame), 'PanelFrame', ['--keep-aspect', '--size', '1024', '--margin', '0']);
prep(src(RUNS.tileFrame), 'TileFrame', ['--keep-aspect', '--size', '384', '--margin', '0']);
prep(src(RUNS.headerPlate), 'HeaderPlate', ['--keep-aspect', '--size', '640', '--margin', '0']);
prep(src(RUNS.deletePlate), 'ButtonDelete', ['--keep-aspect', '--size', '640', '--margin', '0']);
for (const [run, names] of RUNS.iconSheets) {
  quadrants(src(run)).forEach((q, k) => names[k] && prep(q, `Icon_${names[k]}`, ['--size', '256', '--margin', '0.06']));
}
prep(src(RUNS.riftstoneIcon), 'Icon_Riftstone', ['--size', '256', '--margin', '0.06']);
