#!/usr/bin/env python3
"""Convert D-Tector-exclusive sounds to PCM and register them; print the
alias table for the shared clips (everything else the device plays was
already synced as dv1*/d3* clips). Connect-tree sounds are not ported.
"""
from pathlib import Path
import re, subprocess

ROOT = Path(__file__).resolve().parents[1]
SRC = Path('local/dtector_v2/sounds')
SD = ROOT / 'local/original/sdcard/digipet/sound'
HEADERS = [ROOT / 'firmware/include/audio_assets.h',
           ROOT / 'local/original/firmware/include/audio_assets.h']

SOUNDS = {
    'sound_alert_old': 'dtalert',
    'sound_attack_travel': 'dtattrav',
    'sound_bonus_dtector': 'dtbonus',
    'sound_boss_encounter_dtector': 'dtbossenc',
    'sound_catch_dtector': 'dtcatch',
    'sound_change_dock_dtector': 'dtdockchg',
    'sound_change_final_map_dtector': 'dtfinal',
    'sound_deport_dtector': 'dtdeport',
    'sound_digipower_fail_dtector': 'dtdpfail',
    'sound_digipower_success_dtector': 'dtdpok',
    'sound_digistorm_dtector': 'dtdstorm',
    'sound_end_koichi_dtector': 'dtendko',
    'sound_end_lucemon_dtector': 'dtendlu',
    'sound_endgame_dtector': 'dtend',
    'sound_event_2': 'dtevent',
    'sound_evo_ancient_dtector': 'dtevoanc',
    'sound_evo_dtector': 'dtevo',
    'sound_evo_sprite_dtector': 'dtevospr',
    'sound_explode_dtector': 'dtexpl',
    'sound_game_start_dtector': 'dtgstart',
    'sound_last_boss_dtector': 'dtlastboss',
    'sound_launch_attack': 'dtlaunch',
    'sound_level_down_dtector': 'dtlvldn',
    'sound_level_up_dtector': 'dtlvlup',
    'sound_lose_dtector': 'dtlose',
    'sound_rocket_asteroid': 'dtast',
    'sound_rocket_crash': 'dtcrash',
    'sound_rocket_goal': 'dtgoal',
    'sound_rocket_start': 'dtrstart',
    'sound_spirit_off_dtector': 'dtspoff',
    'sound_summon_digimon_dtector': 'dtsummon',
    'sound_swap_char_dtector': 'dtswap',
}
# GML name -> existing firmware clip id
ALIASES = {
    'sound_select': 'dv1sel', 'sound_cancel': 'dv1cancel',
    'sound_char_happy_long': 'd3happyl', 'sound_char_happy_small': 'd3happy',
    'sound_encounter_new': 'd3enc', 'sound_ready_go': 'dv1ready',
    'sound_shake': 'dv1shake', 'sound_sad': 'dv1sad',
    'sound_evo_boss': 'd3evoboss', 'sound_change': 'd3newmap',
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
