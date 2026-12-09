#!/usr/bin/env python3
"""Convert dtector_v2 GameMaker sound effects for Digivice V1 to the firmware
PCM format (11025 Hz mono unsigned 8-bit) and register them in audio_assets.h.

Writes dv1_*.pcm next to the existing SD sound tree and appends the clip table
entries to BOTH the tracked stub header and the local/original full header
(prepare-full.py overlays the latter, so both must list the clips).

Usage: python3 tools/port_dv1_audio.py [--source .../dtector_v2/sounds]
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_SOURCE = Path('local/dtector_v2/sounds')
DEFAULT_SD = ROOT / 'local/original/sdcard/digipet/sound'
HEADERS = [ROOT / 'firmware/include/audio_assets.h',
           ROOT / 'local/original/firmware/include/audio_assets.h']

# GML sound name -> firmware clip id (connect intentionally skipped: no link mode)
SOUNDS: dict[str, str] = {
    'sound_shake': 'dv1shake', 'sound_select': 'dv1sel', 'sound_cancel': 'dv1cancel',
    'sound_start': 'dv1start', 'sound_happy': 'dv1happy', 'sound_sad': 'dv1sad',
    'sound_sad_small': 'dv1sadsm', 'sound_sad_happy': 'dv1sadhp',
    'sound_encounter': 'dv1enc', 'sound_alert_old': 'dv1alert',
    'sound_ready_go': 'dv1ready', 'sound_hit_digivice': 'dv1hit',
    'sound_evo_digivice': 'dv1evo', 'sound_evo_digivice_small': 'dv1evosm',
    'sound_change': 'dv1change', 'sound_finish_game_old': 'dv1end',
}


def convert(source: Path, out_dir: Path, ffmpeg: str) -> dict[str, int]:
    out_dir.mkdir(parents=True, exist_ok=True)
    sizes: dict[str, int] = {}
    for gml_name, clip_id in SOUNDS.items():
        ogg = source / gml_name / f'{gml_name}.ogg'
        if not ogg.is_file():
            raise SystemExit(f'missing sound: {ogg}')
        pcm = out_dir / f'{clip_id}.pcm'
        subprocess.run([ffmpeg, '-y', '-loglevel', 'error', '-i', str(ogg),
                        '-ar', '11025', '-ac', '1', '-f', 'u8', '-c:a', 'pcm_u8',
                        str(pcm)], check=True)
        sizes[clip_id] = pcm.stat().st_size
    return sizes


def patch_header(header: Path, sizes: dict[str, int]) -> bool:
    text = header.read_text(encoding='utf-8')
    match = re.search(r'AudioClip audioClips\[\]=\{(.*?)\};', text, re.S)
    if not match:
        print(f'audioClips table not found in {header}')
        return False
    body = match.group(1)
    entries = ','.join(f'{{"{cid}",nullptr,{size}}}' for cid, size in sizes.items())
    for cid in sizes:  # idempotent: drop any previous dv1 entries first
        body = re.sub(rf',?\{{"{re.escape(cid)}",nullptr,\d+\}}', '', body)
    text = text[:match.start()] + 'AudioClip audioClips[]={' + body + ',' + entries + '};' + text[match.end():]
    header.write_text(text, encoding='utf-8')
    return True


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument('--source', type=Path, default=DEFAULT_SOURCE)
    ap.add_argument('--sd', type=Path, default=DEFAULT_SD)
    ap.add_argument('--ffmpeg', default='ffmpeg')
    args = ap.parse_args()

    sizes = convert(args.source, args.sd, args.ffmpeg)
    total = sum(sizes.values())
    for header in HEADERS:
        if header.is_file() and patch_header(header, sizes):
            print(f'patched {header}')
        elif not header.is_file():
            print(f'skip (missing) {header}')
    for cid, size in sizes.items():
        print(f'{cid}.pcm {size}')
    print(f'total {total} bytes, clips {len(sizes)}')


if __name__ == '__main__':
    main()
