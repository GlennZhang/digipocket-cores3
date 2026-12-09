#!/usr/bin/env python3
"""Convert dtector_v2 GameMaker sprites to a 1bpp C header for the CoreS3
D-Power (EU) port. Same pipeline as port_d3_assets.py, own table.

Roster: 7 partners x 5 poses (16x16), 22 evolution forms (24x24),
46 enemies (16/24px), boss second-phase evo animations, Calumon/Imp/
Makura event casts, shopkeepers, the card set (battle/evo/boost/shop),
6 maps + covers, and the battle/event UI (attack tiers, hit, msgs).

Usage: python3 tools/port_dpower_assets.py [--source /path/to/dtector_v2]
"""
import argparse, json, re, sys
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_SOURCE = Path('local/dtector_v2/sprites')

PARTNERS = ['guil', 'rena', 'terrier', 'lop', 'imp', 'cyberdra', 'vee']
POSES = ['', '_step', '_defeat', '_happy', '_attack']
# evo1 (5), evo2 (6), evo3 (7), evo4 (3); slot per char_stats, -- = no form
EVOS = [
    'spr_growl', 'spr_kyubi', 'spr_gargo', 'spr_turei', 'spr_exvee',
    'spr_wargrowl', 'spr_tao', 'spr_rapid', 'spr_antyla', 'spr_cyberdra_u', 'spr_paildra',
    'spr_galant', 'spr_sakuya', 'spr_megagargo', 'spr_cherubi', 'spr_belze', 'spr_justi', 'spr_imperialdra',
    'spr_galant_cm', 'spr_belze_bm', 'spr_imperialdra_fm',
    # boss second-phase animations (enemy 32->33, 36->37, 40->41, 42->43, 44->45)
    'spr_lopmon_evo', 'spr_makuramon_evo', 'spr_impmon_evo', 'spr_cyberdramon_evo', 'spr_mephistomon_evo',
]
ENEMIES = [
    'spr_goburimon', 'spr_harpymon', 'spr_soulmon', 'spr_allomon', 'spr_mothmon',
    'spr_sepikmon', 'spr_yaksamon', 'spr_lynxmon', 'spr_dokugumon', 'spr_apemon',
    'spr_rockmon', 'spr_darklizamon', 'spr_devimon', 'spr_mecanorimon', 'spr_evilmon',
    'spr_devidramon', 'spr_musyamon', 'spr_blossomon', 'spr_vademon', 'spr_garbagemon',
    'spr_sogungekomon', 'spr_knightmon', 'spr_metalmamemon', 'spr_extyranomon',
    'spr_sandiramon', 'spr_sinduramon', 'spr_pajiramon', 'spr_vajramon', 'spr_kumbhiramon',
    'spr_indaramon', 'spr_megadramon', 'spr_orochimon', 'spr_lopmon', 'spr_antylamon',
    'spr_mihiramon', 'spr_vikaralamon', 'spr_makuramon', 'spr_makuramon_u', 'spr_majiramon',
    'spr_caturamon', 'spr_impmon', 'spr_belzemon', 'spr_cyberdramon', 'spr_cyberdramon_u',
    'spr_mephistomon', 'spr_gulfmon',
]
EVENT_CAST = [
    'spr_kalu', 'spr_kalu_happy', 'spr_kalu_step',       # Calumon rescue
    'spr_imp', 'spr_imp_happy', 'spr_imp_step',          # Imp thief
    'spr_makura', 'spr_makura_happy', 'spr_makura_step', # Makuramon thief
    'spr_steal',                                          # thief carrying Calumon
    'spr_gigimon', 'spr_pokomon', 'spr_gummymon',        # shopkeepers by map
]
CARDS = [
    'spr_card', 'spr_card_battle', 'spr_card_evo_back', 'spr_card_boost',
    'spr_card_menu', 'spr_card_noone', 'spr_card_sel', 'spr_battle_card',
    'spr_delete_card', 'spr_evo_card', 'spr_card_shop',
    'spr_shop', 'spr_buy', 'spr_select_buy', 'spr_thanks',
]
UI = [
    'spr_start', 'spr_start_pop', 'spr_main_menu', 'spr_menu_stats',
    'spr_menu_stats_sel', 'spr_menu_sel', 'spr_show_stats',
    'spr_numbers', 'spr_numbers_white',
    'spr_maps', 'spr_map_cover', 'spr_map_change',
    'spr_event', 'spr_alert', 'spr_push', 'spr_question', 'spr_happy', 'spr_defeat',
    'spr_ready_set_go', 'spr_hit', 'spr_battle_msg', 'spr_attack_run',
    'spr_battle_menu', 'spr_evo_filter', 'spr_card_sel', 'spr_card_boost',
    'spr_evo_animation', 'spr_blackscreen',
    'spr_target', 'spr_point1', 'spr_point2', 'spr_game_over',   # whack-a-mole
    'spr_game_ready',                                            # obj_game's own sprite (240f lead-in)
    'spr_sel',                                                   # obj_show_sel_char border
] + [f'spr_attack_{i}' for i in range(1, 11)]                    # projectile tiers


def load_yy(path: Path) -> dict:
    text = path.read_text(encoding='utf-8')
    return json.loads(re.sub(r',(\s*[}\]])', r'\1', text))


def sprite_frames(folder: Path) -> tuple[int, int, list[bytes]]:
    yy = load_yy(folder / f'{folder.name}.yy')
    w, h = int(yy['width']), int(yy['height'])
    frames = []
    for f in yy.get('frames', []):
        nested = f.get('id')
        frames.append(str(nested['name']) if isinstance(nested, dict) else str(f['name']))
    if not frames:
        raise SystemExit(f'{folder.name}: no frames in yy')
    rows = []
    for guid in frames:
        im = Image.open(folder / f'{guid}.png').convert('RGBA')
        if im.size != (w, h):
            im = im.resize((w, h))
        stride = (w + 7) // 8
        buf = bytearray(stride * h)
        px = im.load()
        for y in range(h):
            for x in range(w):
                r, g, b, a = px[x, y]
                if a >= 128 and (r * 299 + g * 587 + b * 114) // 1000 < 160:
                    buf[y * stride + x // 8] |= 0x80 >> (x % 8)
        rows.append(bytes(buf))
    return w, h, rows


def ident(name: str) -> str:
    return 'dp_' + re.sub(r'[^A-Za-z0-9]', '_', name).lower()


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument('--source', type=Path, default=DEFAULT_SOURCE)
    ap.add_argument('--out', type=Path, default=ROOT / 'firmware/include/dp_sprites.h')
    args = ap.parse_args()

    names = list(UI) + list(CARDS) + list(EVENT_CAST)
    for p in PARTNERS:
        for pose in POSES:
            names.append(f'spr_{p}{pose}')
    names += EVOS + ENEMIES
    seen, ordered = set(), []
    for n in names:
        if n not in seen:
            seen.add(n)
            ordered.append(n)

    missing = [n for n in ordered if not (args.source / n).is_dir()]
    if missing:
        print('MISSING SPRITES:', ', '.join(missing))
        sys.exit(1)

    out: list[str] = []
    total_bytes = 0
    out.append('// AUTO-GENERATED by tools/port_dpower_assets.py — do not edit by hand.')
    out.append('// Source: dtector_v2 GameMaker sprites, 1bpp (dark pixel = on), MSB-first rows.')
    out.append('#pragma once')
    out.append('#include <pgmspace.h>')
    out.append('struct DPSprite{const char*name;uint8_t w,h,frames;const uint8_t*bits;};')
    entries = []
    for name in ordered:
        w, h, frames = sprite_frames(args.source / name)
        var = ident(name)
        out.append(f'const uint8_t {var}_bits[] PROGMEM = {{')
        out.append(','.join(','.join(f'0x{b:02X}' for b in fr) for fr in frames) + '};')
        out.append(f'const DPSprite {var} = {{"{name}",{w},{h},{len(frames)},{var}_bits}};')
        entries.append(var)
        total_bytes += sum(len(fr) for fr in frames)
    out.append(f'const DPSprite* const dpSpriteTable[] PROGMEM ={{{",".join("&" + e for e in entries)}}};')
    out.append(f'const int DP_SPRITE_COUNT={len(entries)};')
    out.append('inline const DPSprite* dpFind(const char*name){for(int i=0;i<DP_SPRITE_COUNT;i++){const DPSprite*s=dpSpriteTable[i];if(!strcmp(s->name,name))return s;}return nullptr;}')
    args.out.write_text('\n'.join(out) + '\n', encoding='utf-8')
    print(f'OK {len(entries)} sprites, {total_bytes} bytes 1bpp -> {args.out}')


if __name__ == '__main__':
    main()
