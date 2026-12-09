#!/usr/bin/env python3
"""Convert dtector_v2 GameMaker sound effects for the D-3 v2 app to the
firmware PCM format (11025 Hz mono unsigned 8-bit) and register them in
audio_assets.h.

Sounds shared with Digivice V1 (select / cancel / encounter / alert_old /
ready_go / hit_digivice / evo_digivice_small) reuse the existing dv1* clips;
only D-3-specific ones are converted here with the d3 prefix.

Usage: python3 tools/port_d3_audio.py [--source .../dtector_v2/sounds]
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

# GML sound name -> firmware clip id (shared dv1 clips are aliased, not copied)
SOUNDS: dict[str, str] = {
    'sound_char_happy_small': 'd3happy', 'sound_char_happy_long': 'd3happyl',
    'sound_char_sad_small': 'd3sadsm', 'sound_char_sad_long': 'd3sadl',
    'sound_encounter_new': 'd3enc', 'sound_start_new': 'd3start',
    'sound_hit_old': 'd3hit', 'sound_collision_old': 'd3col',
    'sound_collision_cont_old': 'd3colc', 'sound_charge_old': 'd3charge',
    'sound_event_2': 'd3event', 'sound_event_village': 'd3village',
    'sound_run': 'd3run',
    'sound_run_escape': 'd3runesc', 'sound_evo_d3_v2': 'd3evo',
    'sound_evo_d3_v2_long': 'd3evol', 'sound_evo_boss': 'd3evoboss',
    'sound_end_map': 'd3endmap', 'sound_new_map': 'd3newmap',
    'sound_final_map': 'd3finalmap', 'sound_win_minigame': 'd3win',
    'sound_ok_minigame': 'd3ok', 'sound_correct_egg': 'd3egg',
}

# GML names that already exist as dv1* clips in audio_assets.h
ALIASES: dict[str, str] = {
    'sound_select': 'dv1sel', 'sound_cancel': 'dv1cancel',
    'sound_encounter': 'dv1enc', 'sound_alert_old': 'dv1alert',
    'sound_ready_go': 'dv1ready', 'sound_hit_digivice': 'dv1hit',
    'sound_evo_digivice_small': 'dv1evosm',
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
    for cid in sizes:  # idempotent: drop any previous d3 entries first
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

    missing = [g for g in ALIASES if not (args.source / g / f'{g}.ogg').is_file()]
    if missing:
        sys.exit(f'alias sources missing: {missing}')
    sizes = convert(args.source, args.sd, args.ffmpeg)
    total = sum(sizes.values())
    for header in HEADERS:
        if header.is_file() and patch_header(header, sizes):
            print(f'patched {header}')
        elif not header.is_file():
            print(f'skip (missing) {header}')
    for gml, clip in ALIASES.items():
        print(f'alias {gml} -> {clip}')
    for cid, size in sizes.items():
        print(f'{cid}.pcm {size}')
    print(f'total {total} bytes, new clips {len(sizes)}, aliases {len(ALIASES)}')


if __name__ == '__main__':
    main()
