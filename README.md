# DigiPocket for CoreS3

[简体中文](README_cn.md) · [Offline evolution chart](web/进化路线图.html)

This repository contains the CoreS3 firmware, browser edition and a monochrome sample roster: the Agumon egg, Botamon, and Koromon's complete ordinary evolution branch.

From the repository root, run `python3 -m http.server 8000`, then open `http://localhost:8000/web/`. A selects, B confirms, and C goes back. Open the evolution chart directly in a browser for offline reference.

Optional DIM and expanded sprite packs are distributed separately.

## Digivice V1

The firmware ships a complete port of the first-generation Digivice (behaviour translated event-by-event from the original GameMaker source). Pick DIGIVICE V1 in the boot menu, or hold C anywhere to switch devices.

**Loop**: choose a partner -> walk (shake the device or tap the LCD for steps; a random encounter fires every 500 steps, the boss when the distance hits zero) -> battle (mash to win the push, then turn-based attack animations) -> clear all seven areas -> ending parade -> post-game fast travel.

Key mechanics:

- Three keys: A confirm / B select / C back. C on the walk screen blanks the LCD; any touch wakes it.
- D-Power: +1 per 100 steps. Spend it mid-battle to evolve (3 for stage 1, 6 for stage 2); evolving refills HP.
- Evolution roll: shake during READY-GO to charge energy (overcharging past 10 resets it to 3), then `energy x10 > random` decides.
- Push duel: mash A/B (or tap) - presses x3 beats a random roll for first attack.
- Terrain bonus: certain partners gain +1 attack in certain areas.
- Mid-battle swap to any partner not yet used this fight.
- Rescue: 10% after a non-boss win - mash B more than 12 times in the window to unlock a new partner.
- Two minigames in the menu (slot and cards); score x50 comes off the distance.

**Sound** needs the SD resource pack (`/digipet/sound/dv1_*.pcm`, 16 clips, ~583 KB). Without a card the game runs silently; everything else works.

**Serial debug** (115200 baud, commands prefixed `dv1 `): `step N` add steps - `state` full state dump - `reset` - `cheat` - `battle [enemyId]` jump into a fight - `pause`/`run`/`adv N` freeze and step exact frames - `tap N` simulate taps - `anim idle [step]` tune pose speed - `sens X` shake threshold - `timeout N` auto-off - `sleep`/`wake` LCD power.

## Digivice D-3 v2

The second device: a full port of the original D-3 (67 GML objects / ~12.5k lines translated event by event). Pick D-3 V2 in the boot menu or hold C to switch.

What is different from the V1:

- The four-key device maps onto three keys: A confirm, B cycles (**hold to cycle back**), C back.
- 8 maps x 4 areas with a per-save shuffled order (map 4 is always the Terriermon arc, map 8 the finale) and a shuffled zone structure (dark tower / event / miniboss / boss).
- 13 partners - the 02 cast plus the Agumon group and the story-only Terriermon - with five evolution tiers including DNA fusion and two super-mega finals (Imperialdramon FM, Omnimon).
- Digimental armor eggs: consumed per battle, with a 10/50/100% break roll after (miracle/fate eggs always break).
- Charge-and-clash battles: READY-GO shake charging (overcharging past 9 resets to 5), then four turns on a truth table, attack-value comparison at the clash point.
- Evolution costs D-Power (8/12/16/20) and is gated by story progress plus the DNA partner being in the party.
- Dark-tower sieges (HP 10, three rounds, energy decides the volley count) with a Guardromon round on the armor path.
- Seven walk events, two minigames (block shooter x10, egg memory x30), enemies that evolve mid-fight (Wendimon and Kuramon chains), and a new-game+ cicle that swaps the partner cast.

Separate NVS save (`d3-save`), independent from the vpet and V1.

Serial debug prefix `d3 `: step/state/reset/cheat/autorun/sens/anim/pause/run/adv/tap/warp/sleep/wake/save - `warp <zone>` jumps to a zone of the current map, `tap N` simulates shakes and mashes.

## Digivice D-Power (EU)

The third device: a full port of the EU D-Power (43+ GML objects). Pick D-Power in the boot menu or hold C to switch.

What is different from the V1 and D-3:

- Three keys + full touch: A confirm / tap, B cycle (**hold to reverse**), C back (**press 3x at an encounter to run away, +500 distance**). Swipe left = next item, swipe right = back.
- Cards instead of items: 4 battle-card types (speed / attack / defense / sniper, stock up to 4 each) plus an evolution-card slot. **Scan cards by swiping across the LCD** - a long fast swipe is PERFECT (x1.5), shorter is GOOD (x1.25) or OK (x1.1).
- 6 maps x 4 areas on an endless loop (new-game+ swaps the map each cycle). Areas roll fresh encounter types per map: card shop, Calumon rescue, or bosses.
- 7 partners (Guilmon / Renamon / Terriermon / Lopmon / Impmon / Cyberdramon / Veemon) with up to 5 evolution stages each; evolution cards cost D-Power 4/8/12/16/24 and only ever evolve upward.
- Battles: projectile clash decided by raw attack values, dodge rolls on speed, enemy counter-boosts (heal / speed / attack / random), and a counter-attack window where a defense card heals instead.
- Second-phase bosses on maps 3-5 (Lopmon -> Antylamon, Impmon -> Belzemon, Mephistomon -> Gulfmon ...).
- Walk events: partner rescue (recruit), thief chase (mash to keep your D-Power and your partner), card shop (random stock and prices), Calumon rescue (shake/tap the energy down to 0 for D-Power 99 + an evolution card), and a card-theft cutscene when you lose with a fat deck.
- Map finales: finish_2..5 cutscenes (the thief mug, the Lopmon/Cyberdramon reveal, the Calumon rescue granting evo-card 4, and the partner parade with the Impmon reveal and a Mephistomon teaser) then the whole party walks into the next map.
- Whack-a-mole minigame from the menu: 30s + bonus rounds, points pay out 1 D-Power per 5.

Separate NVS save (`dp-save`), independent from the vpet, V1 and D-3.

Serial debug prefix `dp `: step/state/reset/cheat/unlock/party [0]/lose/finish/swapmap/game/autorun/anim/pause/run/adv/dist/map/card/evo/dpower/swipe/scan/battle/event/dpush/hp/mehp/evoform/evoboss - `event <0..3>` jumps into a specific event, `evoboss` replays the boss second phase.

## Digivice D-Tector (EU)

The fourth device: a full port of the EU D-Tector V2 (89 GML objects, ~13.5k lines of GameMaker source). Pick D-Tector in the boot menu.

What is different from the other devices:

- Text-entry boot chain: pick one of 5 heroes (Takuya / Koji / JP / Zoe / Tommy - Koichi is the hidden 6th, unlocked by the ending), type your name on the letter wheel, then the capture opener - **swipe a real barcode across the LCD**: a scrolling line samples the 3-bit pattern (leading edge, width, trailing edge) and docks the matching Digimon.
- Spirit battles: summon a spirit (DP charge), pick moves from the summoned roster, projectiles fly and clash mid-screen with triangle dominance ENERGY > ABILITY > CRUNCH > ENERGY; wins level you up (or evolve - normal / spirit / ancient, up to 294-frame evolution cutscenes), losses level you down and a defeat deletes your spirit until you re-dock it.
- 13 areas on foot (6000 distance each): map-change codes, the DigiDigit code entry (e.g. VSJK1) for special Digimon, docks to restock your roster, and the full status / DB / spirits / position menu family.
- Walk events: the digistorm QTE (mash through 40 key presses while walk-ins drain your distance), the TV (static rolls into a catch minigame), dock GAME1 (start-timing rounds, attack fly / hit / miss chains with bonus payouts), rocket-dodge GAME2 (steer 3 lanes, crash costs 5 and respawns from a backup row), and the heal camp.
- Ending trilogy on the second finish at area 12: koichi joins (ENDEKO), lucemon falls (ENDELUC), the THANK YOU train boards your whole party and rolls into new-game+ (area 0, distance reset, roster kept, koichi included).

Separate NVS save (`dt-save`), independent from the vpet, V1, D-3 and D-Power.

Serial debug prefix `dt `: state/reset/pause/run/adv N/step/walk/walkh/txt/ch/sc/db/bt/event/g2row/sadroll/spirits + injections lb/area/dist/fin/foe/hpe/hpm/dock/dp/lvl/spirit/party/ng/nxt/irv/unlock - `dt dbg` prints a seq-verified per-state probe line (the QA harness pins exact frames with it).

## Screenshots

**Battle animation**

![Battle animation](docs/screenshots/battle-preview.gif)

**DIM sprite pack preview**

![DIM sprite overview](docs/screenshots/dim-overview.png)

**MegaloGrowmon: classic and DIM**

![MegaloGrowmon comparison](docs/screenshots/megalo-growmon-comparison.png)

The DIM images show the optional resource pack. [Open the offline evolution chart](web/进化路线图.html).

## Install on CoreS3

1. Install Python 3 and PlatformIO Core (`python3 -m pip install --user platformio`). Make sure `pio --version` works.
2. Connect your M5Stack CoreS3 with a USB data cable. Back up your existing device before upgrading.
3. From the repository root, run `./烧录到CoreS3.command` on macOS, or `pio run -d firmware -e cores3 -t upload` on other platforms. To choose the serial port explicitly, add `--upload-port <port>`.
4. After upload, restart the device. The embedded monochrome roster is available without an SD card. Press A to select, B to confirm, and C to go back. Hold A on the home screen to open the extended menu.

For a compile-only check, run `pio run -d firmware -e cores3`. The firmware was compiled locally. The upload script was syntax-checked without a physical device.

## Optional SD card resources

Extract the separately distributed resource pack. Back up any existing `digipet` folder on the FAT32 microSD card, then copy the extracted `sdcard/digipet` folder to the card root. The resulting layout must contain `/digipet/catalog.tsv`, `/digipet/database/` and, when provided, `/digipet/dim/` and `/digipet/sound/`. Do not copy the outer `sdcard` folder itself.

On macOS, you can also use `./复制素材到SD卡.command "/path/to/extracted/sdcard/digipet" "/Volumes/SDCARD"`. The helper checks the copied files and backs up the existing resource directory before replacing it. Eject the card, insert it in the CoreS3, and restart. Choose DIM COLOR in Settings to use available DIM sprites.

## Local development with the full resource set

Edit shared source in the repository root. In the migrated checkout, the original local resources are under the ignored `local/original/` directory. Run `python3 tools/prepare-full.py` to stage the current tracked source and full resources in `local/full-build/`. Regenerate that build directory after editing the shared source.

## Disclaimer & Asset Attribution

- **Non-commercial fan project**: DigiPocket is an unofficial, non-commercial fan project created solely for personal study, hardware tinkering, and nostalgic preservation. It is not affiliated with, endorsed by, or sponsored by Bandai Co., Ltd. or any official rights holders. Commercial distribution or sale (including selling pre-flashed devices or bundled resource packs) is prohibited.
- **Third-party assets & references**: All Digimon characters, names, lore, classic LCD sprites, and audio references remain the intellectual property of Bandai Co., Ltd. and their respective copyright holders. Main v-pet mechanics reference classic LCD pets and D-Sprite; the four ported digivice modes reference community GameMaker ports (`dtector_v2`) and original hardware behavior; optional DIM color sprites are converted from publicly indexed official templates, Aderek sprite sheets, and community contributions via `dim.digitallink.games` (individual credits and source links are preserved in [the evolution chart](web/进化路线图.html)).
- **License scope & takedown**: The [GNU GPL-3.0 license](LICENSE) applies strictly to the original firmware, web UI, and tooling source code created for this project, and does not grant rights to third-party or official IP assets. If any rights holder or creator wishes an asset or reference removed or updated, please open an issue and it will be addressed promptly.
- **No warranty**: This software is provided "as is", without warranty of any kind. Always back up your CoreS3 NVS data and microSD card before flashing firmware or updating resources.
