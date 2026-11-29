// Generates weapon-specific upgrade data. IX-Ray applies most upgrade values
// as absolute deltas, so calculating them from every weapon's own base values
// is the only safe way to provide real percentages.
const fs = require('fs');
const path = require('path');

const root = path.resolve(__dirname, '..', '..', '..');
const inputs = [
  path.join(root, 'ixr_addons', 'ixray-stcop-wp-3.7-based-r1.0', 'configs', 'weapons'),
  path.join(root, 'ixr_addons', 'ixray-stcop-wp-3.7-cop-r1.0', 'configs', 'stcop_cop'),
];
const outFile = path.join(__dirname, '..', 'configs', 'mod_system_lz_field_upgrades_generated.ltx');
const reloadSoundManifestFile = path.join(__dirname, 'reload_sound_135_manifest.json');

function filesUnder(dir) {
  if (!fs.existsSync(dir)) return [];
  return fs.readdirSync(dir, { withFileTypes: true })
    .flatMap(e => e.isDirectory() ? filesUnder(path.join(dir, e.name)) : [path.join(dir, e.name)])
    .filter(f => f.toLowerCase().endsWith('.ltx')).sort();
}

const sections = new Map();
for (const file of inputs.flatMap(filesUnder)) {
  let current = null;
  for (const sourceLine of fs.readFileSync(file, 'utf8').split(/\r?\n/)) {
    const line = sourceLine.replace(/;.*/, '').trim();
    const header = line.match(/^\[([^\]]+)\](?::(.*))?$/);
    if (header) {
      const name = header[1].trim();
      current = sections.get(name) || { name, parents: [], own: {} };
      if (header[2]) current.parents = header[2].split(',').map(v => v.trim()).filter(Boolean);
      sections.set(name, current);
      continue;
    }
    if (!current) continue;
    const pair = line.match(/^([^=]+?)\s*=\s*(.*)$/);
    if (pair) current.own[pair[1].trim()] = pair[2].trim();
  }
}

const resolved = new Map();
function resolve(name, stack = new Set()) {
  if (resolved.has(name)) return resolved.get(name);
  if (stack.has(name)) return {};
  stack.add(name);
  const section = sections.get(name);
  const value = {};
  if (section) {
    for (const parent of section.parents) Object.assign(value, resolve(parent, stack));
    Object.assign(value, section.own);
  }
  stack.delete(name);
  resolved.set(name, value);
  return value;
}

const number = value => {
  const match = String(value ?? '').match(/[+-]?(?:\d+\.?\d*|\.\d+)/);
  return match ? Number(match[0]) : null;
};
const numbers = value => String(value ?? '').split(',').map(number).filter(v => v !== null);
const fmt = value => {
  const fixed = Number(value).toFixed(8).replace(/0+$/, '').replace(/\.$/, '');
  return fixed === '-0' ? '0' : fixed;
};
const keyOf = name => name.replace(/[^a-zA-Z0-9_]/g, '_').toLowerCase();
const ammoKey = value => String(value || '').split(',')
  .map(item => item.trim()).filter(Boolean).join(',');
const caliberAmmo = Object.freeze({
  c357: 'ammo_357',
  c338: 'ammo_338_lapua',
  c45: 'ammo_11.43x23_fmj, ammo_11.43x23_hydro',
  c545: 'ammo_5.45x39_fmj, ammo_5.45x39_ap',
  c556: 'ammo_5.56x45_ss190, ammo_5.56x45_ap',
  c76225: 'ammo_7.62x25_p, ammo_7.62x25_ps',
  c76239: 'ammo_7.62x39_fmj, ammo_7.62x39_ap',
  c76251: 'ammo_7.62x51_fmj, ammo_7.62x51_ap',
  c76254: 'ammo_7.62x54_7h1, ammo_7.62x54_7h14, ammo_7.62x54_ap',
  c918: 'ammo_9x18_fmj, ammo_9x18_pmm',
  c919: 'ammo_9x19_fmj, ammo_9x19_pbp',
  c939: 'ammo_9x39_pab9, ammo_9x39_sp5, ammo_9x39_ap',
});

// Every eligible weapon has one explicit destination caliber. Do not infer a
// conversion from its original ammo_class: two weapons using the same round
// may intentionally receive different conversion kits.
const weaponCaliberConversions = new Map([
  // 5.45x39 weapons.
  ['wpn_abakan', caliberAmmo.c556],
  ['wpn_aek971', caliberAmmo.c556],
  ['wpn_ak105', caliberAmmo.c556],
  ['wpn_ak12', caliberAmmo.c556],
  ['wpn_ak12_m1', caliberAmmo.c556],
  ['wpn_ak74', caliberAmmo.c556],
  ['wpn_ak74u', caliberAmmo.c556],
  ['wpn_ak74u_snag', caliberAmmo.c556],
  ['wpn_groza_nimble', caliberAmmo.c556],
  ['wpn_rpk74', caliberAmmo.c556],

  // 5.56x45 weapons.
  ['wpn_ak101', caliberAmmo.c545],
  ['wpn_aug_a3', caliberAmmo.c919],
  ['wpn_famas', caliberAmmo.c545],
  ['wpn_fn2000', caliberAmmo.c545],
  ['wpn_fnc', caliberAmmo.c545],
  ['wpn_g36', caliberAmmo.c545],
  ['wpn_g36c', caliberAmmo.c545],
  ['wpn_galil', caliberAmmo.c76251],
  ['wpn_hk416', caliberAmmo.c76251],
  ['wpn_l85', caliberAmmo.c545],
  ['wpn_lr300', caliberAmmo.c545],
  ['wpn_m16a2', caliberAmmo.c545],
  ['wpn_m249', caliberAmmo.c545],
  ['wpn_sig550', caliberAmmo.c545],
  ['wpn_sig550_luckygun', caliberAmmo.c545],
  ['wpn_sig552', caliberAmmo.c545],

  // 7.62x39 and 9x39 weapons.
  ['wpn_ak103', caliberAmmo.c556],
  ['wpn_ak104', caliberAmmo.c545],
  ['wpn_akm', caliberAmmo.c545],
  ['wpn_akms', caliberAmmo.c545],
  ['wpn_rpd', caliberAmmo.c545],
  ['wpn_rpk', caliberAmmo.c545],
  ['wpn_sks', caliberAmmo.c545],
  ['wpn_type63', caliberAmmo.c545],
  ['wpn_groza', caliberAmmo.c76239],
  ['wpn_val', caliberAmmo.c76239],
  ['wpn_vihr', caliberAmmo.c76239],
  ['wpn_vintorez', caliberAmmo.c76239],
  ['wpn_vintorez_nimble', caliberAmmo.c76239],
  ['wpn_vsk94', caliberAmmo.c76239],

  // Pistols and submachine guns.
  ['wpn_aps', caliberAmmo.c919],
  ['wpn_bizon', caliberAmmo.c919],
  ['wpn_fort', caliberAmmo.c919],
  ['wpn_fort_snag', caliberAmmo.c919],
  ['wpn_kiparis', caliberAmmo.c919],
  ['wpn_oc33', caliberAmmo.c919],
  ['wpn_pb', caliberAmmo.c919],
  ['wpn_pm', caliberAmmo.c919],
  ['wpn_pmm', caliberAmmo.c919],
  ['wpn_gsh18', caliberAmmo.c918],
  ['wpn_pp2000', caliberAmmo.c918],
  ['wpn_vityaz', caliberAmmo.c918],
  ['wpn_agram2000', caliberAmmo.c45],
  ['wpn_beretta', caliberAmmo.c45],
  ['wpn_cz75', caliberAmmo.c45],
  ['wpn_glock', caliberAmmo.c45],
  ['wpn_hpsa', caliberAmmo.c45],
  ['wpn_mac10', caliberAmmo.c45],
  ['wpn_mp5', caliberAmmo.c45],
  ['wpn_walther', caliberAmmo.c45],
  ['wpn_ppsh41', caliberAmmo.c919],
  ['wpn_tt33', caliberAmmo.c919],
  ['wpn_colt1911', caliberAmmo.c919],
  ['wpn_fnx45', caliberAmmo.c919],
  ['wpn_kriss_vector', caliberAmmo.c919],
  ['wpn_sig220', caliberAmmo.c919],
  ['wpn_sig220_nimble', caliberAmmo.c919],
  ['wpn_ump45', caliberAmmo.c919],
  ['wpn_usp', caliberAmmo.c919],
  ['wpn_desert_eagle', caliberAmmo.c357],
  ['wpn_desert_eagle_nimble', caliberAmmo.c357],

  // Battle rifles, sniper rifles and full-size machine guns.
  ['wpn_ace52', caliberAmmo.c76239],
  ['wpn_fal', caliberAmmo.c556],
  ['wpn_sa58', caliberAmmo.c556],
  ['wpn_scar', caliberAmmo.c556],
  ['wpn_mk14', caliberAmmo.c76254],
  ['wpn_dvl10', caliberAmmo.c338],
  ['wpn_l96', caliberAmmo.c338],
  ['wpn_m24', caliberAmmo.c338],
  ['wpn_remington700', caliberAmmo.c338],
  ['wpn_mosin', caliberAmmo.c76251],
  ['wpn_sv98', caliberAmmo.c76251],
  ['wpn_svd', caliberAmmo.c76251],
  ['wpn_svu', caliberAmmo.c76251],
  ['wpn_m98b', caliberAmmo.c76251],
  ['wpn_pkm', caliberAmmo.c76251],
  ['wpn_pkm_zulus', caliberAmmo.c76251],
]);

// STCoP implements attached sights as separate weapon sections with their own
// HUD. A late ![weapon] patch changes only the base weapon HUD, so these sight
// variants would keep a HUD without the per-animation reload sounds while the
// inherited state-driven sounds are muted below. Keep every Groza sight HUD and
// add the same reload bindings to it explicitly.
const reloadSoundHudVariants = new Map([
  ['wpn_groza', [
    'wpn_groza_wpn_addon_scope',
  ]],
  ['wpn_groza_nimble', [
    'wpn_groza_nimble_wpn_addon_scope',
    'wpn_groza_nimble_acog',
    'wpn_groza_nimble_ac10632',
    'wpn_groza_nimble_aimpoint',
    'wpn_groza_nimble_eot',
    'wpn_groza_nimble_pn23',
  ]],
]);
const isReloadAnimation = key => /^anm_(?:reload|open(?:_|$)|close(?:_|$)|add_cartridge(?:_|$))/.test(key);
const RELOAD_SPEED_FACTOR = 1.35;
const animationWithSpeed = (value, factor) => {
  const items = String(value).split(',').map(item => item.trim());
  if (items.length === 1) items.push(items[0]);
  if (items.length === 2) items.push('1');
  items[2] = fmt((number(items[2]) ?? 1) * factor);
  return items.join(', ');
};

// Reload sounds normally start from weapon state code and therefore keep their
// original duration when a HUD animation is accelerated. IX-Ray also supports
// a sound named after the selected HUD motion (snd_anm_reload, etc.). Move each
// reload sound to that per-motion channel, then the normal HUD can play the
// original file and the upgraded HUD can play a pre-generated x1.35 copy.
const reloadSoundFiles = new Map();
const soundVariants = (weaponValues, baseKey) => Object.entries(weaponValues)
  .filter(([name]) => name === baseKey || new RegExp(`^${baseKey}\\d+$`).test(name))
  .sort(([a], [b]) => {
    if (a === baseKey) return -1;
    if (b === baseKey) return 1;
    return Number(a.slice(baseKey.length)) - Number(b.slice(baseKey.length));
  });
const firstExistingSound = (weaponValues, candidates) =>
  candidates.find(name => soundVariants(weaponValues, name).length > 0) || null;
const soundForReloadAnimation = (animation, weaponValues) => {
  if (/^anm_open(?:_|$)/.test(animation))
    return firstExistingSound(weaponValues, animation.includes('_empty') ?
      ['snd_open_weapon_empty', 'snd_open_weapon'] : ['snd_open_weapon']);
  if (/^anm_add_cartridge(?:_|$)/.test(animation))
    return firstExistingSound(weaponValues, animation.includes('_empty') ?
      ['snd_add_cartridge_empty', 'snd_add_cartridge'] : ['snd_add_cartridge']);
  if (/^anm_close(?:_|$)/.test(animation))
    return firstExistingSound(weaponValues, ['snd_close_weapon']);
  // These are transition-system helpers, not motions started by reload state.
  if (/^anm_reloadend/.test(animation)) return null;
  // A suffix _w_gl means a rifle reload with a launcher attached. A terminal
  // _g is the launcher itself and uses the grenade reload sound.
  if (/(?:^|_)g$/.test(animation) && !/_w_gl(?:_|$)/.test(animation))
    return firstExistingSound(weaponValues, ['snd_reload_grenade']);
  if (/^anm_reload_1(?:_|$)/.test(animation))
    return firstExistingSound(weaponValues, ['snd_reload_1', 'snd_reload']);
  if (animation.includes('jammed') || animation.includes('misfire'))
    return firstExistingSound(weaponValues, animation.includes('empty') ?
      ['snd_reload_jammed_empty', 'snd_reload_jammed', 'snd_reload_empty', 'snd_reload'] :
      ['snd_reload_jammed', 'snd_reload']);
  if (animation.includes('empty'))
    return firstExistingSound(weaponValues, ['snd_reload_empty', 'snd_reload']);
  return firstExistingSound(weaponValues, ['snd_reload']);
};
const acceleratedSound = value => {
  const items = String(value).split(',').map(item => item.trim());
  const source = items[0];
  // STCoP uses this asset as an actual silent placeholder; resampling it adds
  // no value and would only create redundant files.
  if (/^(?:weapons[\\/])?draw_silent$/i.test(source)) return value;
  if (!/[\\/]/.test(source))
    throw new Error(`Reload sound is not a direct file path: ${value}`);
  const output = `lz_nm_reload_135\\${source.replace(/\//g, '\\')}`;
  const manifestKey = output.toLowerCase();
  const previous = reloadSoundFiles.get(manifestKey);
  if (previous && previous.source.toLowerCase() !== source.toLowerCase())
    throw new Error(`Conflicting reload sound paths: ${previous.source} / ${source}`);
  reloadSoundFiles.set(manifestKey, { source, output });
  items[0] = output;
  if (items.length >= 3 && number(items[2]) !== null)
    items[2] = fmt(number(items[2]) / RELOAD_SPEED_FACTOR);
  return items.join(', ');
};
const reloadSoundBindings = (reloadAnimations, weaponValues) => {
  const normal = [];
  const accelerated = [];
  const suppressed = new Set();
  for (const [animation] of reloadAnimations) {
    const baseSound = soundForReloadAnimation(animation, weaponValues);
    if (!baseSound) continue;
    const variants = soundVariants(weaponValues, baseSound);
    for (const [sourceKey, value] of variants) {
      const suffix = sourceKey.slice(baseSound.length);
      normal.push([`snd_${animation}${suffix}`, value]);
      accelerated.push([`snd_${animation}${suffix}`, acceleratedSound(value)]);
      suppressed.add(sourceKey);
    }
  }
  return { normal, accelerated, suppressed: [...suppressed].sort() };
};

const excludedClasses = new Set(['WP_KNIFE', 'WP_BINOC', 'WP_SCOPE', 'WP_SILEN', 'WP_GLAUN']);
const machineGunBases = new Set(['wpn_m249', 'wpn_pkm', 'wpn_rpd', 'wpn_rpk', 'wpn_rpk74']);
const inheritsFromAny = (name, ancestors, stack = new Set()) => {
  if (ancestors.has(name)) return true;
  if (stack.has(name)) return false;
  stack.add(name);
  const section = sections.get(name);
  const result = section ? section.parents.some(parent => inheritsFromAny(parent, ancestors, stack)) : false;
  stack.delete(name);
  return result;
};
const weapons = [...sections.values()].filter(section => {
  const v = resolve(section.name);
  const cls = v.class || '';
  if (!section.name.startsWith('wpn_') || !cls.startsWith('WP_') || excludedClasses.has(cls)) return false;
  if (!Object.hasOwn(section.own, '$spawn')) return false;
  // Attachment/HUD variants inherit a spawn line in this pack. Real inventory
  // weapon definitions also declare their own name or description.
  if (!Object.hasOwn(section.own, 'inv_name') && !Object.hasOwn(section.own, 'description')) return false;
  return number(v.hit_power) !== null && number(v.fire_dispersion_base) !== null;
}).sort((a, b) => a.name.localeCompare(b.name));

const weaponNames = new Set(weapons.map(weapon => weapon.name));
const unknownCaliberWeapons = [...weaponCaliberConversions.keys()]
  .filter(name => !weaponNames.has(name));
if (unknownCaliberWeapons.length)
  throw new Error(`Unknown weapon caliber mappings: ${unknownCaliberWeapons.join(', ')}`);

const commonUpgrade = (id, effect, property, next, slot, name, description) => `
[${id}]
scheme_index = ${slot - 1}, 0
known = 0
effects = ${next || ''}
section = ${effect}
property = ${property}
precondition_functor = inventory_upgrades.precondition_functor_a
precondition_parameter = true
effect_functor = inventory_upgrades.effect_functor_a
effect_parameter = something_here
prereq_functor = inventory_upgrades.prereq_functor_a
prereq_tooltip_functor = inventory_upgrades.prereq_tooltip_functor_a
prereq_params =
name = ${name}
description = ${description}
icon = ui_inGame2_upgrade_AKM_74_2_1
`;

let out = '; AUTO-GENERATED by tools/generate_field_upgrades.js. Do not edit by hand.\n';
for (const weapon of weapons) {
  const v = resolve(weapon.name);
  const key = keyOf(weapon.name);
  const hit = numbers(v.hit_power);
  const baseWeight = number(v.inv_weight);
  if (baseWeight === null || baseWeight <= 0)
    throw new Error(`Weapon has no positive inv_weight: ${weapon.name}`);
  const recoilKeys = ['cam_dispersion', 'cam_dispersion_inc', 'cam_step_angle_horz',
    'zoom_cam_dispersion', 'zoom_cam_dispersion_inc', 'zoom_cam_step_angle_horz'];

  // STCoP consistently uses config slot 1 for pistols and weapon_class=shotgun
  // for every shotgun, including magazine-fed models that share rifle engine
  // classes. The magazine file must not generate an installable node for either.
  const magazineCompatible = number(v.ammo_mag_size) !== null &&
    number(v.slot) !== 1 && String(v.weapon_class || '').trim().toLowerCase() !== 'shotgun';
  // Belt-fed and light machine guns already have purpose-built high-capacity
  // feeds. Keep their historical hidden node for old-save compatibility, but
  // mark the field magazine module as unavailable so Lua never installs it.
  const magazineInstallationAllowed = magazineCompatible &&
    !inheritsFromAny(weapon.name, machineGunBases);
  const hudName = String(v.hud || '').trim();
  const hud = resolve(hudName);
  const reloadAnimations = Object.entries(hud).filter(([name]) => isReloadAnimation(name));
  const reloadCompatible = hudName.length > 0 && sections.has(hudName) && reloadAnimations.length > 0;
  const reloadSounds = reloadCompatible ? reloadSoundBindings(reloadAnimations, v) : null;
  const reloadSoundBaseHud = reloadCompatible ? `lz_nm_hud_${key}_reload_sound_base` : null;
  const caliberAmmoClass = weaponCaliberConversions.get(weapon.name);
  const caliberCompatible = caliberAmmoClass !== undefined;
  if (caliberCompatible && ammoKey(caliberAmmoClass) === ammoKey(v.ammo_class))
    throw new Error(`Caliber conversion does not change ammo_class: ${weapon.name}`);
  const types = ['rough', 'fine', 'soft', 'calibration', 'weight',
    ...(magazineCompatible ? ['magazine'] : []),
    ...(reloadCompatible ? ['reload'] : []),
    ...(caliberCompatible ? ['caliber'] : [])];
  const stageCount = type => ['weight', 'magazine', 'reload', 'caliber'].includes(type) ? 1 : 3;
  // Stage one intentionally keeps the IDs used by the first addon revision,
  // so weapons already modified in a save remain valid.
  const ids = Object.fromEntries(types.map(type => [type, Array.from(
    { length: stageCount(type) }, (_, index) => index + 1).map(stage =>
    `lz_nm_up_${key}_${type}${stage === 1 ? '' : '_' + stage}`)]));
  const groups = Object.fromEntries(types.map(type => [type, Array.from(
    { length: stageCount(type) }, (_, index) => index + 1).map(stage =>
    `lz_nm_gr_${key}_${type}${stage === 1 ? '' : '_' + stage}`)]));
  const effects = Object.fromEntries(types.map(type => [type, Array.from(
    { length: stageCount(type) }, (_, index) => index + 1).map(stage =>
    `lz_nm_up_${key}_${type}${stage === 1 ? '' : '_' + stage}_sect`)]));

  // Replace the inherited STCoP scheme with our hidden roots. The engine needs
  // a root to validate scripted installs, but known=0 prevents technicians
  // from purchasing these nodes; field kits install them in loading mode.
  out += `\n![${weapon.name}]\nupgrades = ${types.map(type => groups[type][0]).join(', ')}\n` +
    `lz_nm_field_upgrade = true\n` +
    `lz_nm_magazine_upgrade_allowed = ${magazineInstallationAllowed}\n`;
  if (reloadCompatible && reloadSounds.normal.length) {
    out += `hud = ${reloadSoundBaseHud}\n`;
    for (const soundKey of reloadSounds.suppressed)
      out += `${soundKey} = weapons\\draw_silent, 0\n`;
    out += `\n[${reloadSoundBaseHud}]:${hudName}\n`;
    for (const [soundKey, value] of reloadSounds.normal)
      out += `${soundKey} = ${value}\n`;

    for (const variantName of reloadSoundHudVariants.get(weapon.name) || []) {
      const variant = sections.get(variantName);
      if (!variant) throw new Error(`Unknown reload-sound HUD variant: ${variantName}`);
      const variantValues = resolve(variantName);
      const variantHudName = String(variantValues.hud || '').trim();
      const variantHud = resolve(variantHudName);
      const variantReloadAnimations = Object.entries(variantHud).filter(([name]) => isReloadAnimation(name));
      if (!variantHudName || !sections.has(variantHudName) || !variantReloadAnimations.length)
        throw new Error(`Reload-sound HUD variant has no reload animations: ${variantName}`);
      const variantReloadSounds = reloadSoundBindings(variantReloadAnimations, variantValues);
      const variantSoundHud = `lz_nm_hud_${keyOf(variantName)}_reload_sound_base`;
      out += `\n![${variantName}]\nhud = ${variantSoundHud}\n`;
      for (const soundKey of variantReloadSounds.suppressed)
        out += `${soundKey} = weapons\\draw_silent, 0\n`;
      out += `\n[${variantSoundHud}]:${variantHudName}\n`;
      for (const [soundKey, value] of variantReloadSounds.normal)
        out += `${soundKey} = ${value}\n`;
    }
  }
  for (const type of types) for (let stage = 0; stage < stageCount(type); stage++)
    out += `\n[${groups[type][stage]}]\nelements = ${ids[type][stage]}\n`;

  // Additive upgrade fields use the same delta on every installation.
  for (const effect of effects.rough) out += `\n[${effect}]\ncost = 0\n` +
    (number(v.condition_shot_dec) !== null ? `condition_shot_dec = ${fmt(-number(v.condition_shot_dec) * .20)}\n` : '') +
    (number(v.condition_queue_shot_dec) !== null ? `condition_queue_shot_dec = ${fmt(-number(v.condition_queue_shot_dec) * .20)}\n` : '') +
    (number(v.fire_dispersion_condition_factor) !== null ? `fire_dispersion_condition_factor = ${fmt(-number(v.fire_dispersion_condition_factor) * .20)}\n` : '');
  // hit_power is a set-field in IX-Ray, therefore each stage stores the
  // cumulative real damage value: +10%, +20%, +30% from the weapon base.
  for (let stage = 1; stage <= 3; stage++)
    out += `\n[${effects.fine[stage - 1]}]\ncost = 0\nhit_power = ${hit.map(n => fmt(n * (1 + .10 * stage))).join(', ')}\n`;
  for (const effect of effects.soft) {
    out += `\n[${effect}]\ncost = 0\n`;
    for (const k of recoilKeys) if (number(v[k]) !== null) out += `${k} = ${fmt(-number(v[k]) * .20)}\n`;
  }
  for (const effect of effects.calibration)
    out += `\n[${effect}]\ncost = 0\nfire_dispersion_base = ${fmt(-number(v.fire_dispersion_base) * .15)}\n`;
  out += `\n[${effects.weight[0]}]\ncost = 0\ninv_weight = ${fmt(-baseWeight * .50)}\n`;
  if (magazineCompatible)
    // Some weapon subclasses can reject an upgrade section that contains only
    // their specialized magazine field. The neutral base-item field keeps the
    // section non-empty for every inventory weapon; adding zero cost has no
    // gameplay effect, while ammo_mag_size still grants the intended +10.
    out += `\n[${effects.magazine[0]}]\ncost = 0\nammo_mag_size = 10\n`;
  let reloadHudUpgrade = null;
  if (reloadCompatible) {
    reloadHudUpgrade = `lz_nm_hud_${key}_reload_1`;
    out += `\n[${effects.reload[0]}]\ncost = 0\nhud = ${reloadHudUpgrade}\n`;
    out += `\n[${reloadHudUpgrade}]:${reloadSoundBaseHud || hudName}\n`;
    for (const [name, value] of reloadAnimations)
      out += `${name} = ${animationWithSpeed(value, RELOAD_SPEED_FACTOR)}\n`;
    for (const [soundKey, value] of reloadSounds.accelerated)
      out += `${soundKey} = ${value}\n`;
  }
  if (caliberCompatible)
    out += `\n[${effects.caliber[0]}]\ncost = 0\nammo_class = ${caliberAmmoClass}\n`;

  // Engine upgrade properties generate the stock turquoise icon rows in the
  // inventory tooltip. Point our hidden nodes at a valid property whose source
  // field is absent from every effect section; the stock rows stay empty while
  // Lua prints the exact cumulative field modifications as readable text.
  const metadata = {
    rough: ['prop_weight', 'lz_nm_upgrade_rough_name', 'lz_nm_upgrade_rough_desc'],
    fine: ['prop_weight', 'lz_nm_upgrade_fine_name', 'lz_nm_upgrade_fine_desc'],
    soft: ['prop_weight', 'lz_nm_upgrade_soft_name', 'lz_nm_upgrade_soft_desc'],
    calibration: ['prop_weight', 'lz_nm_upgrade_calibration_name', 'lz_nm_upgrade_calibration_desc'],
    weight: ['prop_rpm', 'lz_nm_upgrade_weight_name', 'lz_nm_upgrade_weight_desc'],
    magazine: ['prop_weight', 'lz_nm_upgrade_magazine_name', 'lz_nm_upgrade_magazine_desc'],
    reload: ['prop_weight', 'lz_nm_upgrade_reload_name', 'lz_nm_upgrade_reload_desc'],
    caliber: ['prop_weight', 'lz_nm_upgrade_caliber_name', 'lz_nm_upgrade_caliber_desc'],
  };
  for (let t = 0; t < types.length; t++) {
    const type = types[t];
    for (let stage = 0; stage < stageCount(type); stage++)
      out += commonUpgrade(ids[type][stage], effects[type][stage], metadata[type][0],
        stage + 1 < stageCount(type) ? groups[type][stage + 1] : '', t + 1,
        metadata[type][1], metadata[type][2]);
  }

  // Compatibility for saves made while reload straps had three stages. The
  // old stage-two and stage-three IDs remain valid, but both now resolve to the
  // same single +35% HUD. They are deliberately absent from the active chain,
  // so a new weapon can install reload straps only once.
  if (reloadCompatible) {
    const reloadSlot = types.indexOf('reload') + 1;
    for (const legacyStage of [2, 3]) {
      const legacyId = `lz_nm_up_${key}_reload_${legacyStage}`;
      const legacyGroup = `lz_nm_gr_${key}_reload_${legacyStage}`;
      const legacyEffect = `${legacyId}_sect`;
      out += `\n[${legacyGroup}]\nelements = ${legacyId}\n`;
      out += `\n[${legacyEffect}]\ncost = 0\nhud = ${reloadHudUpgrade}\n`;
      out += commonUpgrade(legacyId, legacyEffect, metadata.reload[0], '', reloadSlot,
        metadata.reload[1], metadata.reload[2]);
    }
  }
}

// Fail generation instead of shipping a graph that can reach an absent or
// engine-empty effect section. cost=0 is a neutral CInventoryItem field and is
// deliberately required in addition to the real type-specific effect.
const validateGeneratedUpgradeGraph = text => {
  const generated = new Map();
  const patches = [];
  let current = null;
  for (const sourceLine of text.split(/\r?\n/)) {
    const line = sourceLine.replace(/;.*/, '').trim();
    const patch = line.match(/^!\[([^\]]+)\]$/);
    if (patch) {
      current = { name: patch[1], own: {} };
      patches.push(current);
      continue;
    }
    const header = line.match(/^\[([^\]]+)\](?::.*)?$/);
    if (header) {
      current = { name: header[1], own: {} };
      generated.set(current.name, current);
      continue;
    }
    if (!current) continue;
    const pair = line.match(/^([^=]+?)\s*=\s*(.*)$/);
    if (pair) current.own[pair[1].trim()] = pair[2].trim();
  }

  const effectKeys = {
    rough: ['condition_shot_dec', 'condition_queue_shot_dec', 'fire_dispersion_condition_factor'],
    fine: ['hit_power'],
    soft: ['cam_dispersion', 'cam_dispersion_inc', 'cam_step_angle_horz',
      'zoom_cam_dispersion', 'zoom_cam_dispersion_inc', 'zoom_cam_step_angle_horz'],
    calibration: ['fire_dispersion_base'],
    weight: ['inv_weight'],
    magazine: ['ammo_mag_size'],
    reload: ['hud'],
    caliber: ['ammo_class'],
  };

  for (const patch of patches) {
    for (const root of String(patch.own.upgrades || '').split(',').map(v => v.trim()).filter(Boolean))
      if (!generated.has(root)) throw new Error(`Missing root group ${root} from ![${patch.name}]`);
  }
  for (const section of generated.values()) {
    if (section.name.startsWith('lz_nm_gr_wpn_')) {
      for (const element of String(section.own.elements || '').split(',').map(v => v.trim()).filter(Boolean))
        if (!generated.has(element)) throw new Error(`Missing upgrade element ${element} from ${section.name}`);
    }
    if (!section.name.startsWith('lz_nm_up_wpn_') || section.name.endsWith('_sect')) continue;
    for (const next of String(section.own.effects || '').split(',').map(v => v.trim()).filter(Boolean))
      if (!generated.has(next)) throw new Error(`Missing next group ${next} from ${section.name}`);
    const effectName = section.own.section;
    const effect = generated.get(effectName);
    if (!effect) throw new Error(`Missing effect section ${effectName || '<empty>'} from ${section.name}`);
    if (effect.own.cost !== '0') throw new Error(`Effect ${effectName} has no neutral non-empty guard`);
    const typeMatch = section.name.match(/_(rough|fine|soft|calibration|weight|magazine|reload|caliber)(?:_[23])?$/);
    const type = typeMatch && typeMatch[1];
    if (!type || !effectKeys[type].some(key => Object.hasOwn(effect.own, key)))
      throw new Error(`Effect ${effectName} has no ${type || 'known'} gameplay field`);
  }
};

validateGeneratedUpgradeGraph(out);
fs.writeFileSync(outFile, out.replace(/\n/g, '\r\n'));
fs.writeFileSync(reloadSoundManifestFile, JSON.stringify({
  speed: RELOAD_SPEED_FACTOR,
  files: [...reloadSoundFiles.values()].sort((a, b) => a.output.localeCompare(b.output)),
}, null, 2) + '\n');
console.log(`Generated ${weapons.length} weapon definitions with ` +
  `${weaponCaliberConversions.size} caliber conversions and ` +
  `${reloadSoundFiles.size} accelerated reload sounds: ${outFile}`);
