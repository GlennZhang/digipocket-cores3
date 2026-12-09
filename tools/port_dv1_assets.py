#!/usr/bin/env python3
"""Convert dtector_v2 GameMaker sprites to a 1bpp C header for the CoreS3
Digivice V1 port. Reads sprite .yy files for frame order + size, thresholds
each PNG frame (dark pixel = on), emits firmware/include/dv1_sprites.h.

Usage: python3 tools/port_dv1_assets.py [--source /path/to/dtector_v2]
"""
import argparse, json, re, sys
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_SOURCE = Path('local/dtector_v2/sprites')

UI = ['spr_start', 'spr_start_pop', 'spr_status_digivice_v1', 'spr_menu_digivice_v1',
      'spr_menu_stats_digivice_v1', 'spr_status_menu_digivice_v1', 'spr_menu_stats',
      'spr_menu_stats_d3_v1', 'spr_map__digivice_v1', 'spr_map_cover',
      'spr_battle_alert_digivice_v1', 'spr_battle_menu_digivice_v1', 'spr_battle_push_digivice_v1',
      'spr_ready_go_d3_v1', 'spr_status_attack_defense_v1',
      'spr_end_digivice_v1',
      'spr_card_digivice_v1', 'spr_numbers']
SMALL = ['spr_attack_digivice_v1', 'spr_attack_d3_v1', 'spr_attack_d3_v1_small',
         'spr_hp_bar_digivice_v1', 'spr_happy', 'spr_defeat', 'spr_evo_digivice_v1',
         'spr_evo_filter', 'spr_evo_filter_digivice_v1']
ENEMIES = ['spr_scumon', 'spr_numemon', 'spr_shellmon', 'spr_bakemon', 'spr_picodevimon',
           'spr_gazimon', 'spr_hangyomon', 'spr_anomalocarimon', 'spr_tyranomon',
           'spr_phantomon', 'spr_megadramon_s', 'spr_warumonzaemon', 'spr_devimon_digivice',
           'spr_etemon', 'spr_myotismon', 'spr_metalseadramon', 'spr_puppetmon',
           'spr_mugendramon', 'spr_piedmon']
PARTNERS = ['agu', 'gabu', 'biyo', 'pal', 'tento', 'goma', 'pata', 'gato']
POSES = ['', '_sleep', '_step', '_defeat', '_happy', '_attack']
EVOS = ['spr_grey', 'spr_metalgrey', 'spr_garuru', 'spr_weregaruru', 'spr_birdra',
        'spr_garuda', 'spr_toge', 'spr_lily', 'spr_kabuteri', 'spr_megakabuteri',
        'spr_ikaku', 'spr_zudo', 'spr_ange', 'spr_magnaange', 'spr_angewo_d', 'spr_magnadra']


def load_yy(path: Path) -> dict:
    text = path.read_text(encoding='utf-8')
    return json.loads(re.sub(r',(\s*[}\]])', r'\1', text))


def frame_guid(frame: dict) -> str:
    """New yy format stores the frame GUID in `name`; old nests it in `id`."""
    nested = frame.get('id')
    if isinstance(nested, dict):
        return str(nested['name'])
    return str(frame['name'])


def sprite_frames(folder: Path) -> tuple[int, int, list[bytes]]:
    yy = load_yy(folder / f'{folder.name}.yy')
    w, h = int(yy['width']), int(yy['height'])
    frames = [frame_guid(f) for f in yy.get('frames', [])]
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
    return 'dv1_' + re.sub(r'[^A-Za-z0-9]', '_', name).lower()


# --- synthetic sprites (no GML source: authored here) -------------------------
# The GML stats screen only ships DISTANCE / STEPS / D-POWER label frames and
# wraps page 3 back onto DISTANCE, so wins/battles/rate never got a label.
# `spr_stats_win` fills that gap with a 3x5 font drawn at 4 px pitch.
FONT_3X5 = {
    'W': ['10001', '10001', '10101', '11011', '10001'],
    'I': ['111', '010', '010', '010', '111'],
    'N': ['1001', '1101', '1101', '1011', '1001'],
    'B': ['1110', '1001', '1110', '1001', '1110'],
    'T': ['11111', '00100', '00100', '00100', '00100'],
    'L': ['1000', '1000', '1000', '1000', '1111'],
    'R': ['1110', '1001', '1110', '1100', '1001'],
    'A': ['0110', '1001', '1111', '1001', '1001'],
    'E': ['1111', '1000', '1110', '1000', '1111'],
}
# rows line up with the 4x5 digit sprites in spr_numbers (y = 0 / 6 / 11)
STATS_WIN_ROWS = [('WIN', 0), ('BTL', 8)]  # 5-tall rows with a 3 px gap


def stats_win_frame(w: int = 32, h: int = 16) -> bytes:
    stride = (w + 7) // 8
    buf = bytearray(stride * h)
    for text, y0 in STATS_WIN_ROWS:
        x = 0
        for ch in text:
            glyph = FONT_3X5[ch]
            for ry, row in enumerate(glyph):
                for rx, bit in enumerate(row):
                    if bit == '1':
                        py, px = y0 + ry, x + rx
                        buf[py * stride + px // 8] |= 0x80 >> (px % 8)
            x += len(glyph[0]) + 1
    return bytes(buf)


SYNTHETIC = {'spr_stats_win': (32, 16, [stats_win_frame()])}


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument('--source', type=Path, default=DEFAULT_SOURCE)
    ap.add_argument('--out', type=Path, default=ROOT / 'firmware/include/dv1_sprites.h')
    args = ap.parse_args()

    names = UI + SMALL + ENEMIES + [f'spr_{p}{pose}' for p in PARTNERS for pose in POSES] + EVOS
    missing = [n for n in names if not (args.source / n).is_dir()]
    if missing:
        print('MISSING SPRITES:', ', '.join(missing))
        sys.exit(1)

    out: list[str] = []
    total_bytes = 0
    out.append('// AUTO-GENERATED by tools/port_dv1_assets.py — do not edit by hand.')
    out.append('// Source: dtector_v2 GameMaker sprites, 1bpp (dark pixel = on), MSB-first rows.')
    out.append('#pragma once')
    out.append('#include <pgmspace.h>')
    out.append('struct Dv1Sprite{const char*name;uint8_t w,h,frames;const uint8_t*bits;};')
    entries = []
    for name in names:
        folder = args.source / name
        try:
            w, h, frames = sprite_frames(folder)
        except Exception as e:
            raise SystemExit(f'{name}: {e}')
        var = ident(name)
        out.append(f'const uint8_t {var}_bits[] PROGMEM = {{')
        hexrows = []
        for fr in frames:
            hexrows.append(','.join(f'0x{b:02X}' for b in fr))
        out.append(','.join(hexrows) + '};')
        out.append(f'const Dv1Sprite {var} = {{\"{name}\",{w},{h},{len(frames)},{var}_bits}};')
        entries.append(var)
        total_bytes += sum(len(fr) for fr in frames)
    for name, (w, h, frames) in SYNTHETIC.items():
        var = ident(name)
        out.append(f'const uint8_t {var}_bits[] PROGMEM = {{')
        out.append(','.join(','.join(f'0x{b:02X}' for b in fr) for fr in frames) + '};')
        out.append(f'const Dv1Sprite {var} = {{"{name}",{w},{h},{len(frames)},{var}_bits}};')
        entries.append(var)
        total_bytes += sum(len(fr) for fr in frames)
    out.append(f'const Dv1Sprite* const dv1SpriteTable[] PROGMEM ={{{",".join("&" + e for e in entries)}}};')
    out.append(f'const int DV1_SPRITE_COUNT={len(entries)};')
    out.append('inline const Dv1Sprite* dv1Find(const char*name){for(int i=0;i<DV1_SPRITE_COUNT;i++){const Dv1Sprite*s=dv1SpriteTable[i];if(!strcmp(s->name,name))return s;}return nullptr;}')
    args.out.write_text('\n'.join(out) + '\n', encoding='utf-8')
    print(f'OK {len(entries)} sprites, {total_bytes} bytes 1bpp -> {args.out}')


if __name__ == '__main__':
    main()
