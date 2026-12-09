#!/usr/bin/env python3
"""Convert dtector_v2 GameMaker sprites to a 1bpp C header for the CoreS3
D-3 v2 port. Reads sprite .yy files for frame order + size, thresholds each
PNG frame (dark pixel = on), emits firmware/include/d3_sprites.h.

The D-3 roster is large (13 partners x poses + evolution chains + armors +
59 enemies + ~60 UI sprites); the pipeline is identical to port_dv1_assets.py
but emits its own table so each device app stays self-contained.

Usage: python3 tools/port_d3_assets.py [--source /path/to/dtector_v2]
"""
import argparse, json, re, sys
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_SOURCE = Path('local/dtector_v2/sprites')

UI = [
    'spr_start', 'spr_start_pop', 'spr_sel_start_d3_v2', 'spr_menu_d3_v2',
    'spr_menu_stats_d3_v1', 'spr_menu_stats', 'spr_menu_sel',
    'spr_menu_stats_sel_d3_v2', 'spr_status_evo_d3_v1', 'spr_game_menu_d3_v2',
    'spr_numbers', 'spr_ready_go_d3_v1', 'spr_ready_set_go',
    'spr_battle_menu_d3_v2', 'spr_map_d3_v2', 'spr_map_cover',
    'spr_map_cover_d3_v2', 'spr_map_cover_final_d3_v2', 'spr_char_point_d3_v2',
    'spr_map_change', 'spr_event', 'spr_alert', 'spr_push', 'spr_push_d3_v1',
    'spr_question', 'spr_happy', 'spr_defeat', 'spr_score_d3_v2',
    'spr_check_game_d3_v2', 'spr_learn_game_d3_v2', 'spr_game_piece_d3_v2',
    'spr_game_line_d3_v2', 'spr_village_d3_v2', 'spr_call_d3_v1',
    'spr_call_finish_d3_v1', 'spr_digimentals_v2', 'spr_evo_d3_v1',
    'spr_evo_animation', 'spr_evo_filter', 'spr_evo_img_d3_v2',
    'spr_attack_d3', 'spr_attack_d3_v1', 'spr_attack_d3_v1_small',
    'spr_attack_d3_transparent', 'spr_attack_run_d3_v1', 'spr_attack_run_d3_v2',
    'spr_attack_vs_d3_v2', 'spr_collision_d3_v1', 'spr_hp_d3_v1',
    'spr_dark_tower', 'spr_tower_cover_d3_v2', 'spr_blackscreen',
    'spr_end_d3_v2', 'spr_bonus_dpower_d3_v1', 'spr_imperialdra_fm_evo',
    'spr_omni', 'spr_ani_baihu_defeat', 'spr_diaboromon', 'spr_kuramon',
    'spr_andromon', 'spr_saberleomon',
]
# 13 partners x 6 poses; terrier has no sleep frame in the source art
PARTNERS = ['vee', 'hawk', 'armadillo', 'pata', 'gato', 'worm',
            'agu', 'gabu', 'biyo', 'pal', 'tento', 'goma', 'terrier']
POSES = ['', '_sleep', '_step', '_defeat', '_happy', '_attack']
# evolution-chain + armor sprites, keyed by partner index in the firmware tables
EVOS = [
    'spr_vee_attack', 'spr_exvee', 'spr_paildra', 'spr_imperialdra', 'spr_imperialdra_fm',
    'spr_flamedra', 'spr_raidra', 'spr_magna',
    'spr_hawk_attack', 'spr_aquila', 'spr_silphy', 'spr_valkyri', 'spr_halse', 'spr_shuri',
    'spr_armadillo_attack', 'spr_ankilo', 'spr_shakkou', 'spr_vike', 'spr_dig', 'spr_submari',
    'spr_pata_attack', 'spr_ange', 'spr_magnaange', 'spr_seraphi', 'spr_pegasus',
    'spr_gato_attack', 'spr_gato_c', 'spr_angewo', 'spr_magnadra', 'spr_neferti',
    'spr_worm_attack', 'spr_sting', 'spr_dinobe', 'spr_grankuwaga', 'spr_puchiemon',
    'spr_agu_attack', 'spr_grey', 'spr_metalgrey', 'spr_wargrey', 'spr_omni',
    'spr_gabu_attack', 'spr_garuru', 'spr_weregaruru', 'spr_metalgaruru',
    'spr_biyo_attack', 'spr_birdra', 'spr_garuda',
    'spr_pal_attack', 'spr_toge', 'spr_lily',
    'spr_tento_attack', 'spr_kabuteri', 'spr_megakabuteri',
    'spr_goma_attack', 'spr_ikaku', 'spr_zudo',
    'spr_terrier_attack', 'spr_gargo', 'spr_rapid_gold',
]
ENEMIES = [
    'spr_revolmon', 'spr_toyagumon_v2', 'spr_kuwagamon', 'spr_gorillamon',
    'spr_minotaurmon', 'spr_meramon', 'spr_tankmon', 'spr_kokuwamon',
    'spr_thundermon', 'spr_woodmon', 'spr_deltamon_v2', 'spr_gizamon',
    'spr_yunimon_v2', 'spr_gokimon', 'spr_megadramon_v2', 'spr_vegimon_v2',
    'spr_mushmon', 'spr_dokugumon_v2', 'spr_jyureimon', 'spr_kunemon',
    'spr_okuwamon', 'spr_ninjamon', 'spr_snimon_v2', 'spr_coelmon',
    'spr_ganimon', 'spr_gesomon', 'spr_marinedevimon', 'spr_mammon',
    'spr_metalgrey', 'spr_ghoulmon', 'spr_weregaruru', 'spr_daemon',
    'spr_garuda', 'spr_eaglemon', 'spr_lily', 'spr_metaltyrannomon',
    'spr_megakabuteri', 'spr_kimeramon', 'spr_zudo', 'spr_ebemon_v2',
    'spr_wendimon', 'spr_andiramon', 'spr_cherubimon_vice', 'spr_arukerimon',
    'spr_mummymon', 'spr_blackwargreymon_v2', 'spr_kuramon', 'spr_tsumemon',
    'spr_keramon', 'spr_chrysalimon', 'spr_infermon', 'spr_diaboromon',
    'spr_guardromon', 'spr_paildra', 'spr_magnaange', 'spr_angewo',
    'spr_shakkou', 'spr_dinobe', 'spr_silphy',
]
HELPERS = ['spr_koromon', 'spr_tsunomon', 'spr_tanemon', 'spr_pukamon',
           'spr_mochimon', 'spr_yokomon', 'spr_gummymon']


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
    return 'd3_' + re.sub(r'[^A-Za-z0-9]', '_', name).lower()


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument('--source', type=Path, default=DEFAULT_SOURCE)
    ap.add_argument('--out', type=Path, default=ROOT / 'firmware/include/d3_sprites.h')
    args = ap.parse_args()

    names = list(UI)
    for p in PARTNERS:
        for pose in POSES:
            n = f'spr_{p}{pose}'
            if n == 'spr_terrier_sleep':
                continue  # no sleep art for Terriermon (spec: partner 12)
            names.append(n)
    names += EVOS + ENEMIES + HELPERS
    # dedupe, keep order (evo/enemy tables reuse several chain sprites)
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
    out.append('// AUTO-GENERATED by tools/port_d3_assets.py — do not edit by hand.')
    out.append('// Source: dtector_v2 GameMaker sprites, 1bpp (dark pixel = on), MSB-first rows.')
    out.append('#pragma once')
    out.append('#include <pgmspace.h>')
    out.append('struct D3Sprite{const char*name;uint8_t w,h,frames;const uint8_t*bits;};')
    entries = []
    for name in ordered:
        w, h, frames = sprite_frames(args.source / name)
        var = ident(name)
        out.append(f'const uint8_t {var}_bits[] PROGMEM = {{')
        out.append(','.join(','.join(f'0x{b:02X}' for b in fr) for fr in frames) + '};')
        out.append(f'const D3Sprite {var} = {{"{name}",{w},{h},{len(frames)},{var}_bits}};')
        entries.append(var)
        total_bytes += sum(len(fr) for fr in frames)
    out.append(f'const D3Sprite* const d3SpriteTable[] PROGMEM ={{{",".join("&" + e for e in entries)}}};')
    out.append(f'const int D3_SPRITE_COUNT={len(entries)};')
    out.append('inline const D3Sprite* d3Find(const char*name){for(int i=0;i<D3_SPRITE_COUNT;i++){const D3Sprite*s=d3SpriteTable[i];if(!strcmp(s->name,name))return s;}return nullptr;}')
    args.out.write_text('\n'.join(out) + '\n', encoding='utf-8')
    print(f'OK {len(entries)} sprites, {total_bytes} bytes 1bpp -> {args.out}')


if __name__ == '__main__':
    main()
