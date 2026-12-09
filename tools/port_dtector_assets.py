#!/usr/bin/env python3
"""Convert dtector_v2 GameMaker sprites to a 1bpp C header for the CoreS3
D-Tector v2 (EU) port. Same pipeline as port_dpower_assets.py, own table.

Roster: every sprite referenced from objects/*_dtector (242 of 257 refs)
minus the cut connect-battle tree (menu_con/ok_con/menu_send*/con_accept),
the debug tools (screen/test_light) and the GML shell art (dtector body,
borders, buttons, backgrounds) which the firmware draws itself.

The LCD is 30x32 PORTRAIT (unlike the 32x16 landscape of dv1/d3/dpower);
most full-screen sprites are 30x32, chars/digimon 24x24 at (3,4).

Usage: python3 tools/port_dtector_assets.py [--source /path/to/dtector_v2]
"""
import argparse, json, re, sys
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_SOURCE = Path('local/dtector_v2/sprites')

CHARS = ['takuya', 'koji', 'jp', 'zoe', 'tommy', 'koichi']
CHAR_POSES = ['', '_step', '_defeat', '_happy', '_attack', '_spirit']
SHARED = ['spr_numbers', 'spr_numbers_white', 'spr_happy']
# UI / screens / minigames / overlays (order roughly follows spec B-20/C-9/D-13)
UI = [
    'spr_alert_dtector', 'spr_summon_dtector', 'spr_energy_dtector', 'spr_hit_dtector',
    'spr_collision_dtector', 'spr_life_dtector', 'spr_object_dtector', 'spr_bonus_dtector',
    'spr_bonus_calc_dtector', 'spr_lose_spirit_dtector', 'spr_spirits_dtector',
    'spr_spirit_stand_dtector', 'spr_spirits_stand2_dtector', 'spr_spirit_power_dtector',
    'spr_ancient_dtector', 'spr_ancient_cover_dtector', 'spr_battle_menu_dtector',
    'spr_call_menu_dtector', 'spr_select_attack_dtector', 'spr_battle_call_dtector',
    'spr_spirit_ready_dtector', 'spr_spirit_menu_dtector',
    'spr_scan_dtector', 'spr_catch_dtector', 'spr_dtector_catch_dtector',
    'spr_capture_ball_dtector', 'spr_sel_dtector', 'spr_type_dtector', 'spr_font_dtector',
    'spr_database_dtector', 'spr_database_stats_dtector', 'spr_noone_level_dtector',
    'spr_map_dtector', 'spr_map_cover_dtector', 'spr_map_5_dtector', 'spr_area_dtector',
    'spr_stats_menu_dtector', 'spr_status_detail_dtector', 'spr_change_level_dtector',
    'spr_change_map_dtector', 'spr_check_dtector', 'spr_empty_dtector',
    'spr_main_menu_dtector', 'spr_menu_extra_dtector', 'spr_menu_game_dtector',
    'spr_docks_dtector', 'spr_text_sel_dtector', 'spr_sel_letter_dtector', 'spr_ok_dtector',
    'spr_question_dtector', 'spr_defeat_dtector', 'spr_use_move_dtector', 'spr_filter_dtector',
    'spr_config_dtector', 'spr_camp_dtector', 'spr_tv_dtector', 'spr_box_dtector',
    'spr_last_boss_char_dtector', 'spr_digistorm_dtector',
    'spr_train_dtector', 'spr_train_station_dtector', 'spr_train_trail_dtector',
    'spr_train_trail2_dtector',
    'spr_game2_screen_dtector', 'spr_game2_ship_dtector', 'spr_game2_break_dtector',
    'spr_game2_collision_dtector', 'spr_game2_finish_dtector', 'spr_game2_start_dtector',
    'spr_game2_over_dtector', 'spr_game2_goal_dtector', 'spr_game2_score_dtector',
]
# 141-entry digimon_database sprites (rookie..mega, spirits, bosses, ancients,
# final bosses incl. the _b / ranamon variants the db references)
DIGIMON = [
    'spr_agumon_dtector', 'spr_gabumon_dtector', 'spr_veemon_dtector', 'spr_wormmon_dtector',
    'spr_guilmon_dtector', 'spr_terriermon_dtector', 'spr_gotsumon_dtector', 'spr_kokuwamon_dtector',
    'spr_kunemon_dtector', 'spr_mushroomon_dtector', 'spr_gazimon_dtector', 'spr_elecmon_dtector',
    'spr_monodramon_dtector', 'spr_patamon_dtector', 'spr_keramon_dtector', 'spr_toyagumon_dtector',
    'spr_goburimon_dtector', 'spr_greymon_dtector', 'spr_garurumon_dtector', 'spr_exveemon_dtector',
    'spr_stingmon_dtector', 'spr_growlmon_dtector', 'spr_gargomon_dtector', 'spr_frigimon_dtector',
    'spr_ogremon_dtector', 'spr_leomon_dtector', 'spr_shellmon_dtector', 'spr_kuwagamon_dtector',
    'spr_gesomon_dtector', 'spr_deputymon_dtector', 'spr_nanimon_dtector', 'spr_vegiemon_dtector',
    'spr_numemon_dtector', 'spr_thundermon_dtector', 'spr_starmon_dtector', 'spr_strikedramon_dtector',
    'spr_angemon_dtector', 'spr_chrysalimon_dtector', 'spr_rockmon_dtector', 'spr_wizarmon_dtector',
    'spr_snimon_dtector', 'spr_tankmon_dtector', 'spr_guardromon_dtector', 'spr_metalgreymon_dtector',
    'spr_weregarurumon_dtector', 'spr_paildramon_dtector', 'spr_dinobeemon_dtector',
    'spr_wargrowlmon_dtector', 'spr_rapidmon_dtector', 'spr_etemon_dtector', 'spr_skullgreymon_dtector',
    'spr_marinedevimon_dtector', 'spr_orochimon_dtector', 'spr_kimeramon_dtector', 'spr_mummymon_dtector',
    'spr_arukerimon_dtector', 'spr_cyberdramon_dtector', 'spr_mephistomon_dtector',
    'spr_magnaangemon_dtector', 'spr_infermon_dtector', 'spr_grapleomon_dtector', 'spr_myotismon_dtector',
    'spr_cerberusmon_dtector', 'spr_karatenmon_dtector', 'spr_volcamon_dtector',
    'spr_skullscopiomon_dtector', 'spr_andromon_dtector', 'spr_wargreymon_dtector',
    'spr_metalgarurumon_dtector', 'spr_imperialdramon_dtector', 'spr_grandkuwagamon_dtector',
    'spr_gallantmon_dtector', 'spr_megagargomon_dtector', 'spr_blackwargreymon_dtector',
    'spr_justimon_dtector', 'spr_machindramon_dtector', 'spr_phoenixmon_dtector',
    'spr_goldramon_dtector', 'spr_marineangemon_dtector', 'spr_gulfmon_dtector',
    'spr_seraphimon_dtector', 'spr_ophanymon_dtector', 'spr_diaboromon_dtector',
    'spr_saberleomon_dtector', 'spr_venommiotismon_dtector', 'spr_milleniumon_dtector',
    'spr_kingetemon_dtector', 'spr_hiandromon_dtector', 'spr_omegamon_dtector',
    'spr_imperialdramon_fm_dtector', 'spr_gallantmon_cm_dtector', 'spr_belzemon_bm_dtector',
    'spr_armagedomon_dtector', 'spr_zedmilleniumon_dtector', 'spr_malomyotismon_dtector',
    'spr_megidramon_dtector', 'spr_azulogmon_dtector', 'spr_baihumon_dtector',
    'spr_ebonwumon_dtector', 'spr_zhuqiaomon_dtector',
    'spr_agunimon_dtector', 'spr_burningreymon_dtector', 'spr_lobomon_dtector',
    'spr_kendogarurumon_dtector', 'spr_beetlemon_dtector', 'spr_metalkabuterimon_dtector',
    'spr_kazemon_dtector', 'spr_zephyrmon_dtector', 'spr_kumamon_dtector',
    'spr_korikakumon_dtector', 'spr_loweemon_dtector', 'spr_kaiserleomon_dtector',
    'spr_grumblemon_dtector', 'spr_gigasmon_dtector', 'spr_arbormon_dtector',
    'spr_petaldramon_dtector', 'spr_mercurymon_dtector', 'spr_sephirotmon_dtector',
    'spr_ranamon_dtector', 'spr_calmaramon_dtector', 'spr_duskmon_dtector', 'spr_velgrmon_dtector',
    'spr_ancientgreymon_dtector', 'spr_ancientgarurumon_dtector', 'spr_ancientbeetlemon_dtector',
    'spr_ancientkazemon_dtector', 'spr_ancientmegatheriumon_dtector', 'spr_ancientsphinxmon_dtector',
    'spr_kerpymon_dtector', 'spr_kerpymon_b_dtector', 'spr_lucemon_dtector',
]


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
    return 'dt_' + re.sub(r'[^A-Za-z0-9]', '_', name).lower()


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument('--source', type=Path, default=DEFAULT_SOURCE)
    ap.add_argument('--out', type=Path, default=ROOT / 'firmware/include/dt_sprites.h')
    args = ap.parse_args()

    names = list(UI) + list(SHARED)
    for c in CHARS:
        for pose in CHAR_POSES:
            names.append(f'spr_{c}{pose}')
    names += DIGIMON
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
    out.append('// AUTO-GENERATED by tools/port_dtector_assets.py — do not edit by hand.')
    out.append('// Source: dtector_v2 GameMaker sprites, 1bpp (dark pixel = on), MSB-first rows.')
    out.append('#pragma once')
    out.append('#include <pgmspace.h>')
    out.append('struct DTSprite{const char*name;uint8_t w,h,frames;const uint8_t*bits;};')
    entries = []
    for name in ordered:
        w, h, frames = sprite_frames(args.source / name)
        var = ident(name)
        out.append(f'const uint8_t {var}_bits[] PROGMEM = {{')
        out.append(','.join(','.join(f'0x{b:02X}' for b in fr) for fr in frames) + '};')
        out.append(f'const DTSprite {var} = {{"{name}",{w},{h},{len(frames)},{var}_bits}};')
        entries.append(var)
        total_bytes += sum(len(fr) for fr in frames)
    out.append(f'const DTSprite* const dtSpriteTable[] PROGMEM ={{{",".join("&" + e for e in entries)}}};')
    out.append(f'const int DT_SPRITE_COUNT={len(entries)};')
    out.append('inline const DTSprite* dtFind(const char*name){for(int i=0;i<DT_SPRITE_COUNT;i++){const DTSprite*s=dtSpriteTable[i];if(!strcmp(s->name,name))return s;}return nullptr;}')
    args.out.write_text('\n'.join(out) + '\n', encoding='utf-8')
    print(f'OK {len(entries)} sprites, {total_bytes} bytes 1bpp -> {args.out}')


if __name__ == '__main__':
    main()
