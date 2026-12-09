#!/usr/bin/env python3
"""Convert the one D-Power-exclusive sound (sound_evo_dpower) to PCM and
register it. Everything else the device plays is shared dv1*/d3* clips:
select/cancel/encounter/alert/ready_go/start/happy*/sad*/shake/attack*/
hit/collision/charge/evo_boss(=d3evoboss)/swipe->(reuse d3ok? no: see ALIASES).
"""
from pathlib import Path
import re, subprocess

ROOT = Path(__file__).resolve().parents[1]
SRC = Path('local/dtector_v2/sounds')
SD = ROOT / 'local/original/sdcard/digipet/sound'
HEADERS = [ROOT / 'firmware/include/audio_assets.h',
           ROOT / 'local/original/firmware/include/audio_assets.h']

SOUNDS = {'sound_evo_dpower': 'dpevo'}
# GML name -> existing firmware clip id (all already on SD after the d3 sync)
ALIASES = {
    'sound_select': 'dv1sel', 'sound_cancel': 'dv1cancel',
    'sound_encounter': 'dv1enc', 'sound_encounter_new': 'd3enc',
    'sound_alert': 'dv1alert', 'sound_ready_go': 'dv1ready',
    'sound_start': 'dv1start', 'sound_swipe': 'd3charge',
    'sound_attack': 'dv1atk', 'sound_attack_defense': 'dv1atk',
    'sound_attack_hit': 'dv1hit', 'sound_collision': 'd3col',
    'sound_evo_boss': 'd3evoboss', 'sound_shake': 'dv1step',
    'sound_char_happy_long': 'd3happyl', 'sound_char_happy_small': 'd3happy',
    'sound_char_sad_long': 'd3sadl', 'sound_char_sad_small': 'd3sadsm',
    'sound_change': 'd3newmap',
}

sizes = {}
for gml, cid in SOUNDS.items():
    ogg = SRC / gml / f'{gml}.ogg'
    pcm = SD / f'{cid}.pcm'
    subprocess.run(['ffmpeg', '-y', '-loglevel', 'error', '-i', str(ogg),
                    '-ar', '11025', '-ac', '1', '-f', 'u8', '-c:a', 'pcm_u8',
                    str(pcm)], check=True)
    sizes[cid] = pcm.stat().st_size

for header in HEADERS:
    if not header.is_file():
        print('skip', header); continue
    text = header.read_text(encoding='utf-8')
    m = re.search(r'AudioClip audioClips\[\]=\{(.*?)\};', text, re.S)
    if not m:
        print('table not found', header); continue
    body = m.group(1)
    entries = ','.join(f'{{"{c}",nullptr,{s}}}' for c, s in sizes.items())
    for c in sizes:
        body = re.sub(rf',?\{{"{re.escape(c)}",nullptr,\d+\}}', '', body)
    text = text[:m.start()] + 'AudioClip audioClips[]={' + body + ',' + entries + '};' + text[m.end():]
    header.write_text(text, encoding='utf-8')
    print('patched', header)

for c, s in sizes.items():
    print(f'{c}.pcm {s}')
for g, c in ALIASES.items():
    print(f'alias {g} -> {c}')
