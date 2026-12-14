// Globally disables only weapon camera motions used by reload HUD animations.
//
// IX-Ray automatically looks for camera_effects/weapon/<hud motion>.anm.  Empty
// removal is not reliable because a lower-priority packed copy can become
// visible again.  Instead this tool writes valid identity motions into the
// highest-priority mechanics addon.  Original STCoP assets are never changed.
//
// Usage:
//   node disable_reload_camera_effects.js disable
//   node disable_reload_camera_effects.js restore
const fs = require('fs');
const path = require('path');
const crypto = require('crypto');

const mode = String(process.argv[2] || 'disable').toLowerCase();
if (!['disable', 'restore'].includes(mode))
  throw new Error('Mode must be "disable" or "restore".');

const root = path.resolve(__dirname, '..', '..', '..');
const addonRoot = path.resolve(__dirname, '..');
const outputDir = path.join(addonRoot, 'anims', 'camera_effects', 'weapon');
const manifestFile = path.join(__dirname, 'reload_camera_effects_disabled_manifest.json');

function filesUnder(dir) {
  if (!fs.existsSync(dir)) return [];
  return fs.readdirSync(dir, { withFileTypes: true }).flatMap(entry =>
    entry.isDirectory() ? filesUnder(path.join(dir, entry.name)) : [path.join(dir, entry.name)]);
}

function makeIdentityMotion() {
  const parts = [];
  const stringZ = value => parts.push(Buffer.from(`${value}\0`, 'ascii'));
  const u8 = value => {
    const out = Buffer.alloc(1);
    out.writeUInt8(value);
    parts.push(out);
  };
  const u16 = value => {
    const out = Buffer.alloc(2);
    out.writeUInt16LE(value);
    parts.push(out);
  };
  const u32 = value => {
    const out = Buffer.alloc(4);
    out.writeUInt32LE(value);
    parts.push(out);
  };
  const f32 = value => {
    const out = Buffer.alloc(4);
    out.writeFloatLE(value);
    parts.push(out);
  };

  stringZ('lz_nm_reload_camera_disabled');
  u32(0);       // first frame
  u32(1);       // last frame
  f32(30);      // FPS: identity effector lives for one frame
  u16(0x0005);  // EOBJ_OMOTION_VERSION

  // Position XYZ and rotation HPB. Two stepped zero keys make every transform
  // an identity matrix for the complete (one-frame) lifetime.
  for (let channel = 0; channel < 6; channel++) {
    u8(1); u8(1); u16(2); // constant pre/post behavior, two keys
    f32(0); f32(0); u8(4);
    f32(0); f32(1 / 30); u8(4);
  }

  const payload = Buffer.concat(parts);
  const chunk = Buffer.alloc(8);
  chunk.writeUInt32LE(0x1100, 0); // EOBJ_OMOTION
  chunk.writeUInt32LE(payload.length, 4);
  return Buffer.concat([chunk, payload]);
}

const identityMotion = makeIdentityMotion();
const identitySha256 = crypto.createHash('sha256').update(identityMotion).digest('hex');

if (mode === 'restore') {
  if (!fs.existsSync(manifestFile)) {
    console.log('Nothing to restore: manifest is absent.');
    process.exit(0);
  }
  const manifest = JSON.parse(fs.readFileSync(manifestFile, 'utf8'));
  let removed = 0;
  for (const name of manifest.overrides || []) {
    const file = path.join(outputDir, name);
    if (!fs.existsSync(file)) continue;
    const current = fs.readFileSync(file);
    const hash = crypto.createHash('sha256').update(current).digest('hex');
    if (hash !== manifest.identitySha256)
      throw new Error(`Refusing to remove modified file: ${file}`);
    fs.unlinkSync(file);
    removed++;
  }
  fs.unlinkSync(manifestFile);
  console.log(`Restored reload camera effects; removed ${removed} identity overrides.`);
  process.exit(0);
}

const activeRoots = [path.join(root, 'gamedata'), path.join(root, 'ixr_addons')];
const activeFiles = activeRoots.filter(fs.existsSync).flatMap(filesUnder);
const reloadMotions = new Set();
for (const file of activeFiles.filter(file => file.toLowerCase().endsWith('.ltx'))) {
  for (const sourceLine of fs.readFileSync(file, 'utf8').split(/\r?\n/)) {
    const line = sourceLine.replace(/;.*/, '').trim();
    // Match both the unsuffixed base motions (`anm_reload = ...`) and their
    // state variants (`anm_reload_empty`, `anm_reload_jammed`, etc.). The old
    // expression treated `$` as the end of the complete LTX line, so base
    // names followed by whitespace and `=` were accidentally skipped.
    const match = line.match(/^anm_(?:reload|open|close|add_cartridge)(?:_[^=\s]+)?\s*=\s*([^,\s]+)/);
    if (match) reloadMotions.add(match[1].toLowerCase());
  }
}

const outputPrefix = `${outputDir.toLowerCase()}${path.sep}`;
const activeCameraFiles = activeFiles.filter(file => {
  const lower = file.toLowerCase();
  return lower.endsWith('.anm') &&
    lower.includes(`${path.sep}anims${path.sep}camera_effects${path.sep}weapon${path.sep}`) &&
    !lower.startsWith(outputPrefix);
});
const matchingFiles = activeCameraFiles.filter(file => {
  const stem = path.basename(file, '.anm').toLowerCase();
  for (const motion of reloadMotions) {
    const suffix = stem.startsWith(motion) ? stem.slice(motion.length) : null;
    if (suffix === '' || suffix !== null && /^[1-8]$/.test(suffix)) return true;
  }
  return false;
});

const names = [...new Set(matchingFiles.map(file => path.basename(file)))].sort();
if (!names.length) throw new Error('No reload camera motions were found; refusing to write an empty override.');
fs.mkdirSync(outputDir, { recursive: true });

// An updated weapon pack may rename or remove motions. Clean only overrides
// recorded by the preceding run and only while their generated hash matches.
if (fs.existsSync(manifestFile)) {
  const previous = JSON.parse(fs.readFileSync(manifestFile, 'utf8'));
  const currentNames = new Set(names.map(name => name.toLowerCase()));
  for (const oldName of previous.overrides || []) {
    if (currentNames.has(oldName.toLowerCase())) continue;
    const oldFile = path.join(outputDir, oldName);
    if (!fs.existsSync(oldFile)) continue;
    const hash = crypto.createHash('sha256').update(fs.readFileSync(oldFile)).digest('hex');
    if (hash !== previous.identitySha256)
      throw new Error(`Refusing to remove modified stale file: ${oldFile}`);
    fs.unlinkSync(oldFile);
  }
}

for (const name of names) {
  const target = path.join(outputDir, name);
  if (fs.existsSync(target)) {
    const current = fs.readFileSync(target);
    if (!current.equals(identityMotion))
      throw new Error(`Refusing to overwrite existing non-generated file: ${target}`);
  }
  fs.writeFileSync(target, identityMotion);
}

const sourceByName = Object.fromEntries(names.map(name => [name, matchingFiles
  .filter(file => path.basename(file).toLowerCase() === name.toLowerCase())
  .map(file => path.relative(root, file).split(path.sep).join('/'))]));
fs.writeFileSync(manifestFile, `${JSON.stringify({
  purpose: 'Disable camera rocking only for weapon reload HUD animations.',
  identitySha256,
  configuredReloadMotions: reloadMotions.size,
  overrides: names,
  sources: sourceByName,
}, null, 2)}\n`);

console.log(`Disabled ${names.length} reload camera motions with identity overrides.`);
