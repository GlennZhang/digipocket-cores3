// Digivice D-3 v2 (EU) for CoreS3.
// Stage 1+2: app slot, static tables, save, boot partner select, walk/step
// engine with the zone-type encounter driver, menus, gallery/evolution/egg
// browsers, map + destination switching, map-opening cutscene.
// Battle chain, events and minigames land in later stages (D3_SOON stubs).
// Logic runs at 60 Hz like the GML original (1 frame = 16.667 ms).
#pragma once
#include "d3_sprites.h"

// ---- static data (spec section 3) ----
// evolution tiers 0..4: sprite name, hp, atk; armors: sprite, hp, atk, egg index
struct D3Evo { const char* spr; uint8_t hp, atk; };
struct D3Armor { const char* spr; uint8_t hp, atk; int8_t egg; };
struct D3Partner {
  const char* name;
  const char* pose[6];        // base, sleep, walk, defeat, happy, attack
  D3Evo evo[5]; uint8_t evoCount;
  D3Armor armor[3]; uint8_t armorCount;
  int8_t eggs[3]; uint8_t eggCount;   // compatible digimentals
};
const D3Partner d3Partners[13] = {
  {"Veedramon..Vmon", {"spr_vee","spr_vee_sleep","spr_vee_step","spr_vee_defeat","spr_vee_happy","spr_vee_attack"},
   {{"spr_vee_attack",3,1},{"spr_exvee",8,3},{"spr_paildra",11,4},{"spr_imperialdra",14,5},{"spr_imperialdra_fm",15,6}},5,
   {{"spr_flamedra",5,3,0},{"spr_raidra",7,3,1},{"spr_magna",14,5,9}},3,{0,1,9},3},
  {"Hawkmon", {"spr_hawk","spr_hawk_sleep","spr_hawk_step","spr_hawk_defeat","spr_hawk_happy","spr_hawk_attack"},
   {{"spr_hawk_attack",3,1},{"spr_aquila",7,3},{"spr_silphy",11,4},{"spr_valkyri",14,5},{"",0,0}},4,
   {{"spr_halse",5,3,2},{"spr_shuri",7,3,3},{"",0,0,-1}},2,{2,3,0},2},
  {"Armadillomon", {"spr_armadillo","spr_armadillo_sleep","spr_armadillo_step","spr_armadillo_defeat","spr_armadillo_happy","spr_armadillo_attack"},
   {{"spr_armadillo_attack",3,1},{"spr_ankilo",9,3},{"spr_shakkou",11,4},{"spr_vike",14,5},{"",0,0}},4,
   {{"spr_dig",6,3,4},{"spr_submari",7,3,5},{"",0,0,-1}},2,{4,5,0},2},
  {"Patamon", {"spr_pata","spr_pata_sleep","spr_pata_step","spr_pata_defeat","spr_pata_happy","spr_pata_attack"},
   {{"spr_pata_attack",3,1},{"spr_ange",7,3},{"spr_magnaange",11,4},{"spr_seraphi",14,5},{"",0,0}},4,
   {{"spr_pegasus",7,3,6},{"",0,0,-1},{"",0,0,-1}},1,{6,0,0},1},
  {"Gatomon", {"spr_gato","spr_gato_sleep","spr_gato_step","spr_gato_defeat","spr_gato_happy","spr_gato_attack"},
   {{"spr_gato_attack",3,1},{"spr_gato_c",9,3},{"spr_angewo",11,4},{"spr_magnadra",14,5},{"",0,0}},4,
   {{"spr_neferti",7,3,7},{"",0,0,-1},{"",0,0,-1}},1,{7,0,0},1},
  {"Wormmon", {"spr_worm","spr_worm_sleep","spr_worm_step","spr_worm_defeat","spr_worm_happy","spr_worm_attack"},
   {{"spr_worm_attack",3,1},{"spr_sting",7,3},{"spr_dinobe",11,4},{"spr_grankuwaga",14,5},{"",0,0}},4,
   {{"spr_puchiemon",5,3,8},{"",0,0,-1},{"",0,0,-1}},1,{8,0,0},1},
  {"Agumon", {"spr_agu","spr_agu_sleep","spr_agu_step","spr_agu_defeat","spr_agu_happy","spr_agu_attack"},
   {{"spr_agu_attack",3,1},{"spr_grey",8,3},{"spr_metalgrey",11,4},{"spr_wargrey",14,5},{"spr_omni",15,6}},5,
   {{"",0,0,-1},{"",0,0,-1},{"",0,0,-1}},0,{-1,-1,-1},0},
  {"Gabumon", {"spr_gabu","spr_gabu_sleep","spr_gabu_step","spr_gabu_defeat","spr_gabu_happy","spr_gabu_attack"},
   {{"spr_gabu_attack",3,1},{"spr_garuru",7,3},{"spr_weregaruru",11,4},{"spr_metalgaruru",14,5},{"spr_omni",15,6}},5,
   {{"",0,0,-1},{"",0,0,-1},{"",0,0,-1}},0,{-1,-1,-1},0},
  {"Biyomon", {"spr_biyo","spr_biyo_sleep","spr_biyo_step","spr_biyo_defeat","spr_biyo_happy","spr_biyo_attack"},
   {{"spr_biyo_attack",3,1},{"spr_birdra",8,3},{"spr_garuda",11,4},{"",0,0},{"",0,0}},3,
   {{"",0,0,-1},{"",0,0,-1},{"",0,0,-1}},0,{-1,-1,-1},0},
  {"Palmon", {"spr_pal","spr_pal_sleep","spr_pal_step","spr_pal_defeat","spr_pal_happy","spr_pal_attack"},
   {{"spr_pal_attack",3,1},{"spr_toge",8,3},{"spr_lily",11,4},{"",0,0},{"",0,0}},3,
   {{"",0,0,-1},{"",0,0,-1},{"",0,0,-1}},0,{-1,-1,-1},0},
  {"Tentomon", {"spr_tento","spr_tento_sleep","spr_tento_step","spr_tento_defeat","spr_tento_happy","spr_tento_attack"},
   {{"spr_tento_attack",3,1},{"spr_kabuteri",8,3},{"spr_megakabuteri",11,4},{"",0,0},{"",0,0}},3,
   {{"",0,0,-1},{"",0,0,-1},{"",0,0,-1}},0,{-1,-1,-1},0},
  {"Gomamon", {"spr_goma","spr_goma_sleep","spr_goma_step","spr_goma_defeat","spr_goma_happy","spr_goma_attack"},
   {{"spr_goma_attack",3,1},{"spr_ikaku",8,3},{"spr_zudo",11,4},{"",0,0},{"",0,0}},3,
   {{"",0,0,-1},{"",0,0,-1},{"",0,0,-1}},0,{-1,-1,-1},0},
  {"Terriermon", {"spr_terrier","spr_terrier_sleep","spr_terrier_step","spr_terrier_defeat","spr_terrier_happy","spr_terrier_attack"},
   {{"spr_terrier_attack",3,1},{"spr_gargo",9,3},{"",0,0},{"",0,0},{"",0,0}},2,
   {{"spr_rapid_gold",14,5,10},{"",0,0,-1},{"",0,0,-1}},1,{10,0,0},1},
};
const char* const d3Enemies[59] = {"spr_revolmon","spr_toyagumon_v2","spr_kuwagamon","spr_gorillamon","spr_minotaurmon","spr_meramon","spr_tankmon","spr_kokuwamon","spr_thundermon","spr_woodmon","spr_deltamon_v2","spr_gizamon","spr_yunimon_v2","spr_gokimon","spr_megadramon_v2","spr_vegimon_v2","spr_mushmon","spr_dokugumon_v2","spr_jyureimon","spr_kunemon","spr_okuwamon","spr_ninjamon","spr_snimon_v2","spr_coelmon","spr_ganimon","spr_gesomon","spr_marinedevimon","spr_mammon","spr_metalgrey","spr_ghoulmon","spr_weregaruru","spr_daemon","spr_garuda","spr_eaglemon","spr_lily","spr_metaltyrannomon","spr_megakabuteri","spr_kimeramon","spr_zudo","spr_ebemon_v2","spr_wendimon","spr_andiramon","spr_cherubimon_vice","spr_arukerimon","spr_mummymon","spr_blackwargreymon_v2","spr_kuramon","spr_tsumemon","spr_keramon","spr_chrysalimon","spr_infermon","spr_diaboromon","spr_guardromon","spr_paildra","spr_magnaange","spr_angewo","spr_shakkou","spr_dinobe","spr_silphy"};
const uint8_t d3EnemyHpTab[59]  = {4,3,3,7,11,8,5,3,10,8,6,2,3,7,8,5,2,3,7,3,5,5,5,3,3,11,8,6,11,12,11,8,11,10,11,10,11,8,11,12,8,12,14,10,14,12,3,5,7,12,14,15,9,11,11,11,11,11};
const uint8_t d3EnemyAtkTab[59] = {2,1,2,3,3,4,2,1,3,3,4,1,2,3,4,1,1,4,4,1,1,2,3,2,1,3,4,4,4,4,4,5,4,4,4,4,4,5,4,4,4,4,5,5,4,5,1,2,3,4,5,6,2,4,4,4,4,4};
const uint8_t d3MapPos[8][5][2] = {  // start, area1..4
  {{9,11},{14,5},{20,7},{21,12},{23,4}}, {{22,12},{19,5},{15,10},{8,9},{14,5}},
  {{11,6},{9,10},{15,6},{21,5},{21,9}},  {{9,9},{10,4},{16,10},{22,3},{24,9}},
  {{11,11},{10,7},{15,4},{19,10},{23,5}},{{24,10},{23,14},{16,7},{21,1},{8,6}},
  {{15,12},{9,8},{15,7},{21,8},{18,3}},  {{25,7},{18,2},{18,7},{18,12},{10,7}},
};
const uint8_t d3EncPool[7][8] = {  // random encounter pools (last row has 7)
  {0,1,2,3,4,5,255,255},{6,7,2,8,9,10,255,255},{8,11,0,12,13,14,255,255},
  {15,16,6,9,17,18,255,255},{19,15,17,21,22,20,255,255},{3,23,24,25,21,26,255,255},
  {20,21,4,22,12,27,3,3},
};
const uint8_t d3EncPoolLen[7] = {6,6,6,6,6,6,8};
const uint8_t d3BossPair[7][2] = {{28,29},{30,31},{32,33},{34,35},{36,37},{38,39},{40,40}};
const uint8_t d3Miniboss2nd[6] = {53,54,55,56,57,58};  // cicle>0 reskins 28,30,32,34,36,38
// rescue target per map value (cicle even / odd)
const uint8_t d3SaveId[2][7] = {{6,7,8,9,10,11,12},{0,3,4,2,5,1,12}};
// zone types: 0=tower 1=event 2=miniboss 3=boss
const char d3ZoneTypeName[4] = {'T','E','M','B'};

// ---- persistent state (spec section 2) ----
struct D3Save {
  uint8_t version;
  int32_t distance, steps, dpower, battles, wins;
  int8_t cur, evoLevel, helper; bool defeat, boost, towerGone;
  uint8_t cicle;
  uint8_t map, area; uint8_t areaStatus[4];
  uint8_t px, py;                 // map grid position
  bool unlocked[13], party[13], eggs[11];
  uint8_t mapOrder[8];
  uint8_t zoneType[8][4], zoneEnemy[8][4];
  bool start;
};
D3Save d3;
D3Save d3LastSave; bool d3HaveSave = false;
bool d3BattleStart = false, d3EventStart = false, d3LastWasBattle = false;

void d3GenMaps();
void d3Defaults() {
  d3 = D3Save{}; d3.version = 1; d3.helper = -4; d3.start = true;
  d3.px = 10; d3.py = 10;
  for (int i = 0; i < 4; i++) d3.areaStatus[i] = (i == 3) ? 0 : 1;
  d3GenMaps();  // fresh random map order + zone structure
}
void d3GenMaps() {  // map_generator_d3_v2 parity
  d3.mapOrder[3] = 6; d3.mapOrder[7] = 7;
  uint8_t pool[6] = {0,1,2,4,5,6};
  for (int i = 5; i > 0; i--) { int j = random(i + 1); uint8_t t = pool[i]; pool[i] = pool[j]; pool[j] = t; }
  for (int i = 0, k = 0; i < 8; i++) if (i != 3 && i != 7) d3.mapOrder[i] = pool[k++];
  for (int m = 0; m < 8; m++) {
    uint8_t types[3] = {0, 1, 2};  // tower, event, miniboss shuffled into zones 0..2
    for (int i = 2; i > 0; i--) { int j = random(i + 1); uint8_t t = types[i]; types[i] = types[j]; types[j] = t; }
    for (int z = 0; z < 3; z++) {
      d3.zoneType[m][z] = types[z];
      if (m == 7) { d3.zoneType[m][z] = 2; d3.zoneEnemy[m][z] = 43 + z; }
      else if (types[z] == 2) d3.zoneEnemy[m][z] = d3BossPair[d3.mapOrder[m]][0];
    }
    d3.zoneType[m][3] = 3;
    d3.zoneEnemy[m][3] = (m == 7) ? 46 : d3BossPair[d3.mapOrder[m]][1];
  }
}
bool d3SaveValid(const D3Save& v) {
  if (v.version != 1 || v.cur < 0 || v.cur > 12 || v.map > 7 || v.area > 3) return false;
  if (v.distance < 0 || v.distance > 9999999 || v.steps < 0 || v.steps > 9999999) return false;
  if (v.dpower < 0 || v.dpower > 99) return false;
  for (int i = 0; i < 8; i++) for (int z = 0; z < 4; z++)
    if (v.zoneType[i][z] > 3 || v.zoneEnemy[i][z] > 58) return false;
  return true;
}
void d3Load() {
  d3Defaults();
  Preferences p;
  if (p.begin("d3-save", true)) {
    D3Save v{};
    size_t n = p.getBytesLength("v1");
    if (n == sizeof(v)) { p.getBytes("v1", &v, sizeof(v)); if (d3SaveValid(v)) d3 = v; }
    p.end();
  }
  d3LastSave = d3; d3HaveSave = true;
}
void d3SaveNow() {
  if (!d3HaveSave || !memcmp(&d3, &d3LastSave, sizeof(d3))) return;
  Preferences p;
  if (p.begin("d3-save", false)) { p.putBytes("v1", &d3, sizeof(d3)); p.end(); }
  d3LastSave = d3;
}

// ---- runtime ----
enum D3State { D3_BOOT, D3_WALK, D3_MENU, D3_STATS, D3_GALLERY, D3_EVOSEL, D3_EVOCHAR, D3_EVOEGG, D3_EVOSTATS, D3_EGGGAL, D3_MAP, D3_MAPDIST, D3_SWAPMAP, D3_SOON,
  D3_BATTLE, D3_BSTART, D3_BMENU, D3_EGGSMENU, D3_EVOMENU, D3_READYGO, D3_FIGHT, D3_TOWER,
  D3_EVCHAMP, D3_EVEGG, D3_EVULT, D3_EVULT2, D3_EVMEGA, D3_EVSM1, D3_EVSM2,
  D3_BSWAP, D3_EVOENEMY, D3_EVOBATTLE, D3_FINB, D3_FIND, D3_FINE, D3_FINWT, D3_FINLT,
  D3_TSTART, D3_TDEST,
  D3_EVENT, D3_EGGEVENT, D3_EVENTEND, D3_EVSTART, D3_EVRECOVER, D3_EVRUN, D3_EVVILLAGE, D3_EVFRIEND,
  D3_EVBIGVIL, D3_BONUS, D3_FRIENDFIGHT, D3_EGGMASH,
  D3_GAMEMENU, D3_BLOCK, D3_EGGGAME, D3_SCORE,
  D3_SWAPFINAL, D3_UNLOCKFA, D3_ENDMAP, D3_ENDMAPT, D3_SAVECHAR, D3_SAVETERRIER,
  D3_ENDGAME, D3_STARTTERRIER };
D3State d3St = D3_BOOT;
const char* const d3StateNames[63] = {"BOOT","WALK","MENU","STATS","GALLERY","EVOSEL","EVOCHAR","EVOEGG","EVOSTATS","EGGGAL","MAP","MAPDIST","SWAPMAP","SOON",
  "BATTLE","BSTART","BMENU","EGGSMENU","EVOMENU","READYGO","FIGHT","TOWER",
  "EVCHAMP","EVEGG","EVULT","EVULT2","EVMEGA","EVSM1","EVSM2",
  "BSWAP","EVOENEMY","EVOBATTLE","FINB","FIND","FINE","FINWT","FINLT","TSTART","TDEST",
  "EVENT","EGGEVENT","EVENTEND","EVSTART","EVRECOVER","EVRUN","EVVILLAGE","EVFRIEND",
  "EVBIGVIL","BONUS","FRIENDFIGHT","EGGMASH",
  "GAMEMENU","BLOCK","EGGGAME","SCORE",
  "SWAPFINAL","UNLOCKFA","ENDMAP","ENDMAPT","SAVECHAR","SAVETERRIER",
  "ENDGAME","STARTTERRIER"};
int d3StFrame = 0;
uint32_t d3Frames = 0;
// boot sub-state (obj_start_d3_v2): phase 0..7
int d3BootPhase = 0, d3BootTimer = 30, d3BootAnim = 0, d3BootSel = 0, d3BootPosX = 32;
bool d3BootShow = false;
// walk
int d3StepAnim = 0;
bool d3Autorun = false; uint32_t d3AutoT = 0, d3NextSave = 0;
bool d3WalkHappy = false, d3WalkSad = false, d3WalkMedical = false;
int d3AfterT = 0, d3WalkAnimT = 30; bool d3WalkAnim = false;
// menus
int d3MenuIdx = 0, d3StatsPage = 0, d3GalCur = 0, d3EvoSelIdx = 0, d3EvoCharIdx = 0;
int d3EvoEggIdx = 0, d3EggGalIdx = 0, d3MapCur = 0, d3MapDistArea = 0; int32_t d3MapDistVal = 0;
bool d3MapBlink = false;
int d3EvoStatsHp = 0, d3EvoStatsAtk = 0;  // filled by the evo browsers
// swap-map cutscene (obj_swap_map_d3_v2): counter 0..143, 6f/step base
int d3SmCtr = 0, d3SmTimer = 6, d3SmPos = 0;
// shake detection (shared params with dv1)
float d3Sens = 0.5f;
float d3PrevAcc[3] = {0, 0, 0};
int d3ShakeCd = 0;
bool d3ImuOk = false;
int d3IdleDiv = 30, d3StepDiv = 30;  // 2 Hz idle / 2 Hz step (4 Hz read as scurrying)
bool d3Pause = false;
// battle chain runtime (not saved)
int8_t d3EnemyId = 0; bool d3Enemy24 = false;
int d3EnemyHp = 3, d3MineHp = 3, d3MineAtk = 1, d3EnemyAtk = 1;
int d3CurEvo = 0, d3CurArmor = 0;                 // current_evo / current_armor (1-based)
bool d3PartySnap[13] = {}, d3EggsSnap[11] = {}, d3SwapUsed = false;
bool d3IsTower = false, d3TowerDefeat = false; int d3TowerTurns = 0;
bool d3IsHappyB = false;                           // game_progress.is_happy
// alert (obj_battle_d3_v2)
int d3AlertCancels = 0; bool d3AlertAnim = true, d3AlertAnim2 = true;
// battle start (obj_battle_start_d3_v2)
int d3BsX = 0, d3BsY = 0, d3BsImg = 0, d3BsStage = 0, d3BsTimer = 0, d3BsCounter = 0;
bool d3BsAnim = true; const char* d3BossEvoSpr = nullptr;  // spr_enemy_evo display
// menus
int d3BMenuIdx = 0, d3EggsMenuIdx = 0, d3EvoMenuIdx = 1; bool d3EvoConfirm = false;
int d3EvoMenuA0 = -1, d3EvoMenuA1 = -1;
// ready-go
int d3Energy = 0, d3ReadyImg = 0, d3ReadyA = 180;
// fight (obj_battle_fight_d3_v2)
int d3FTurn = 0, d3FTurns = 0, d3FPos = 0, d3FHitCtr = 0;
int d3FA0 = 60, d3FA1 = -1, d3FA2 = -1, d3FA3 = -1;
bool d3FAnim = false, d3FMineStop = false, d3FEnemyStop = false, d3FCont = false;
bool d3FHidden = false, d3FHit = false;
int d3FEneEnergy = 0;
const bool d3AtkPow[10][4] = {
  {false,false,false,true},{false,true,false,false},{false,false,true,true},{true,false,false,true},
  {false,true,false,true},{false,true,true,false},{true,false,true,false},{true,false,true,true},
  {true,true,false,true},{true,true,true,true}};
// generic evolution-cutscene counter (animacion) + swap + finish
int d3EvCtr = 0, d3EvA = 12, d3EvPos = 0; bool d3EvShow = false;
int d3SwIdx = 0, d3SwTimer = 0, d3SwAnimT = 30, d3SwA0 = 30, d3SwA1 = -1, d3SwSprite = 0;
bool d3SwAnim = true, d3SwLocked = false;
int d3FinX = 32, d3FinCtr = 0, d3FinA = 30;
bool d3FinEggBreak = false; int8_t d3FinEggIdx = 0;
// events (obj_event family)
int d3Ev2Ctr = 0, d3Ev2A = 30; bool d3Ev2Show = true;
int d3EvCancels = 0;                  // shared C-counter for the alert screens
int8_t d3EvChar = -1;                 // recover join target / village helper
int d3EvWindow = -1;                  // -1 none, else frames left in a mash window
int d3EvBranch = 0;                   // run-event penalty branch (0 dpower / 1 stolen)
int d3EvPress = 0;                    // mash counter (run / egg events)
int8_t d3EvFriendId = 0;              // 0 andromon / 1 saberleomon
// start_event ready-set-go
int d3RsgPos = 8, d3RsgMenu = 0, d3RsgEnergy = 0, d3RsgA = -1, d3RsgImg = 0;
bool d3RsgActive = false;
// minigames (obj_block_game / obj_egg_game / obj_calculate_score)
int d3BlRow[2] = {0, 0}, d3BlOff[2] = {0, 0}, d3BlSel = 0, d3BlScore = 0;
int d3BlA0 = -1, d3BlA1 = -1, d3BlProjX = -1, d3BlProjPiece = 0;
bool d3BlStarted = false, d3BlFlash = false;
int d3BlFlashT = 0, d3BlRowSel = 0;
int8_t d3EgSeq[5] = {-1,-1,-1,-1,-1}, d3EgPick[5] = {-1,-1,-1,-1,-1};
int d3EgN = 3, d3EgCtr = 0, d3EgA = -1, d3EgSel = 0, d3EgIdx = 0, d3EgScore = 0, d3EgPhase = 0;
bool d3EgPrep = false;
int d3ScMenu = 0, d3ScA = 180, d3ScVal = 0, d3ScFrom = 0;  // score screens

// ---- LCD drawing ----
void d3Bit(const D3Sprite* s, int x, int y, int frame = 0, bool flip = false) {
  if (!s) return;
  int f = frame % s->frames, stride = (s->w + 7) / 8;
  for (int yy = 0; yy < s->h; yy++) for (int xx = 0; xx < s->w; xx++) {
    int sx = flip ? s->w - 1 - xx : xx;
    if (s->bits[f * stride * s->h + yy * stride + sx / 8] & (0x80 >> (sx % 8))) pixel(x + xx, y + yy, ink);
  }
}
void d3Spr(const char* name, int x, int y, int frame = 0, bool flip = false) { d3Bit(d3Find(name), x, y, frame, flip); }
void d3Num(int32_t v, int rightX, int y) {
  const D3Sprite* n = d3Find("spr_numbers");
  if (v < 0) v = 0;
  char buf[11]; snprintf(buf, sizeof(buf), "%ld", (long)v);
  int len = strlen(buf);
  for (int i = 0; i < len; i++) d3Bit(n, rightX - (len - 1 - i) * 5, y, buf[i] - '0');
}
void d3Pose(int ch, int pose, int x, int y, int frame = 0, bool flip = false) {
  const char* name = d3Partners[ch].pose[pose];
  if (pose == 1 && ch == 12) name = d3Partners[12].pose[0];  // no sleep art for Terriermon
  d3Spr(name, x, y, frame, flip);
}
int d3Idle() { return (d3Frames / d3IdleDiv) % 2; }
int d3Anim2() { return (d3Frames / d3StepDiv) % 2; }

// ---- transitions ----
void d3Go(D3State s) {
  d3St = s; d3StFrame = 0;
  if (s == D3_WALK) { d3NextSave = d3Frames + 60; d3WalkHappy = d3WalkSad = false; d3WalkAnim = false; d3WalkAnimT = 30; }
  if (s == D3_MAP) { d3MapCur = d3.area; d3MapBlink = false; }
  if (s == D3_SWAPMAP) { d3SmCtr = 0; d3SmTimer = 6; d3SmPos = 0; d3.evoLevel = 0; }
  if (s == D3_BATTLE) {  // obj_battle Create
    playSound("d3event");
    d3AlertAnim = true; d3AlertAnim2 = true; d3AlertCancels = 0;
    d3TowerDefeat = false;
  }
  if (s == D3_BSTART) {  // obj_battle_start Create
    const uint8_t* pool = d3EncPool[d3.map];
    int len = d3EncPoolLen[d3.map];
    d3EnemyId = pool[random(d3.towerGone ? len : len - 1)];
    d3CurEvo = 0; d3CurArmor = 0; d3SwapUsed = false;
    d3BossEvoSpr = nullptr; d3IsTower = false;
    const D3Partner& p = d3Partners[d3.cur];
    d3MineHp = (d3.boost) ? 4 : p.evo[0].hp;
    d3IsHappyB = false;
    memcpy(d3PartySnap, d3.party, sizeof(d3PartySnap));
    memcpy(d3EggsSnap, d3.eggs, sizeof(d3EggsSnap));
    uint8_t zone = d3.zoneType[d3.map][d3.area];
    if (d3.distance == 0) {
      if (zone == 2) {  // miniboss: fixed id, 2nd-cycle reskin, boss display sprite
        int8_t eid = d3.zoneEnemy[d3.map][d3.area];
        if (d3.cicle > 0) for (int i = 0; i < 6; i++) if (eid == (int8_t)(28 + i * 2)) eid = d3Miniboss2nd[i];
        d3EnemyId = eid;
        if (d3.map != 7) d3BossEvoSpr = d3Enemies[d3.zoneEnemy[d3.map][3]];
        if (d3.areaStatus[d3.area] == 2) { d3.areaStatus[3] = 1; d3SaveNow(); d3Go(D3_MAP); return; }  // cleared: unlock final zone
      } else if (zone == 3) {
        d3EnemyId = d3.zoneEnemy[d3.map][3];
        if (d3.map != 7) d3BossEvoSpr = nullptr;
      } else if (zone == 0) {  // dark tower
        if (d3.towerGone) { d3Go(D3_TDEST); return; }
        if (!d3TowerDefeat) {
          d3EnemyHp = 10; d3TowerTurns = 3; d3IsTower = true;
          d3Go(D3_TSTART); return;
        }
        d3EnemyHp = 9; d3EnemyId = 52;  // Guardromon after the tower falls
      }
    }
    d3EnemyHp = d3EnemyHpTab[d3EnemyId];
    d3EnemyAtk = d3EnemyAtkTab[d3EnemyId];
    d3Enemy24 = false;
    { const D3Sprite* es = d3Find(d3Enemies[d3EnemyId]); if (es && es->w > 16) d3Enemy24 = true; }
    d3BsStage = 0; d3BsImg = 0; d3BsTimer = 0; d3BsCounter = 0; d3BsAnim = true;
    if (d3Enemy24) { d3BsX = -16; d3BsY = -8; }
    else { d3BsX = 0; d3BsY = 0; playSound("d3enc"); d3BsStage = 10; d3BsTimer = 5; }
  }
  if (s == D3_BMENU) {  // obj_battle_menu Create (incl. forced evolutions)
    d3BMenuIdx = 0;
    // forced story evolutions (free, destroy-then-continue in GML)
    if (d3.evoLevel == 2 && (d3EnemyId == 43 || d3EnemyId == 44 || d3EnemyId == 45) && d3.cur <= 7) {
      d3CurEvo = 3; d3MineHp = d3Partners[d3.cur].evo[3].hp;
      d3Go(D3_EVMEGA); return;
    }
    if (d3.evoLevel == 3 && d3EnemyId == 51) {
      d3CurEvo = 4; d3MineHp = d3Partners[d3.cur].evo[4].hp;
      d3Go(d3.cur == 0 ? D3_EVSM1 : D3_EVSM2); return;
    }
    if (d3EnemyId == 43 || d3EnemyId == 44 || d3EnemyId == 45) d3.evoLevel = 3;
    else if (d3EnemyId == 51) d3.evoLevel = 4;
  }
  if (s == D3_EGGSMENU) { d3EggsMenuIdx = 0; for (int i = 0; i < 3; i++) { int8_t e = d3Partners[d3.cur].eggs[i]; if (e >= 0 && d3EggsSnap[e]) { d3EggsMenuIdx = i; break; } } }
  if (s == D3_EVOMENU) {  // obj_battle_menu_evo Create
    const D3Partner& p = d3Partners[d3.cur];
    int maxE = p.evoCount;
    if (d3.cur <= 5 && !d3PartySnap[5 - d3.cur]) maxE = 2;  // DNA partner missing: cap tiers
    int minA = d3CurEvo >= 1 ? d3CurEvo + 1 : 1;
    int maxA = std::min((int)d3.evoLevel, maxE - 1);
    if (minA > maxA) minA = maxA;
    d3EvoMenuIdx = minA; d3EvoConfirm = false; d3EvoMenuA0 = -1; d3EvoMenuA1 = -1;
  }
  if (s == D3_READYGO) { d3Energy = 0; d3ReadyImg = 0; d3ReadyA = 180; playSound("dv1ready"); }
  if (s == D3_FIGHT) {  // obj_battle_fight Create
    d3FEneEnergy = random(10);
    d3FTurn = 0; d3FTurns = 0; d3FPos = 0; d3FHitCtr = 0;
    d3FA0 = 60; d3FA1 = -1; d3FA2 = -1; d3FA3 = -1;
    d3FAnim = false; d3FMineStop = d3FEnemyStop = d3FCont = d3FHidden = d3FHit = false;
    const D3Partner& p = d3Partners[d3.cur];
    d3MineAtk = p.evo[d3CurEvo].atk;
    if (d3CurArmor != 0) {
      const D3Armor& a = p.armor[d3CurArmor - 1];
      d3MineAtk = a.atk;
      if (a.egg != 9 && a.egg != 10) {          // stat-fluctuating digimentals
        if (random(101) < 10) d3MineAtk += 1;
        else if (random(101) < 10) d3MineAtk -= 1;
      }
    } else if (d3CurEvo == 0 && d3.boost) d3MineAtk = 2;
    d3EnemyAtk = d3EnemyAtkTab[d3EnemyId];
    d3SwapUsed = false;
  }
  if (s == D3_TOWER) { d3EvCtr = 0; d3EvA = 30; d3EvPos = 0; }
  if (s == D3_EVCHAMP || s == D3_EVEGG || s == D3_EVULT || s == D3_EVULT2 ||
      s == D3_EVMEGA || s == D3_EVSM1 || s == D3_EVSM2) {
    d3EvCtr = 0; d3EvA = 12; d3EvPos = 0; d3EvShow = false;
    if (s == D3_EVEGG && d3IsTower) d3TowerTurns--;  // armor evolution costs a tower round
    playSound(s == D3_EVULT || s == D3_EVMEGA ? "d3evol" : "d3evo");
  }
  if (s == D3_BSWAP) {  // obj_battle_swap Create
    d3SwapUsed = true;
    d3PartySnap[d3.cur] = false;
    d3SwIdx = d3.cur;
    for (int i = 0; i < 13; i++) { d3SwIdx = (d3SwIdx + 1) % 13; if (d3PartySnap[d3SwIdx]) break; }
    d3.cur = d3SwIdx;
    d3SwAnim = true; d3SwLocked = false; d3SwTimer = 0; d3SwAnimT = 30; d3SwA0 = 30; d3SwA1 = -1; d3SwSprite = 0;
  }
  if (s == D3_FINB) { d3FinX = 32; d3CurEvo = 0; d3CurArmor = 0; }
  if (s == D3_FIND) { d3FinCtr = 0; d3FinA = 30; }
  if (s == D3_FINE) {  // obj_battle_finish_egg Create
    int8_t eggIdx = -1;
    if (d3CurArmor != 0) eggIdx = d3Partners[d3.cur].armor[d3CurArmor - 1].egg;
    d3FinEggIdx = eggIdx;
    int roll = (eggIdx == 9 || eggIdx == 10) ? 100 : (d3IsHappyB ? 10 : 50);
    d3FinEggBreak = random(100) < roll;
    if (d3FinEggBreak && eggIdx >= 0) { d3.eggs[eggIdx] = false; d3SaveNow(); }
    d3FinCtr = 0; d3FinA = 30;
  }
  if (s == D3_FINWT || s == D3_FINLT) { d3FinCtr = 0; d3FinA = 10; }
  if (s == D3_TSTART || s == D3_TDEST) { d3FinCtr = 0; d3FinA = 30; }
  if (s == D3_EVOENEMY) {
    // chain: 40->41->42->43, 46->47->48->49->50->51
    int8_t id = d3EnemyId;
    if (id == 40) id = 41; else if (id == 41) id = 42; else if (id == 42) id = 43;
    else if (id == 46) id = 47; else if (id == 47) id = 48; else if (id == 48) id = 49;
    else if (id == 49) id = 50; else if (id == 50) id = 51;
    d3EnemyId = id;
    d3EnemyHp = d3EnemyHpTab[id]; d3EnemyAtk = d3EnemyAtkTab[id];
    { const D3Sprite* es = d3Find(d3Enemies[id]); d3Enemy24 = es && es->w > 16; }
    d3FinCtr = 0; d3FinA = 12;
    playSound("d3evoboss");
  }
  if (s == D3_EVOBATTLE) { d3FinCtr = 0; d3FinA = 12; playSound("d3evoboss"); }
  if (s == D3_EVENT || s == D3_EGGEVENT || s == D3_EVENTEND) {  // alerts
    playSound("d3event");
    d3Ev2Show = true; d3Ev2A = 30; d3Ev2Ctr = 0; d3EvCancels = 0;
  }
  if (s == D3_EVSTART) {  // obj_start_event
    d3RsgPos = 8; d3RsgMenu = 0; d3RsgEnergy = random(2) ? 10 : 15; d3RsgActive = false;
    d3RsgA = 6; d3RsgImg = 0;
  }
  if (s == D3_EVRECOVER) {  // pick a random unlocked non-party partner
    int8_t cand[13]; int n = 0;
    for (int i = 0; i < 13; i++) if (d3.unlocked[i] && !d3.party[i]) cand[n++] = i;
    d3EvChar = n ? cand[random(n)] : -1;
    d3Ev2Ctr = 0; d3Ev2A = 6; d3Ev2Show = true;
    if (d3EvChar >= 0) { d3.party[d3EvChar] = true; if (d3EvChar <= 5) d3.eggs[d3Partners[d3EvChar].eggs[0]] = true; d3SaveNow(); }
  }
  if (s == D3_EVRUN) {
    d3EvFriendId = random(3);  // 0 blackwargreymon / 1 arukerimon / 2 mummymon
    d3Ev2Ctr = 0; d3Ev2A = 6; d3EvWindow = -1; d3EvPress = 0;
  }
  if (s == D3_EVVILLAGE) {  // first locked egg of 0..7 + helper by map order
    d3EvChar = -1;
    for (int i = 0; i < 8; i++) if (!d3.eggs[i]) { d3EvChar = i; break; }
    if (d3EvChar < 0) d3EvChar = random(9);
    d3.eggs[d3EvChar] = true;
    int hv[7] = {0,1,2,3,4,5,6};
    d3EvFriendId = hv[d3.mapOrder[d3.map] % 7];
    d3Ev2Ctr = 0; d3Ev2A = 30; d3Ev2Show = true; d3SaveNow();
  }
  if (s == D3_EVFRIEND) {
    d3EvFriendId = random(2);
    d3.helper = d3EvFriendId;
    d3Ev2Ctr = 0; d3Ev2A = 6; d3SaveNow();
  }
  if (s == D3_EVBIGVIL) {  // dpower=99, egg up to 11, boost, then the map menu
    d3.dpower = 99;
    int maxEgg = (d3.map < 3 && d3.cicle == 0) ? 8 : 11;
    d3EvChar = -1;
    for (int i = 0; i < maxEgg; i++) if (!d3.eggs[i]) { d3EvChar = i; break; }
    if (d3EvChar < 0) d3EvChar = random(maxEgg);
    d3.eggs[d3EvChar] = true;
    d3.boost = true;
    d3Ev2Ctr = 0; d3Ev2A = 30; d3Ev2Show = true; d3SaveNow();
  }
  if (s == D3_BONUS) { d3Ev2Ctr = 0; d3Ev2A = 60; }
  if (s == D3_FRIENDFIGHT) { d3Ev2Ctr = 0; d3Ev2A = 6; d3.helper = -4; d3SaveNow(); }
  if (s == D3_EGGMASH) {  // random egg 0..8, mash window
    d3EvChar = random(9);
    d3Ev2Ctr = 0; d3Ev2A = 20; d3EvWindow = -1; d3EvPress = 0; d3Ev2Show = true;
  }
  if (s == D3_BLOCK) {
    for (int r = 0; r < 2; r++) { d3BlRow[r] = random(8); d3BlOff[r] = 0; }
    d3BlSel = random(8); d3BlScore = 0; d3BlA0 = 40; d3BlA1 = -1;
    d3BlProjX = -1; d3BlRowSel = 0; d3BlStarted = false; d3BlFlash = false; d3BlFlashT = 0;
  }
  if (s == D3_EGGGAME) {
    d3EgN = 3 + (d3.map >= 3 ? 1 : 0) + (d3.map >= 5 ? 1 : 0);
    for (int i = 0; i < 5; i++) { d3EgSeq[i] = i < d3EgN ? random(10) : -1; d3EgPick[i] = -1; }
    d3EgCtr = 0; d3EgA = -1; d3EgSel = 0; d3EgIdx = 0; d3EgScore = 0; d3EgPhase = 0; d3EgPrep = true;
  }
  if (s == D3_SCORE) { d3ScMenu = 0; d3ScA = 180; playSound("d3happy"); }
  if (s == D3_GAMEMENU) d3MenuIdx = 0;
  if (s == D3_SWAPFINAL) {  // finale map: unlock the other partner half + kuramon
    d3.evoLevel = (d3.cicle == 0) ? 2 : 4;
    for (int i = 0; i < 6; i++) {
      int id = (d3.cicle % 2 == 0) ? 6 + i : i;
      d3.unlocked[id] = true; d3.party[id] = true;
    }
    d3SaveNow();
    d3SmCtr = 0; d3SmTimer = 6; d3SmPos = 0;
  }
  if (s == D3_UNLOCKFA) { d3.areaStatus[3] = 1; d3SaveNow(); d3FinCtr = 0; d3FinA = 30; }
  if (s == D3_ENDMAP) {  // rescue target leaves; jump to the next map
    int sid = d3SaveId[d3.cicle % 2][d3.mapOrder[d3.map]];
    d3.unlocked[sid] = false; d3.party[sid] = false;
    if (d3.cur == sid) { for (int i = 0; i < 13; i++) if (d3.party[i]) { d3.cur = i; break; } }
    d3FinCtr = 0; d3FinA = 6; d3SaveNow();
  }
  if (s == D3_ENDMAPT) { d3FinCtr = 0; d3FinA = 6; }
  if (s == D3_SAVECHAR) {
    int sid = d3SaveId[d3.cicle % 2][d3.mapOrder[d3.map]];
    d3.unlocked[sid] = true; d3.party[sid] = true;
    d3EvChar = sid;
    d3FinCtr = 0; d3FinA = 6; d3SaveNow();
  }
  if (s == D3_SAVETERRIER) { d3FinCtr = 0; d3FinA = 6; }
  if (s == D3_ENDGAME) { d3FinCtr = 0; d3FinA = 12; d3Ev2Show = true; }
  if (s == D3_STARTTERRIER) { d3FinCtr = 0; d3FinA = 6; }
}
void d3GoWalkAfter(bool happy, bool medical = false) {
  d3Go(D3_WALK);
  d3WalkHappy = happy; d3WalkSad = !happy; d3WalkMedical = medical;
  d3AfterT = happy ? 240 : 270;
  playSound(happy ? "d3happyl" : "d3sadl");
}

// ---- step engine (obj_main Keyboard_32 / obj_char Alarm_3 parity) ----
void d3StepAdd() {
  if (d3.defeat || d3BattleStart || d3EventStart) return;
  d3.steps++; if (d3.steps > 999999) d3.steps = 0;
  if (d3.distance > 0) d3.distance--;
  if (d3.steps % 100 == 0 && d3.dpower < 99) d3.dpower++;
  d3StepAnim = 180;
  if (d3.distance == 0) {
    uint8_t t = d3.zoneType[d3.map][d3.area];
    if (d3.map == 7 && d3.areaStatus[d3.area] == 2) d3EventStart = true;      // cleared finale zone
    else if (t == 1) d3EventStart = true;
    else d3BattleStart = true;                                                // tower/miniboss/boss
    d3LastWasBattle = d3BattleStart;
  } else if (d3.steps % 500 == 0) {
    bool battle = random(2) == 0;
    if (!d3LastWasBattle) battle = true;                                      // no two events in a row
    if (battle) d3BattleStart = true; else d3EventStart = true;
    d3LastWasBattle = battle;
  }
}
// Manhattan distance between two map points (spec 3.3)
int32_t d3Manhattan(int ax, int ay, int bx, int by) { return abs(ax - bx) + abs(ay - by); }
int32_t d3ZoneDistance(uint8_t m, uint8_t zone) {
  return (int32_t)d3Manhattan(d3MapPos[m][zone + 1][0], d3MapPos[m][zone + 1][1], d3.px, d3.py) * 500;
}

// ---- per-frame logic ----
void d3EnergyTap() {}  // READY_GO lands with the battle stage

void d3EnergyAdd() {  // obj_ready_go KeyPress_32
  if (d3St != D3_READYGO || d3ReadyImg >= 2) return;
  d3Energy += random(3);          // irandom(2) = 0..2
  if (d3Energy > 9) d3Energy = 5; // overcharge resets (GML: >9 -> 5)
}
void d3SampleImu() {
  if (!d3ImuOk) return;
  M5.Imu.update();
  float ax, ay, az;
  M5.Imu.getAccelData(&ax, &ay, &az);
  float d = fabsf(ax - d3PrevAcc[0]);
  if (fabsf(ay - d3PrevAcc[1]) > d) d = fabsf(ay - d3PrevAcc[1]);
  if (fabsf(az - d3PrevAcc[2]) > d) d = fabsf(az - d3PrevAcc[2]);
  d3PrevAcc[0] = ax; d3PrevAcc[1] = ay; d3PrevAcc[2] = az;
  if (d3ShakeCd > 0) d3ShakeCd--;
  if (d > d3Sens && d3ShakeCd == 0) {
    d3ShakeCd = 5;
    if (d3St == D3_WALK) { d3StepAdd(); Serial.printf("D3 SHAKE delta=%.2f steps=%ld\n", d, (long)d3.steps); }
    else if (d3St == D3_READYGO) d3EnergyAdd();
  }
}
int8_t d3PrevEnemyId() {  // reverse of the evolution chains (display only)
  int8_t id = d3EnemyId;
  if (id == 41 || id == 42 || id == 43) return id - 1;
  if (id >= 47 && id <= 51) return id - 1;
  return id;
}
void d3ZoneArrive() {  // obj_char Alarm_2: area cleared at distance 0 -> dispatch by zone type
  d3.areaStatus[d3.area] = 2;
  uint8_t zone = d3.zoneType[d3.map][d3.area];
  if (zone == 0) {  // tower: evolution tier up + tower flag + map menu
    d3.towerGone = true;
    d3.evoLevel = (d3.cicle == 0) ? 2 : 4;
    d3SaveNow();
    d3Go(D3_MAP);
    return;
  }
  if (zone == 2) {  // miniboss: rescue cutscene (map 6 saves Terriermon)
    d3SaveNow();
    d3Go(d3.mapOrder[d3.map] == 6 ? D3_SAVETERRIER : D3_SAVECHAR);
    return;
  }
  if (zone == 3) {  // boss: farewell + next map (map 7: the ending)
    d3SaveNow();
    if (d3.map >= 7) { d3Go(D3_ENDGAME); return; }
    d3Go(d3.mapOrder[d3.map] == 6 ? D3_ENDMAPT : D3_ENDMAP);
    return;
  }
  // event zone (map 7 with all three zones cleared): unlock the final area
  if (d3.map == 7 && d3.areaStatus[0] == 2 && d3.areaStatus[1] == 2 && d3.areaStatus[2] == 2) {
    d3SaveNow();
    d3Go(D3_UNLOCKFA);
    return;
  }
  d3SaveNow();
  d3Go(D3_MAP);  // event zone fallback: open the map
}
void d3RsgNext() {  // obj_start_event Alarm_1: pick one of the four events
  bool more = false;
  for (int i = 0; i < 13; i++) if (d3.unlocked[i] && !d3.party[i]) more = true;
  int partyN = 0;
  for (int i = 0; i < 13; i++) if (d3.party[i]) partyN++;
  int mapVal = d3.mapOrder[d3.map];
  for (int tries = 0; tries < 8; tries++) {
    int r = random(4);
    if (r == 0 && more) { d3Go(D3_EVRECOVER); return; }
    if (r == 1 && partyN > 2 && mapVal != 7) { d3Go(D3_EVRUN); return; }
    if (r == 2) { d3Go(D3_EVVILLAGE); return; }
    if (r == 3) { d3Go(D3_EVFRIEND); return; }
  }
  d3Go(D3_EVVILLAGE);
}
void d3NextMap() {  // shared by end_map / end_map_terrier (counter 188/97)
  d3.map++; d3.area = 0; d3.towerGone = false; d3.boost = false;
  for (int i = 0; i < 4; i++) d3.areaStatus[i] = (i == 3) ? 0 : 1;
  d3.px = d3MapPos[d3.map][0][0]; d3.py = d3MapPos[d3.map][0][1];
  d3.distance = d3ZoneDistance(d3.map, 0);
  d3SaveNow();
  if (d3.map >= 7) d3Go(D3_SWAPFINAL);
  else d3Go(D3_SWAPMAP);
}
bool d3MinibossStory() {  // outer-map miniboss gets the partner story cutscene
  return d3.distance == 0 && d3.zoneType[d3.map][d3.area] == 2 && !(d3.map == 6 || d3.map == 7);
}
void d3FAlarm1() {  // obj_battle_fight Alarm_1 (projectiles); -1 = disarmed
  d3FA1 = -1;
  bool mineAtk = d3AtkPow[d3Energy][d3FTurns % 4];
  bool eneAtk = d3AtkPow[d3FEneEnergy][d3FTurns % 4];
  if (d3FPos == 0 && (mineAtk || eneAtk)) playSound("d3col");
  if (d3FCont) {
    d3FPos++; d3FCont = false; d3FHidden = true; d3FA1 = 6;
    return;
  }
  if (d3FPos == 8) {
    if (mineAtk && eneAtk) {
      if (d3MineAtk > d3EnemyAtk) { d3FEnemyStop = true; d3FCont = true; d3FA1 = 6; }
      else if (d3MineAtk < d3EnemyAtk) { d3FMineStop = true; d3FCont = true; d3FA1 = 6; }
      else { d3FEnemyStop = d3FMineStop = true; d3FCont = true; d3FA0 = 40; d3FA2 = 12; }
    } else if (!mineAtk && !eneAtk) {
      d3FA2 = 24; d3FA0 = 24;
    } else {
      d3FA1 = 6; d3FPos++;
    }
    return;
  }
  if (d3FPos == 9) { d3FA1 = 6; d3FHidden = true; d3FPos++; return; }
  if (d3FPos <= 23) { d3FA1 = 6; d3FPos++; return; }
  // pos_x > 23: resolution
  if (mineAtk && eneAtk && d3MineAtk != d3EnemyAtk) {
    d3FTurn = (d3MineAtk > d3EnemyAtk) ? 4 : 3;
    d3FA3 = 30; d3FTurns++;
  } else if (mineAtk && eneAtk) {
    d3FA0 = 6; d3FTurns++;  // equal attacks: burn the turn (GML would deadlock here)
  } else if (eneAtk) { d3FTurn = 3; d3FA3 = 30; d3FTurns++; }
  else if (mineAtk) { d3FTurn = 4; d3FA3 = 30; d3FTurns++; }
  else { d3FA0 = 6; d3FTurns++; }
}
void d3TowerTick() {  // obj_battle_tower Alarm_0 machine (abridged: volleys -> damage -> verdict)
  int volleys = (d3Energy >= 8) ? 3 : (d3Energy >= 5) ? 2 : 1;
  d3FinCtr++;
  int c = d3FinCtr;
  if (c <= volleys * 6) {  // each volley: wave flight + hit
    if (c % 6 == 1) playSound("d3col");
    if (c % 6 == 0) {
      d3EnemyHp = std::max(0, d3EnemyHp - (d3CurArmor != 0 ? 2 : 1));
      playSound("d3hit");
    }
    d3FinA = 12;
    return;
  }
  if (c == volleys * 6 + 1) { d3FinA = 60; return; }
  // verdict
  d3TowerTurns--;
  if (d3EnemyHp == 0) { d3Go(D3_FINWT); return; }
  if (d3TowerTurns == 0) { d3Go(D3_FINLT); return; }
  d3Go(D3_BMENU);  // next siege round from the menu
}
void d3EvoAnimTick() {  // shared evolution cutscene clock (phase layout per form)
  D3State st = d3St;
  const D3Partner& p = d3Partners[d3.cur];
  int total;
  switch (st) {
    case D3_EVCHAMP: total = 73; break;
    case D3_EVEGG: total = 68; break;
    case D3_EVULT: total = 13; break;
    case D3_EVULT2: total = 119; break;
    case D3_EVMEGA: total = 145; break;
    case D3_EVSM1: total = 115; break;
    default: total = 114; break;
  }
  d3EvCtr++;
  int c = d3EvCtr;
  // per-phase cadence (approximate GML segment lengths)
  if (st == D3_EVULT) d3EvA = (c < 2) ? 12 : 30;
  else if (st == D3_EVCHAMP) d3EvA = (c < 12) ? 18 : (c < 27) ? 16 : (c < 65) ? 6 : (c < 72) ? 12 : 24;
  else if (st == D3_EVEGG) d3EvA = (c < 12) ? 18 : (c < 29) ? 30 : (c < 53) ? 6 : 24;
  else if (st == D3_EVULT2) d3EvA = (c < 2) ? 6 : (c < 11) ? 12 : (c < 41) ? 6 : (c < 81) ? 15 : (c < 111) ? 6 : 30;
  else if (st == D3_EVMEGA) d3EvA = (c < 9) ? 12 : (c < 25) ? 6 : (c < 53) ? 6 : (c < 69) ? 12 : (c < 112) ? 15 : 30;
  else d3EvA = (c < 13) ? 12 : (c < 57) ? 6 : 12;
  if (d3EvCtr >= total) {  // land the tier and return to the charge window
    if (st == D3_EVCHAMP) d3CurEvo = 1;
    else if (st == D3_EVULT || st == D3_EVULT2) d3CurEvo = 2;
    else if (st == D3_EVMEGA) d3CurEvo = 3;
    else if (st == D3_EVSM1 || st == D3_EVSM2) d3CurEvo = 4;
    d3SaveNow();
    d3Go(D3_READYGO);
  }
}
void d3Frame() {
  d3SampleImu();
  d3Frames++;
  int f = ++d3StFrame;
  if ((d3BattleStart || d3EventStart) && !d3WalkHappy && !d3WalkSad &&
      (d3St == D3_MENU || d3St == D3_STATS || d3St == D3_GALLERY || d3St == D3_EVOSEL ||
       d3St == D3_EVOCHAR || d3St == D3_EVOEGG || d3St == D3_EVOSTATS || d3St == D3_EGGGAL ||
       d3St == D3_MAP || d3St == D3_MAPDIST || d3St == D3_SOON)) {
    d3Go(D3_WALK);  // GML: menus bounce back to the walk object on an encounter
    return;
  }
  switch (d3St) {
    case D3_BOOT: {
      if (d3BootTimer > 0 && --d3BootTimer == 0) {
        switch (d3BootPhase) {
          case 0: case 1: case 2: case 4:
            d3BootTimer = 10; d3BootAnim++;
            if (d3BootPhase == 0 && d3BootAnim > 8) d3BootAnim = 0;
            if (d3BootPhase == 1 && d3BootAnim >= 2) { d3BootPhase = 2; d3BootAnim = 0; }
            if (d3BootPhase == 2) { d3BootShow = !d3BootShow; if (d3BootAnim > 8) { d3BootPhase = 3; d3BootAnim = 0; } }
            if (d3BootPhase == 4) { d3BootShow = !d3BootShow; if (d3BootAnim > 9) { d3BootPhase = 5; d3BootAnim = 0; } }
            break;
          case 5:
            if (d3BootPosX > 8) { d3BootPosX--; d3BootTimer = (d3BootPosX == 8) ? 0 : 6; }
            if (d3BootPosX == 8 && d3BootTimer == 0) { playSound("d3happyl"); d3BootTimer = 60; d3BootPhase = 6; d3BootAnim = 0; }
            break;
          case 6:
            d3BootTimer = 60; d3BootShow = !d3BootShow; d3BootAnim++;
            if (d3BootAnim == 5) d3BootPhase = 7;
            break;
          case 7:
            d3.start = false; d3SaveNow(); d3Go(D3_SWAPMAP);
            break;
        }
      }
      break;
    }
    case D3_WALK: {
      if (--d3WalkAnimT <= 0) { d3WalkAnimT = 30; d3WalkAnim = !d3WalkAnim; }
      if (d3StepAnim > 0) d3StepAnim--;
      if (d3Autorun && d3Frames >= d3AutoT) { d3AutoT = d3Frames + 1; d3StepAdd(); }  // v2: 1 frame/step
      if ((d3BattleStart || d3EventStart) && !d3WalkHappy && !d3WalkSad) {
        if (d3BattleStart) { d3BattleStart = false; d3Go(D3_BATTLE); break; }
        if (d3EventStart) {
          d3EventStart = false;
          d3Go(d3.distance == 0 ? D3_EVENTEND : (random(101) > 70 ? D3_EGGEVENT : D3_EVENT));
          break;
        }
      }
      if ((d3WalkHappy || d3WalkSad) && d3AfterT > 0 && --d3AfterT == 0) {
        d3.defeat = false;
        bool bonus = false;
        if (d3WalkSad && random(100) < 50) d3.defeat = true;
        if (d3WalkHappy && d3LastWasBattle && d3.distance != 0 && !d3WalkMedical && random(101) < 30) bonus = true;
        bool arrive = d3WalkHappy && d3.distance == 0 && !d3WalkMedical;
        d3WalkHappy = d3WalkSad = false;
        d3SaveNow();
        if (bonus) { d3Go(D3_BONUS); break; }
        if (arrive) { d3ZoneArrive(); break; }
      }
      if (d3Frames >= d3NextSave) { d3SaveNow(); d3NextSave = d3Frames + 60; }
      break;
    }
    case D3_MAP:
      if (f % 30 == 0) d3MapBlink = !d3MapBlink;
      break;
    case D3_SWAPMAP: {  // obj_swap_map_d3_v2 Alarm_0: segment cadence + pos_x
      if (--d3SmTimer <= 0) {
        int c = d3SmCtr++;
        if (c == 0) playSound("d3newmap");
        if (c <= 8) d3SmTimer = 10;
        else if (c <= 15) d3SmTimer = 30;
        else if (c <= 47) { d3SmTimer = 6; d3SmPos--; }          // 16..47: run in ALL the way to x=0
        else if (c == 48) { d3SmTimer = 12; d3SmPos = 0; }       // turn: face right at the far-left edge
        else if (c <= 59) d3SmTimer = 12;                        // 49..59: firing stance
        else if (c <= 76) { d3SmTimer = 6; d3SmPos++; }          // 60..76: its own shot flies LEFT -> RIGHT
        else if (c == 77) { d3SmTimer = 15; d3SmPos = 0; }
        else if (c <= 79) d3SmTimer = 15;                        // 78..79: recoil
        else if (c <= 96) { d3SmTimer = 6; d3SmPos--; }          // 80..96: counterattack RIGHT -> LEFT
        else if (c <= 105) d3SmTimer = 12;
        else if (c == 106) d3SmTimer = 15;
        else if (c == 107) { d3SmTimer = 15; d3SmPos = 0; }
        else if (c <= 116) d3SmTimer = 12;
        else if (c <= 141) { d3SmTimer = 6; d3SmPos--; }         // 117..141 our walk-in
        else if (c == 142) d3SmTimer = 30;
        else { d3Go(D3_MAP); }
      }
      break;
    }
    case D3_BATTLE:  // obj_battle: dual blink clocks
      if (f % 30 == 0) d3AlertAnim = !d3AlertAnim;
      if (f % 10 == 0) d3AlertAnim2 = !d3AlertAnim2;
      break;
    case D3_BSTART: {
      if (f % 5 == 0) d3BsAnim = !d3BsAnim;  // alarm[0] = 5 (enemy blink)
      if (d3BsStage == 0) {  // 24px boss slide-in (alarm[3])
        if (f % 3 == 0 && d3BsX < 0 && ++d3BsX == 0) { d3BsStage = 1; }
        else if (d3BsX == 0 && d3BsStage == 0 && d3BsY < 0 && f % 30 == 0) { d3BsY += 4; if (d3BsY >= 0) { d3BsY = 0; d3BsStage = 2; d3BsTimer = f; playSound("d3enc"); } }
      } else if (d3BsStage == 1) {
        if (f % 30 == 0) { d3BsY += 4; if (d3BsY >= 0) { d3BsY = 0; d3BsStage = 2; d3BsTimer = f; playSound("d3enc"); } }
      } else if (d3BsStage == 2) {  // alarm[4]: blink then menu
        int g = f - d3BsTimer;
        if (g == 60) d3BsImg = 0;
        if (g >= 120) d3Go(d3MinibossStory() ? D3_EVOBATTLE : D3_BMENU);
      } else if (d3BsStage == 10) {  // normal enemy: alarm[2] 60/90/120
        if (f == 60 || f == 90) d3BsImg ^= 1;
        if (f >= 120) d3Go(d3MinibossStory() ? D3_EVOBATTLE : D3_BMENU);
      }
      break;
    }
    case D3_READYGO:  // 2x180f then fight / tower
      if (--d3ReadyA <= 0) {
        if (d3ReadyImg < 2) { d3ReadyImg++; d3ReadyA = 180; }
        else d3Go(d3IsTower ? D3_TOWER : D3_FIGHT);
      }
      break;
    case D3_FIGHT: {
      // Alarm_0: turn-state machine (disarmed = -1)
      if (d3FA0 >= 0 && --d3FA0 < 0) {
        if (d3FTurns < 4) {
          if (d3FTurn == 0 && !d3FAnim) {
            // GML fires alarm[1] here with a stale pos_x > 23, which instantly
            // resolves turns 2-4 with no charge animation (recreation defect).
            // Fixed: the flight is only armed at the turn1->2 transition, so
            // every exchange plays its charge phases like the real device.
            d3FA1 = -1;
            d3FMineStop = d3FEnemyStop = d3FHidden = d3FCont = d3FHit = false; d3FHitCtr = 0;
            d3FA0 = 30; playSound("d3charge"); d3FAnim = true;
          } else if (d3FTurn == 0 && d3FAnim) { d3FA0 = 30; d3FAnim = false; d3FTurn = 1; }
          else if (d3FTurn == 1 && !d3FAnim) { d3FA0 = 30; playSound("d3charge"); d3FAnim = true; }
          else if (d3FTurn == 1 && d3FAnim) { d3FTurn = 2; d3FPos = 0; d3FAnim = false; d3FA1 = 8; }
          else { d3FA0 = 30; d3FTurn = 0; }
        } else d3Go(D3_BMENU);
      }
      // Alarm_1: projectile advance (0 = launch this frame, then -1 or re-arm 6)
      if (d3FA1 >= 0 && --d3FA1 < 0) d3FAlarm1();
      // Alarm_2: burned turn (clash draw / both idle)
      if (d3FA2 > 0 && --d3FA2 == 0) { d3FHidden = true; d3FTurns++; d3FA2 = -1; }
      // Alarm_3: hit resolution loop
      if (d3FA3 > 0 && --d3FA3 == 0) {
        d3FA3 = 30;
        if (d3FHitCtr == 0) { d3FHit = true; playSound("d3hit"); }
        d3FAnim = !d3FAnim;
        if (d3FHitCtr == 5) d3FHit = false;
        if (d3FHitCtr == 7) {  // damage lands
          playSound("dv1sel");
          if (d3FTurn == 3) d3MineHp = std::max(0, d3MineHp - d3EnemyAtk);
          else d3EnemyHp = std::max(0, d3EnemyHp - d3MineAtk);
        }
        if (d3FHitCtr == 9) {  // death check
          d3FA3 = -1; d3FA0 = 6;
          if (d3MineHp == 0) { d3IsHappyB = false; d3.distance += 500; }
          if (d3EnemyHp == 0) {
            d3IsHappyB = true;
            uint8_t mapVal = d3.mapOrder[d3.map];
            if ((mapVal == 6 || mapVal == 7) && d3.area == 3 &&
                (d3EnemyId == 40 || d3EnemyId == 41 || (d3EnemyId >= 46 && d3EnemyId <= 50))) {
              d3Go(D3_EVOENEMY); break;
            }
          }
          if (d3MineHp == 0 || d3EnemyHp == 0) {
            d3.battles++; if (d3IsHappyB) d3.wins++;  // counter fix (v1 deviation 1)
            d3SaveNow();
            d3Go(d3CurArmor != 0 ? D3_FINE : (d3CurEvo != 0 ? D3_FIND : D3_FINB));
          }
        }
        d3FHitCtr++;
      }
      break;
    }
    case D3_TOWER: {  // obj_battle_tower: energy -> volleys
      if (f == 1) { /* volley count derived in render from d3Energy */ }
      if (--d3FinA <= 0) d3TowerTick();
      break;
    }
    case D3_EVOMENU: {  // confirm timer, D-Power check, then tier animation
      if (d3EvoMenuA0 > 0 && --d3EvoMenuA0 == 0) {
        int cost = (d3EvoMenuIdx == 1) ? 8 : (d3EvoMenuIdx == 2) ? 12 : (d3EvoMenuIdx == 3) ? 16 : 20;
        if (cost > d3.dpower) { playSound("dv1cancel"); d3EvoConfirm = false; }
        else { playSound("dv1sel"); d3.dpower -= cost; d3SaveNow(); d3EvoMenuA1 = 60; }
      }
      if (d3EvoMenuA1 > 0 && --d3EvoMenuA1 == 0) {
        const D3Partner& p = d3Partners[d3.cur];
        d3MineHp = p.evo[d3EvoMenuIdx].hp;
        if (d3EvoMenuIdx == 1) d3Go(D3_EVCHAMP);
        else if (d3EvoMenuIdx == 2) d3Go(d3.cur <= 5 ? D3_EVULT : D3_EVULT2);
        else if (d3EvoMenuIdx == 3) d3Go(D3_EVMEGA);
        else d3Go(d3.cur == 0 ? D3_EVSM1 : D3_EVSM2);
      }
      break;
    }
    case D3_EVCHAMP: case D3_EVEGG: case D3_EVULT: case D3_EVULT2:
    case D3_EVMEGA: case D3_EVSM1: case D3_EVSM2:
      if (--d3EvA <= 0) d3EvoAnimTick();
      break;
    case D3_BSWAP: {  // obj_battle_swap
      if (d3SwLocked) {
        d3SwTimer++;
        if (--d3SwA0 <= 0) {
          if (d3SwTimer <= 3) d3SwAnim = !d3SwAnim;
          else if (d3SwTimer < 14) { d3SwAnimT = 6; d3SwAnim = !d3SwAnim; }
          else { d3SwAnim = true; d3SwAnimT = 30; d3SwSprite ^= 1; }
          d3SwA0 = d3SwAnimT;
        }
        if (--d3SwA1 <= 0) {  // 360f: commit the swap
          d3CurEvo = 0; d3CurArmor = 0;
          d3MineHp = d3.boost ? 4 : d3Partners[d3.cur].evo[0].hp;
          d3PartySnap[d3.cur] = false;
          d3SaveNow();
          d3Go(D3_BMENU);
        }
      }
      break;
    }
    case D3_EVOENEMY:  // enemy evolves in place, then back to the menu
      if (--d3FinA <= 0) {
        d3FinA = 12;
        d3FinCtr++;
        if (d3FinCtr >= 24) { d3FinCtr = 0; d3Go(D3_BMENU); }
      }
      break;
    case D3_EVOBATTLE:  // partner story evolution before an outer miniboss
      if (--d3FinA <= 0) {
        d3FinA = 12;
        d3FinCtr++;
        if (d3FinCtr >= 40) { d3FinCtr = 0; d3Go(D3_BMENU); }
      }
      break;
    case D3_FINB: {  // obj_battle_finish_battle: walk off
      if (f % 3 == 0 && d3FinX > 8) d3FinX--;
      if (d3FinX <= 8) {
        d3BattleStart = false; d3EventStart = false;
        bool happy = d3IsHappyB;
        d3SaveNow();
        d3GoWalkAfter(happy);
      }
      break;
    }
    case D3_FIND:  // devolve blink (16 steps) -> FINB
      if (--d3FinA <= 0) {
        int a = d3FinCtr++;
        if (a == 0) { d3FinA = 30; }
        else if (a <= 3) { d3FinA = 30; }
        else if (a == 4) d3FinA = 120;
        else if (a < 15) d3FinA = 15;
        else { d3Go(D3_FINB); }
      }
      break;
    case D3_FINE: {  // armor finish: walk-off + egg fate + zone dispatch
      if (--d3FinA <= 0) {
        d3FinA = 12;
        int c = ++d3FinCtr;
        if (c >= 56) {  // animacion 68 -> dispatch
          if (d3TowerDefeat && d3IsTower) { d3TowerDefeat = false; d3Go(D3_BSTART); break; }  // Guardromon round
          if (!d3FinEggBreak) { d3Go(D3_FINB); break; }
          if (d3.distance == 0) {
            uint8_t zone = d3.zoneType[d3.map][d3.area];
            if (zone == 0) {  // tower cleared
              d3.towerGone = true; d3.areaStatus[d3.area] = 2;
              d3.evoLevel = (d3.cicle == 0) ? 2 : 4;
              d3SaveNow();
              d3Go(D3_MAP); break;
            }
            if (zone == 2) {  // miniboss: rescue cutscene (map 6 saves Terriermon)
              d3.areaStatus[d3.area] = 2; d3SaveNow();
              d3Go(d3.mapOrder[d3.map] == 6 ? D3_SAVETERRIER : D3_SAVECHAR);
              break;
            }
            if (zone == 3) {  // boss: farewell + next map (map 6: Terriermon)
              d3.areaStatus[d3.area] = 2; d3SaveNow();
              if (d3.map >= 7) { d3Go(D3_ENDGAME); break; }
              d3Go(d3.mapOrder[d3.map] == 6 ? D3_ENDMAPT : D3_ENDMAP);
              break;
            }
          }
          d3Go(D3_FINB); break;  // sad walk-off fallback
        }
      }
      break;
    }
    case D3_FINWT:  // tower destroyed
      if (--d3FinA <= 0) {
        d3FinA = 10;
        if (++d3FinCtr >= 28) { d3TowerDefeat = true; d3IsHappyB = true; d3Go(d3CurArmor != 0 ? D3_FINE : D3_FINB); }
      }
      break;
    case D3_FINLT:  // tower counterattack
      if (--d3FinA <= 0) {
        d3FinA = 6;
        if (++d3FinCtr >= 100) {
          d3IsHappyB = false; d3.distance += 500; d3SaveNow();
          d3Go(d3CurArmor != 0 ? D3_FINE : D3_FINB);
        }
      }
      break;
    case D3_TSTART:  // dark tower rises
      if (--d3FinA <= 0) {
        d3FinA = 30;
        if (++d3FinCtr == 5) playSound("d3enc");
        if (d3FinCtr >= 10) { d3Go(D3_BMENU); }
      }
      break;
    case D3_EVENT: case D3_EGGEVENT: case D3_EVENTEND:  // "!" alert blinks
      if (--d3Ev2A <= 0) { d3Ev2A = 30; d3Ev2Show = !d3Ev2Show; }
      break;
    case D3_EVSTART: {  // obj_start_event: ready-set-go shake gate
      if (d3RsgA > 0 && --d3RsgA == 0) {
        switch (d3RsgMenu) {
          case 0:
            if (d3RsgPos > -18) { d3RsgPos--; d3RsgA = 6; }
            else { d3RsgMenu = 1; d3RsgPos = 32; d3RsgA = 6; }
            break;
          case 1:
            if (d3RsgPos > 10) { d3RsgPos--; d3RsgA = 6; }
            else if (d3RsgImg == 0) { d3RsgImg = 1; d3RsgA = 60; playSound("dv1ready"); }
            else if (d3RsgImg == 1) { d3RsgImg = 2; d3RsgA = 60; }
            else { d3RsgActive = true; d3RsgA = 300; }  // 5s shake window
            break;
          case 2:  // walk out, then pick the event
            if (d3RsgPos > -17) { d3RsgPos--; d3RsgA = 6; }
            else d3RsgA = 0;
            break;
        }
      }
      if (d3RsgActive) {
        if (--d3RsgA <= 0) {  // window over: drained energy -> the event runs
          d3RsgActive = false;
          if (d3RsgEnergy <= 0) { d3RsgMenu = 2; d3RsgPos = -9; d3RsgA = 6; }
          else { playSound("d3sadsm"); d3GoWalkAfter(false); }
        }
      } else if (d3RsgA == 0) { d3RsgA = -1; d3RsgNext(); }
      break;
    }
    case D3_EVRECOVER:  // partner walks in, joins, happy
      if (--d3Ev2A <= 0) {
        d3Ev2A = 6; d3Ev2Ctr++;
        if (d3Ev2Ctr >= 24 && d3Ev2Ctr % 30 == 0) playSound("d3happy");
        if (d3Ev2Ctr >= 54) d3GoWalkAfter(true);
      }
      break;
    case D3_EVRUN: {  // obj_event_run: villain intro, 420f B-mash, verdict
      if (d3Ev2Ctr < 24) { if (--d3Ev2A <= 0) { d3Ev2A = 6; d3Ev2Ctr++; } }
      else if (d3Ev2Ctr == 24) {  // PUSH! prompt opens the window
        if (d3EvWindow < 0) { d3EvWindow = 420; playSound("d3run"); }
      } else if (d3Ev2Ctr >= 100) {  // verdict display, then leave
        if (--d3Ev2A <= 0) {
          if (d3EvPress > 40) d3GoWalkAfter(true, true);          // caught
          else if (d3EvBranch == 0) { d3.dpower = 0; d3.distance += 500; d3SaveNow(); d3GoWalkAfter(false); }
          else {  // partner stolen: remove, cycle to the next member
            d3.party[d3.cur] = false;
            for (int i = 0; i < 13; i++) { d3.cur = (d3.cur + 1) % 13; if (d3.party[d3.cur]) break; }
            d3.distance += 500; d3SaveNow();
            d3GoWalkAfter(false);
          }
        }
      }
      if (d3EvWindow > 0 && --d3EvWindow == 0) {  // mash window closes -> verdict
        playSound("d3runesc");
        if (d3EvPress > 40) d3Ev2Ctr = 100;       // caught branch
        else { d3Ev2Ctr = 100; d3EvBranch = random(2); }  // 50/50 penalty
        d3Ev2A = 240;
      }
      break;
    }
    case D3_EVVILLAGE:  // award +20 dpower at step 11 (rest is spectacle)
      if (--d3Ev2A <= 0) {
        d3Ev2A = 30; d3Ev2Ctr++;
        if (d3Ev2Ctr == 5) playSound("d3happy");
        if (d3Ev2Ctr == 10) playSound("dv1sel");
        if (d3Ev2Ctr == 11) { d3.dpower = std::min(99, d3.dpower + 20); d3SaveNow(); playSound("dv1sel"); }
        if (d3Ev2Ctr == 13) playSound("d3happy");
        if (d3Ev2Ctr == 23) playSound("d3village");
        if (d3Ev2Ctr == 57) playSound("d3happy");
        if (d3Ev2Ctr >= 62) d3GoWalkAfter(true);
      }
      break;
    case D3_EVFRIEND: {  // friend arrives, heals, becomes the helper
      if (--d3Ev2A <= 0) {
        d3Ev2A = 6; d3Ev2Ctr++;
        int c = d3Ev2Ctr;
        if (c == 14) playSound("d3enc");
        if (c == 24) playSound("d3village");
        if (c == 45) playSound("d3village");
        if (c >= 76) d3GoWalkAfter(true, true);  // happy + medical
      }
      break;
    }
    case D3_EVBIGVIL: {  // big village: dpower already 99 in Create; walk to map menu
      if (--d3Ev2A <= 0) {
        d3Ev2A = 30; d3Ev2Ctr++;
        if (d3Ev2Ctr == 5) playSound("d3village");
        if (d3Ev2Ctr == 51) playSound("dv1sel");
        if (d3Ev2Ctr == 53) playSound("d3happy");
        if (d3Ev2Ctr >= 102) { d3Go(D3_MAP); }
      }
      break;
    }
    case D3_BONUS:  // +5 dpower pickup
      if (--d3Ev2A <= 0) {
        d3Ev2A = 30; d3Ev2Ctr++;
        if (d3Ev2Ctr == 6) playSound("dv1sel");
        if (d3Ev2Ctr == 7) { d3.dpower = std::min(99, d3.dpower + 5); d3SaveNow(); playSound("dv1sel"); }
        if (d3Ev2Ctr >= 8) d3GoWalkAfter(true);
      }
      break;
    case D3_FRIENDFIGHT: {  // helper solos the enemy (abridged strike sequence)
      if (--d3Ev2A <= 0) {
        d3Ev2A = 6; d3Ev2Ctr++;
        int c = d3Ev2Ctr;
        if (c == 13) playSound("d3col");
        if (c == 21) playSound("d3colc");
        if (c == 85) playSound("dv1sel");
        if (c == 86) playSound("d3hit");
        if (c >= 93) { d3.battles++; d3.wins++; d3IsHappyB = true; d3SaveNow(); d3Go(D3_FINB); }
      }
      break;
    }
    case D3_EGGMASH: {  // egg event: blink, 600f mash window, hatch roll
      if (d3Ev2Ctr < 7) { if (--d3Ev2A <= 0) { d3Ev2A = 20; d3Ev2Ctr++; } }
      else if (d3EvWindow < 0) d3EvWindow = 600;
      else if (d3EvWindow > 0) d3EvWindow--;
      else if (d3Ev2Ctr < 50) {  // window closed: judge
        int hits = std::min(4, (d3EvPress + 5) / 10);
        if (hits >= 4) { playSound("d3start"); d3.eggs[d3EvChar] = true; d3SaveNow(); d3EvChar |= 0x80; }
        else playSound("d3sadsm");
        d3Ev2Ctr = 50; d3Ev2A = 90;
      } else if (--d3Ev2A <= 0) d3GoWalkAfter(true);
      break;
    }
    case D3_BLOCK: {  // obj_block_game: rows approach, fire complementary pieces
      if (d3BlA0 > 0 && --d3BlA0 == 0) {  // 40f approach tick
        d3BlA0 = 40;
        if (!d3BlStarted) d3BlStarted = true;
        else {
          bool dead = false;
          for (int r = 0; r < 2; r++) { d3BlOff[r]++; if (d3BlOff[r] >= 20) dead = true; }
          if (dead || d3BlScore >= 40) { d3ScFrom = 0; d3ScVal = d3BlScore; d3Go(D3_SCORE); break; }
        }
      }
      if (d3BlA1 > 0 && --d3BlA1 == 0) {  // 10f projectile step
        d3BlA1 = 10;
        if (d3BlProjX >= 0) {
          d3BlProjX--;
          if (d3BlProjX <= d3BlOff[d3BlRowSel]) {  // reached the target piece
            if ((d3BlProjPiece ^ 1) == d3BlRow[d3BlRowSel]) {  // complementary hit
              d3BlScore++;
              d3BlOff[d3BlRowSel] = 0;
              d3BlRow[d3BlRowSel] = random(8);
              playSound("d3win");
              d3BlFlash = true; d3BlFlashT = 3;
            } else playSound("dv1cancel");
            d3BlProjX = -1;
          }
        }
        if (d3BlFlashT > 0 && --d3BlFlashT == 0) d3BlFlash = false;
      }
      break;
    }
    case D3_EGGGAME: {  // obj_game_2: prep, show, recall, compare, score
      if (d3EgPhase == 0) {  // waiting for A (ready prompt)
      } else if (d3EgPhase == 1) {
        if (d3EgPrep) {  // 300f ready pause, then the first egg appears
          if (--d3EgA <= 0) { d3EgPrep = false; d3EgIdx = 0; d3EgA = 0; playSound("dv1sel"); }
        } else if (--d3EgA <= -120) {  // each egg shows 120f (A counts down negative)
          d3EgIdx++;
          if (d3EgIdx >= d3EgN) { d3EgPhase = 2; d3EgIdx = 0; d3EgSel = 0; }
          else { d3EgA = 0; playSound("dv1sel"); }
        }
      } else if (d3EgPhase == 3) {  // compare one pair every 60f
        if (--d3EgA <= 0) {
          d3EgA = 60;
          if (d3EgSeq[d3EgIdx] == d3EgPick[d3EgIdx]) { playSound("d3egg"); d3EgScore += 30; }
          else playSound("dv1cancel");
          d3EgIdx++;
          if (d3EgIdx >= d3EgN) { d3ScFrom = 1; d3ScVal = d3EgScore; d3Go(D3_SCORE); }
        }
      }
      break;
    }
    case D3_SCORE: {  // obj_calculate_score: two 180f screens
      if (--d3ScA <= 0) {
        if (d3ScMenu == 0) {
          d3ScMenu = 1; d3ScA = 180;
          int delta = d3ScFrom == 0 ? d3ScVal * 10 : d3ScVal;
          d3.distance = std::max(1, d3.distance - delta);
          d3SaveNow();
          playSound("dv1sel");
        } else {
          d3ScMenu = 2;  // idle screen until any key
        }
      }
      break;
    }
    case D3_SWAPFINAL: {  // finale opening: six partners walk in, kuramon shows up
      if (--d3SmTimer <= 0) {
        d3SmCtr++;
        int c = d3SmCtr;
        d3SmTimer = (c < 16) ? 6 : (c < 113) ? 12 : (c < 124) ? 6 : 30;
        if (c == 1) playSound("d3finalmap");
        if (c == 16) playSound("d3village");
        if (c == 114) playSound("d3happyl");
        if (c >= 179) d3Go(D3_MAP);
      }
      break;
    }
    case D3_UNLOCKFA: {  // zone-4 unlock sweep
      if (--d3FinA <= 0) {
        d3FinA = (d3FinCtr < 5) ? 30 : 6;
        d3FinCtr++;
        if (d3FinCtr == 42) playSound("d3enc");
        if (d3FinCtr >= 50) { d3MapCur = 3; d3Go(D3_MAP); }
      }
      break;
    }
    case D3_ENDMAP: {  // boss beaten: farewell walk, next map
      if (--d3FinA <= 0) {
        d3FinA = 6; d3FinCtr++;
        if (d3FinCtr >= 130) d3NextMap();
      }
      break;
    }
    case D3_ENDMAPT: {  // map 6: Terriermon farewell
      if (--d3FinA <= 0) {
        d3FinA = 6; d3FinCtr++;
        if (d3FinCtr == 1) playSound("d3endmap");
        if (d3FinCtr == 50) playSound("d3happy");
        if (d3FinCtr >= 97) d3NextMap();
      }
      break;
    }
    case D3_SAVECHAR: {  // rescue: walk to the fallen partner, revive, celebrate
      if (--d3FinA <= 0) {
        d3FinA = (d3FinCtr < 17) ? 6 : 12;
        d3FinCtr++;
        int c = d3FinCtr;
        if (c == 50) playSound("d3happy");
        if (c >= 56) d3Go(D3_UNLOCKFA);
      }
      break;
    }
    case D3_SAVETERRIER: {  // Wendimon fades upward, then the shared rescue
      if (--d3FinA <= 0) {
        d3FinA = 6; d3FinCtr++;
        if (d3FinCtr >= 26) d3Go(D3_SAVECHAR);
      }
      break;
    }
    case D3_ENDGAME: {  // diaboromon falls, parade, END card, next cicle
      if (--d3FinA <= 0) {
        d3FinA = 12; d3FinCtr++;
        int c = d3FinCtr;
        if (c == 8) playSound("d3hit");
        if (c == 24) playSound("d3village");
        if (c >= 150 && c < 320) { d3FinA = 6; }  // parade rows
        if (c == 318) playSound("d3happyl");
        if (c >= 362) { d3.cicle++; d3SaveNow(); d3Defaults(); d3LastSave = d3; d3Go(D3_BOOT); d3BootPhase = 0; d3BootTimer = 30; }
      }
      break;
    }
    case D3_STARTTERRIER: {  // injured Terriermon crawls in before the Wendimon fight
      if (--d3FinA <= 0) {
        d3FinA = 6; d3FinCtr++;
        if (d3FinCtr >= 30) d3Go(D3_BSTART);
      }
      break;
    }
    case D3_TDEST:  // already-destroyed tower
      if (--d3FinA <= 0) {
        d3FinA = (d3FinCtr < 5) ? 30 : 10;
        if (++d3FinCtr == 5) playSound("d3happy");
        if (d3FinCtr >= 11) d3Go(D3_MAP);
      }
      break;
    default: break;
  }
}
void d3Tick() {
  static uint32_t last = 0;
  if (d3Pause) { last = millis(); return; }
  uint32_t now = millis();
  if (!last) last = now;
  while (now - last >= 16) { last += 16; d3Frame(); if (d3StFrame > 120000) d3StFrame = 100000; }
}

// ---- input (A=confirm, B=next(+1), B-hold=prev(-1), C=back) ----
void d3Key(char key, bool hold) {
  if (key != 'A' && key != 'B' && key != 'C') return;
  Serial.printf("D3 key %c%s in=%s\n", key, hold ? "(hold)" : "", d3StateNames[(int)d3St]);
  int dir = (key == 'B') ? (hold ? -1 : 1) : 0;
  switch (d3St) {
    case D3_BOOT:
      if (d3BootPhase == 0 && (key == 'A' || key == 'B')) {  // GML: any action key starts the intro
        playSound("d3start"); d3BootPhase = 1; d3BootAnim = 0; d3BootTimer = 10;
      }
      else if (d3BootPhase == 3) {
        if (key == 'A') {  // confirm partner (obj_start KeyPress_38 semantics)
          playSound("dv1sel");
          d3.map = 0; d3.area = 0; d3.cur = d3BootSel;
          for (int i = 0; i < 4; i++) d3.areaStatus[i] = (i == 3) ? 0 : 1;
          d3.px = d3MapPos[0][0][0]; d3.py = d3MapPos[0][0][1];
          d3.distance = d3ZoneDistance(0, 0);
          for (int i = 0; i < 13; i++) { d3.unlocked[i] = (d3.cicle % 2 == 0) ? (i < 6) : (i >= 6 && i < 12); d3.party[i] = false; }
          d3.party[d3.cur] = true;
          if (d3.cur < 5) d3.eggs[d3Partners[d3.cur].eggs[0]] = true;  // starting egg
          d3.evoLevel = 0; d3SaveNow();
          d3BootPhase = 4; d3BootAnim = 0; d3BootTimer = 10;
        } else if (key == 'C') { d3BootPhase = 0; d3BootAnim = 0; d3BootTimer = 30; d3BootShow = false; }
        else if (dir != 0) {  // cycle partner group (even 0..5 / odd 6..11)
          playSound("dv1sel");
          int lo = (d3.cicle % 2 == 0) ? 0 : 6, hi = lo + 5;
          d3BootSel += dir;
          if (d3BootSel < lo) d3BootSel = hi;
          if (d3BootSel > hi) d3BootSel = lo;
        }
      }
      break;
    case D3_WALK:
      if (!d3WalkHappy && !d3WalkSad) {
        if (key == 'A') { playSound("dv1sel"); d3StatsPage = 0; d3Go(D3_STATS); }     // stats pages (dv1 parity)
        else if (key == 'B') { playSound("dv1sel"); d3MenuIdx = 0; d3Go(D3_MENU); }   // main menu
        else if (key == 'C') {                                                       // blank the LCD (firmware extra)
          screenOff = true;
          M5.Display.setBrightness(0);
          Serial.println("D3 screen off");
        }
      }
      break;
    case D3_MENU:
      if (key == 'B' && !hold) { playSound("dv1sel"); d3MenuIdx = (d3MenuIdx + 1) % 6; }
      else if (key == 'B' && hold) { playSound("dv1sel"); d3MenuIdx = (d3MenuIdx + 5) % 6; }
      else if (key == 'A') {
        switch (d3MenuIdx) {
          case 0: playSound("dv1sel"); d3GalCur = d3.cur; d3Go(D3_GALLERY); break;
          case 1: playSound("dv1sel"); d3Go(D3_MAP); break;
          case 2: playSound("dv1sel"); d3Go(D3_EGGGAL); break;
          case 3: playSound("dv1sel"); d3Go(D3_GAMEMENU); break;
          case 5: playSound("dv1cancel"); break;  // connect: not ported
          case 4:
            if (d3.defeat) { d3.defeat = false; d3GoWalkAfter(true, true); }  // medical revive
            else playSound("dv1cancel");
            break;
        }
      } else if (key == 'C') { playSound("dv1sel"); d3Go(D3_WALK); }
      break;
    case D3_STATS:
      if (key == 'B' && !hold) { if (d3StatsPage < 3) { playSound("dv1sel"); d3StatsPage++; } else playSound("dv1cancel"); }
      else if (key == 'A' || (key == 'B' && hold)) { playSound("dv1sel"); d3Go(D3_MENU); }
      else if (key == 'C') { playSound("dv1sel"); d3Go(D3_WALK); }
      break;
    case D3_GALLERY: {  // cycle party members; browsing switches current_char
      if (dir != 0) {
        playSound("dv1sel");
        int c = d3GalCur;
        for (int i = 0; i < 13; i++) {
          c += dir; if (c < 0) c = 12; if (c > 12) c = 0;
          if (d3.party[c]) break;
        }
        d3GalCur = c; d3.cur = c;
      } else if (key == 'A') { playSound("dv1sel"); d3EvoSelIdx = 0; d3Go(D3_EVOSEL); }
      else if (key == 'C') { playSound("dv1sel"); d3Go(D3_WALK); }
      break;
    }
    case D3_EVOSEL:  // fork page: 0 evolution chain / 1 armor
      if (dir != 0) { playSound("dv1sel"); d3EvoSelIdx ^= 1; }
      else if (key == 'A') {
        if (d3EvoSelIdx == 0) {  // frame0 = EGG page -> armor egg picker
          if (d3Partners[d3.cur].eggCount > 0) { playSound("dv1sel"); d3EvoEggIdx = 0; d3Go(D3_EVOEGG); }
          else playSound("dv1cancel");
        } else { playSound("dv1sel"); d3EvoCharIdx = 0; d3Go(D3_EVOCHAR); }  // frame1 -> evolution chain
      } else if (key == 'C') { playSound("dv1sel"); d3Go(D3_WALK); }
      break;
    case D3_EVOCHAR: {  // evolution tiers, capped by evo_level + DNA partner rule
      const D3Partner& p = d3Partners[d3.cur];
      int maxAllowed = std::min((int)d3.evoLevel, (int)p.evoCount - 1);
      if (d3.cur <= 5) {  // DNA fusion tiers need the partner in the party
        static const int8_t dnaMate[6] = {5, 4, 3, 2, 1, 0};
        if (!d3.party[dnaMate[d3.cur]]) maxAllowed = std::min(maxAllowed, 1);
      }
      if (maxAllowed <= 0) { playSound("dv1cancel"); break; }
      if (dir != 0) {
        playSound("dv1sel");
        d3EvoCharIdx += dir;
        if (d3EvoCharIdx < 1) d3EvoCharIdx = maxAllowed;
        if (d3EvoCharIdx > maxAllowed) d3EvoCharIdx = 1;
      } else if (key == 'A') {
        if (d3EvoCharIdx <= maxAllowed && d3EvoCharIdx < p.evoCount) {
          playSound("dv1sel");
          d3EvoStatsHp = p.evo[d3EvoCharIdx].hp;
          d3EvoStatsAtk = (d3EvoCharIdx == 0 && d3.boost) ? 2 : p.evo[d3EvoCharIdx].atk;
          d3Go(D3_EVOSTATS);
        } else playSound("dv1cancel");
      } else if (key == 'C') { playSound("dv1sel"); d3Go(D3_EVOSEL); }
      break;
    }
    case D3_EVOEGG: {  // armor egg picker
      const D3Partner& p = d3Partners[d3.cur];
      if (p.eggCount == 0) break;
      if (dir != 0) {
        if (p.eggCount > 1) {
          playSound("dv1sel");
          d3EvoEggIdx += dir;
          if (d3EvoEggIdx < 0) d3EvoEggIdx = p.eggCount - 1;
          if (d3EvoEggIdx >= p.eggCount) d3EvoEggIdx = 0;
        } else playSound("dv1cancel");
      } else if (key == 'A') {
        int8_t egg = p.eggs[d3EvoEggIdx];
        if (egg >= 0 && d3.eggs[egg]) {
          playSound("dv1sel");
          const D3Armor* a = nullptr;
          for (int i = 0; i < p.armorCount; i++) if (p.armor[i].egg == egg) a = &p.armor[i];
          if (a) { d3EvoStatsHp = a->hp; d3EvoStatsAtk = a->atk; d3Go(D3_EVOSTATS); }
        } else playSound("dv1cancel");
      } else if (key == 'C') { playSound("dv1sel"); d3Go(D3_EVOSEL); }
      break;
    }
    case D3_EVOSTATS:
      if (key == 'A') playSound("dv1cancel");
      else if (key == 'C') { playSound("dv1sel"); d3Go(D3_EVOSEL); }
      break;
    case D3_EGGGAL:  // digimental gallery
      if (dir != 0) { playSound("dv1sel"); d3EggGalIdx = (d3EggGalIdx + dir + 11) % 11; }
      else if (key == 'A') playSound("dv1cancel");
      else if (key == 'C') { playSound("dv1sel"); d3MenuIdx = 2; d3Go(D3_MENU); }
      break;
    case D3_MAP: {
      // reachable zone range: 0..2 plus zone 3 once areaStatus[3]==1
      int hi = (d3.areaStatus[3] != 0) ? 3 : 2;
      if (dir != 0) {
        playSound("dv1sel");
        d3MapCur += dir;
        if (d3MapCur < 0) d3MapCur = hi;
        if (d3MapCur > hi) d3MapCur = 0;
        if (d3MapCur == d3.area && d3.distance == 0) d3MapCur = (d3MapCur + dir + hi + 1) % (hi + 1);
      } else if (key == 'A') {  // switch destination -> confirm page
        playSound("dv1sel");
        int32_t nd = 500 - (d3.distance % 500);
        int32_t man = d3Manhattan(d3MapPos[d3.map][d3MapCur + 1][0], d3MapPos[d3.map][d3MapCur + 1][1], d3.px, d3.py);
        nd += (man - 1) * 500;
        d3MapDistArea = d3MapCur; d3MapDistVal = nd;
        d3Go(D3_MAPDIST);
      } else if (key == 'C') {
        if (d3.distance != 0) { playSound("dv1cancel"); d3MenuIdx = 1; d3Go(D3_MENU); }
        else {  // arrived: C confirms the current zone (menu_map parity)
          playSound("dv1sel");
          d3MapDistArea = d3MapCur;
          d3MapDistVal = d3ZoneDistance(d3.map, d3MapCur);
          d3Go(D3_MAPDIST);
        }
      }
      break;
    }
    case D3_MAPDIST:
      if (key == 'A') {  // commit
        playSound("dv1sel");
        d3.area = d3MapDistArea;
        d3.distance = d3MapDistVal;
        d3SaveNow();
        d3Go(D3_WALK);
      } else if (key == 'C') { playSound("dv1sel"); d3MapCur = d3MapDistArea; d3Go(D3_MAP); }
      break;
    case D3_BATTLE:  // A/B accept the fight, C x4 flees (distance+500 via finish)
      if (key == 'A' || key == 'B') { d3Go(D3_BSTART); }
      else if (key == 'C') {
        playSound("d3event");
        if (d3AlertCancels > 2) {
          d3IsHappyB = false;
          d3.distance += 500;  // GML: fleeing an encounter costs 500
          d3.battles++;
          d3SaveNow();
          d3Go(D3_FINB);
        }
        d3AlertCancels++;
      }
      break;
    case D3_BMENU: {
      // reachable item range: skip EVOLVE (2) at evo level 0; after swap limit 1/2
      if (dir != 0) {
        playSound("dv1sel");
        for (int n = 0; n < 6; n++) {
          d3BMenuIdx = (d3BMenuIdx + dir + 5) % 5;
          if (d3BMenuIdx == 2 && d3.evoLevel == 0) continue;
          if (d3SwapUsed && d3BMenuIdx == 3) continue;
          break;
        }
      } else if (key == 'A') {
        const D3Partner& p = d3Partners[d3.cur];
        if (d3BMenuIdx == 0) { playSound("dv1sel"); d3Go(D3_READYGO); }
        else if (d3BMenuIdx == 1) {  // armor: needs an unlocked compatible egg, base form only
          bool any = false;
          for (int i = 0; i < p.eggCount; i++) { int8_t e = p.eggs[i]; if (e >= 0 && d3EggsSnap[e]) any = true; }
          if (any && d3CurEvo == 0) { playSound("dv1sel"); d3Go(D3_EGGSMENU); }
          else playSound("dv1cancel");
        } else if (d3BMenuIdx == 2) {  // evolve: armor-free, below story + DNA caps
          int maxE = std::min((int)d3.evoLevel, (int)p.evoCount);
          if (d3.cur <= 5 && !d3PartySnap[5 - d3.cur]) maxE = std::min(maxE, 2);
          if (d3CurArmor == 0 && d3CurEvo < maxE - 1) { playSound("dv1sel"); d3Go(D3_EVOMENU); }
          else playSound("dv1cancel");
        } else if (d3BMenuIdx == 3) {  // swap: another party member left
          bool other = false;
          for (int i = 0; i < 13; i++) if (d3PartySnap[i] && i != d3.cur) other = true;
          if (other) { playSound("dv1sel"); d3Go(D3_BSWAP); }
          else playSound("dv1cancel");
        } else {  // flee: 50%, forced "success" at distance 0 (GML bug kept)
          playSound("dv1sel");
          d3EventStart = false;
          int chance = random(100);
          if (d3.distance == 0) chance = 100;
          if (50 > chance) d3IsHappyB = true;
          else { d3IsHappyB = false; d3.distance += 500; }
          d3.battles++;
          d3SaveNow();
          d3Go(d3CurArmor != 0 ? D3_FINE : (d3CurEvo != 0 ? D3_FIND : D3_FINB));
        }
      } else if (key == 'C') playSound("dv1cancel");
      break;
    }
    case D3_EGGSMENU: {
      const D3Partner& p = d3Partners[d3.cur];
      if (dir != 0) {
        bool moved = false;
        for (int n = 0; n < p.eggCount; n++) {
          int next = d3EggsMenuIdx + dir;
          if (next < 0) next = p.eggCount - 1;
          if (next >= p.eggCount) next = 0;
          d3EggsMenuIdx = next;
          int8_t e = p.eggs[next];
          if (e >= 0 && d3EggsSnap[e]) { moved = true; break; }
        }
        if (p.eggCount > 1 && moved) playSound("dv1sel"); else playSound("dv1cancel");
      } else if (key == 'A') {
        int8_t e = p.eggs[d3EggsMenuIdx];
        if (e >= 0 && d3EggsSnap[e]) {
          playSound("dv1sel");
          d3CurArmor = d3EggsMenuIdx + 1;
          d3EggsSnap[e] = false;  // consumed for this battle
          d3MineHp = p.evo[d3CurEvo].hp;
          for (int i = 0; i < p.armorCount; i++) if (p.armor[i].egg == e) d3MineHp = p.armor[i].hp;
          d3Go(D3_EVEGG);
        } else playSound("dv1cancel");
      } else if (key == 'C') { playSound("dv1sel"); d3BMenuIdx = 1; d3Go(D3_BMENU); }
      break;
    }
    case D3_EVOMENU: {
      if (!d3EvoConfirm && dir != 0) {
        const D3Partner& p = d3Partners[d3.cur];
        int maxE = p.evoCount;
        if (d3.cur <= 5 && !d3PartySnap[5 - d3.cur]) maxE = 2;
        int minA = d3CurEvo >= 1 ? d3CurEvo + 1 : 1;
        int maxA = std::min((int)d3.evoLevel, maxE - 1);
        if (minA > maxA) minA = maxA;
        playSound("dv1sel");
        d3EvoMenuIdx += dir;
        if (d3EvoMenuIdx < minA) d3EvoMenuIdx = maxA;
        if (d3EvoMenuIdx > maxA) d3EvoMenuIdx = minA;
      } else if (!d3EvoConfirm && key == 'A') {
        playSound("dv1sel");
        d3EvoConfirm = true; d3EvoMenuA0 = 60;
      } else if (key == 'C') {
        if (!d3EvoConfirm) { playSound("dv1sel"); d3BMenuIdx = 2; d3Go(D3_BMENU); }
        else { d3EvoConfirm = false; d3EvoMenuA0 = -1; playSound("dv1cancel"); }
      }
      break;
    }
    case D3_READYGO:  // shake/tap charges (Keyboard_32): += irandom(2), >9 -> 5
      if (key == 'A' || key == 'B') d3EnergyAdd();
      break;
    case D3_FIGHT: break;  // no input during the collision
    case D3_BSWAP:
      if (!d3SwLocked) {
        if (dir != 0) {
          playSound("dv1sel");
          for (int n = 0; n < 13; n++) {
            d3SwIdx = (d3SwIdx + dir + 13) % 13;
            if (d3PartySnap[d3SwIdx]) break;
          }
          d3.cur = d3SwIdx;
        } else if (key == 'A') {
          playSound("d3enc");
          d3SwLocked = true; d3SwA1 = 360; d3SwA0 = d3SwAnimT;
        }
      }
      break;
    case D3_EVENT: case D3_EGGEVENT:  // A/B enter, C x4 skips (event +500)
      if (key == 'A' || key == 'B') {
        if (d3St == D3_EGGEVENT) d3Go(D3_EGGMASH);
        else d3Go(D3_EVSTART);
      } else if (key == 'C') {
        playSound("d3event");
        if (d3EvCancels > 2) {
          if (d3St == D3_EVENT) d3.distance += 500;  // skipping a road event costs 500
          d3SaveNow();
          d3GoWalkAfter(false);
        }
        d3EvCancels++;
      }
      break;
    case D3_EVENTEND:  // A -> big village; C x4 skips without penalty
      if (key == 'A' || key == 'B') d3Go(D3_EVBIGVIL);
      else if (key == 'C') {
        playSound("d3event");
        if (d3EvCancels > 2) { d3.areaStatus[d3.area] = 2; d3SaveNow(); d3Go(D3_MAP); }
        d3EvCancels++;
      }
      break;
    case D3_EVSTART:  // shake gate: tap or any key adds one shake
      if (key == 'A' || key == 'B') {
        if (d3RsgActive && d3RsgEnergy > 0) { d3RsgEnergy--; playSound("dv1sel"); }
      }
      break;
    case D3_EVRUN:  // B mashes during the window
      if (d3EvWindow > 0 && key == 'B') d3EvPress++;
      break;
    case D3_EGGMASH:  // B mashes during the window
      if (d3EvWindow > 0 && (key == 'A' || key == 'B')) d3EvPress++;
      break;
    case D3_GAMEMENU:  // 2 items: 0 block shooter / 1 egg memory (index in d3MenuIdx)
      if (dir != 0) { playSound("dv1sel"); d3MenuIdx ^= 1; }
      else if (key == 'A') { playSound("dv1sel"); d3Go(d3MenuIdx == 0 ? D3_BLOCK : D3_EGGGAME); }
      else if (key == 'C') { playSound("dv1sel"); d3MenuIdx = 3; d3Go(D3_MENU); }
      break;
    case D3_BLOCK:
      if (dir != 0) { playSound("dv1sel"); d3BlSel = (d3BlSel + (dir > 0 ? 1 : 7)) % 8; }
      else if (key == 'C') { playSound("dv1sel"); d3BlRowSel ^= 1; }  // C: switch row
      else if (key == 'A') {  // fire the complementary piece
        if (d3BlProjX < 0) { d3BlProjX = 24; d3BlProjPiece = d3BlSel; playSound("d3col"); }
      }
      break;
    case D3_EGGGAME:
      if (d3EgPhase == 0 && key == 'A') { d3EgPhase = 1; d3EgPrep = true; d3EgA = 300; playSound("dv1sel"); }  // start -> 5s prep
      else if (d3EgPhase == 2) {
        if (dir != 0) { playSound("dv1sel"); d3EgSel = (d3EgSel + (dir > 0 ? 1 : 9)) % 10; }
        else if (key == 'A') {  // confirm this pick
          playSound("d3ok");
          d3EgPick[d3EgIdx++] = d3EgSel;
          if (d3EgIdx >= d3EgN) { d3EgPhase = 3; d3EgIdx = 0; d3EgA = 60; }
        }
      } else if (d3EgPhase == 3) { /* compare runs on the clock */ }
      if (key == 'C') { playSound("dv1sel"); d3MenuIdx = 3; d3Go(D3_GAMEMENU); }
      break;
    case D3_SCORE:
      if (d3ScMenu >= 2 && (key == 'A' || key == 'B' || key == 'C')) {
        playSound("dv1sel"); d3MenuIdx = 3; d3Go(D3_GAMEMENU);
      }
      break;
    default: break;
  }
}
void d3TapStep() {
  if (d3St == D3_WALK) d3StepAdd();
  else if (d3St == D3_READYGO) d3EnergyAdd();
  else if (d3St == D3_EVSTART && d3RsgActive && d3RsgEnergy > 0) { d3RsgEnergy--; playSound("dv1sel"); }
  else if (d3St == D3_EVRUN && d3EvWindow > 0) d3EvPress++;
  else if (d3St == D3_EGGMASH && d3EvWindow > 0) d3EvPress++;
}

// ---- rendering ----
void d3FrameBG(const char* hint) {
  uint16_t palette[3][3] = {{0xB613,0x2184,0x9D50},{0xC637,0x31A5,0xAD74},{0xD5F0,0x49C4,0xC54D}};
  bg = palette[theme][0]; ink = palette[theme][1]; ghost = palette[theme][2];
  canvas.fillSprite(bg);
  canvas.fillRect(16, 64, 224, 112, bg);
  canvas.fillRect(256, 0, 64, 240, 0x2124);
  canvas.setTextDatum(middle_center); canvas.setFont(&fonts::Font0); canvas.setTextSize(2);
  for (int i = 0; i < 3; i++) {
    canvas.fillCircle(288, 40 + i * 80, 20, 0x39E6); canvas.drawCircle(288, 40 + i * 80, 20, 0x5B29);
    canvas.setTextColor(0xE754); char k[2] = {(char)('A' + i), 0}; canvas.drawString(k, 288, 40 + i * 80);
  }
  canvas.setTextSize(1); canvas.setTextColor(ghost, bg); canvas.setTextDatum(top_left);
  canvas.drawString(hint, 16, 226);
}
void d3DrawMap(bool cursor) {
  int m = d3.map;
  d3Spr("spr_map_d3_v2", 0, 0, m);
  if (d3.areaStatus[3] == 0) d3Spr("spr_map_cover_final_d3_v2", d3MapPos[m][4][0], d3MapPos[m][4][1] - 3, m == 7 ? 0 : 1);
  for (int z = 0; z < 4; z++) {
    if (d3.areaStatus[z] == 2) d3Spr("spr_map_cover_d3_v2", d3MapPos[m][z + 1][0], d3MapPos[m][z + 1][1] - 3, 1);
    else if (z < 3 && cursor && d3MapCur == z && d3MapBlink) d3Spr("spr_map_cover_d3_v2", d3MapPos[m][z + 1][0], d3MapPos[m][z + 1][1] - 3, 0);
  }
  // player dot follows the manhattan replay (visual approximation: zone distance share)
  int zx = d3MapPos[m][d3.area + 1][0], zy = d3MapPos[m][d3.area + 1][1];
  int total = std::max(1, d3ZoneDistance(m, d3.area));
  int done = std::min(total, std::max(0, total - d3.distance));
  int nx = d3.px + (zx - d3.px) * done / total, ny = d3.py + (zy - d3.py) * done / total;
  d3Spr("spr_char_point_d3_v2", nx, ny, cursor && d3MapBlink ? 1 : 0);
}
void d3Render() {
  const char* hint = "A:OK B:NEXT(hold:-) C:BACK";
  if (d3St == D3_WALK) hint = "TAP: STEP  A: STATS B: MENU";
  else if (d3St == D3_BOOT && d3BootPhase < 3) hint = "A: START";
  else if (d3St == D3_BOOT && d3BootPhase == 3) hint = "B: NEXT  A: CONFIRM  C: REDO";
  else if (d3St == D3_EVOCHAR) hint = "B: TIER  A: STATS  C: BACK";
  else if (d3St == D3_MAP) hint = "B: ZONE  A: TRAVEL  C: BACK";
  else if (d3St == D3_BATTLE) hint = "A/B: FIGHT   C x4: RUN";
  else if (d3St == D3_BMENU) hint = d3BMenuIdx == 0 ? "A: CHARGE" : "B: ITEM  A: OK";
  else if (d3St == D3_READYGO) hint = "SHAKE/TAP: ENERGY";
  else if (d3St == D3_EVOMENU && d3EvoConfirm) hint = "WAIT...";
  else if (d3St == D3_BSWAP && !d3SwLocked) hint = "B: NEXT  A: CONFIRM";
  else if (d3St == D3_EVENT || d3St == D3_EGGEVENT) hint = "A/B: ENTER   C x4: SKIP";
  else if (d3St == D3_EVENTEND) hint = "A: VILLAGE   C x4: SKIP";
  else if (d3St == D3_EVSTART) hint = "SHAKE/TAP: SHAKE!";
  else if (d3St == D3_EVRUN || d3St == D3_EGGMASH) hint = "MASH B / TAP!";
  else if (d3St == D3_BLOCK) hint = "B: PIECE  C: ROW  A: FIRE";
  else if (d3St == D3_EGGGAME) hint = "B: EGG  A: CONFIRM";
  d3FrameBG(hint);
  switch (d3St) {
    case D3_BOOT: {
      if (d3BootPhase == 0) d3Spr("spr_start", 0, 0, d3BootAnim);
      else if (d3BootPhase == 1) d3Spr("spr_start_pop", 0, 0, d3BootAnim);
      else if (d3BootPhase == 2) { if (d3BootShow) d3Pose(d3BootSel, 0, 8, 1); }
      else if (d3BootPhase == 3) { d3Spr("spr_sel_start_d3_v2", 0, 0, 0); d3Pose(d3BootSel, 0, 8, 0); }
      else if (d3BootPhase == 4) { if (d3BootShow) d3Pose(d3.cur, 0, 8, 0); }
      else if (d3BootPhase == 5) d3Pose(d3.cur, 0, d3BootPosX, 0);
      else if (d3BootPhase >= 6) {
        if (d3BootShow) d3Pose(d3.cur, 0, 8, 0);
        else { d3Pose(d3.cur, 4, 8, 0); d3Spr("spr_happy", 24, 0, 0); }
      }
      break;
    }
    case D3_WALK:
      if (d3WalkHappy) {
        if (d3WalkAnim) d3Pose(d3.cur, 0, 8, 0, d3Idle());
        else { d3Pose(d3.cur, 4, 8, 0); d3Spr("spr_happy", 24, 0, 0); }
      } else if (d3WalkSad) {
        if (d3WalkAnim) d3Pose(d3.cur, 0, 8, 0, d3Idle());
        else d3Pose(d3.cur, 3, 8, 0);
      } else if (d3.defeat) {
        d3Pose(d3.cur, 3, 8, 0, d3Idle());
        if (d3WalkAnim) d3Spr("spr_defeat", 24, 0, 0);
      } else if (d3StepAnim > 0) {
        d3Pose(d3.cur, 2, 8, 0, d3Anim2());
      } else {
        d3Pose(d3.cur, 0, 8, 0, d3Idle());
      }
      break;
    case D3_MENU: d3Spr("spr_menu_d3_v2", 0, 0, d3MenuIdx); break;
    case D3_STATS:  // spr_menu_stats_d3_v1 carries all four label frames
      d3Spr("spr_menu_stats_d3_v1", 0, 0, d3StatsPage);
      if (d3StatsPage == 0) d3Num(d3.distance, 25, 8);
      else if (d3StatsPage == 1) d3Num(d3.steps, 25, 8);
      else if (d3StatsPage == 2) d3Num(d3.dpower, 21, 8);
      else {
        d3Num(d3.wins, 5, 0);
        d3Num(d3.battles, 26, 0);
        d3Num(d3.battles > 0 ? (d3.wins * 100 / d3.battles) : 0, 18, 8);
      }
      break;
    case D3_GALLERY: d3Spr("spr_menu_sel", 0, 0, 0); d3Pose(d3GalCur, 0, 8, 0, d3Idle()); break;
    case D3_EVOSEL: d3Spr("spr_menu_stats_sel_d3_v2", 0, 0, d3EvoSelIdx); break;
    case D3_EVOCHAR: {
      const D3Partner& p = d3Partners[d3.cur];
      d3Spr("spr_menu_sel", 0, 0, 0);
      d3Spr(p.evo[d3EvoCharIdx].spr, d3EvoCharIdx == 0 ? 8 : 4, 0, 0);
      break;
    }
    case D3_EVOEGG: {
      const D3Partner& p = d3Partners[d3.cur];
      d3Spr("spr_menu_sel", 0, 0, 0);
      int8_t egg = p.eggs[d3EvoEggIdx];
      d3Spr("spr_digimentals_v2", 8, 0, (egg >= 0 && d3.eggs[egg]) ? egg + 1 : 0);
      break;
    }
    case D3_EVOSTATS:
      d3Spr("spr_status_evo_d3_v1", 0, 0, 0);
      d3Num(d3EvoStatsHp, 23, 0);
      d3Num(d3EvoStatsAtk, 23, 8);
      break;
    case D3_EGGGAL:
      d3Spr("spr_menu_sel", 0, 0, 0);
      d3Spr("spr_digimentals_v2", 8, 0, d3.eggs[d3EggGalIdx] ? d3EggGalIdx + 1 : 0);
      break;
    case D3_MAP: d3DrawMap(true); break;
    case D3_MAPDIST:
      d3Spr("spr_menu_stats", 0, 0, 0);
      d3Num(d3MapDistVal, 25, 8);
      break;
    case D3_SWAPMAP: {  // obj_swap_map_d3_v2 Draw, segment by segment
      int c = d3SmCtr;
      int sid = d3SaveId[d3.cicle % 2][d3.mapOrder[d3.map]];
      int px2 = d3SmPos;
      if (c <= 8) {          // map blink (odd counters): map + area-4 cover + player dot
        if (c % 2 == 1) {
          d3Spr("spr_map_d3_v2", 0, 0, d3.map);
          d3Spr("spr_map_cover", d3MapPos[d3.map][4][0] - 1, d3MapPos[d3.map][4][1] - 1, 0);
          d3Spr("spr_char_point_d3_v2", d3.px, d3.py, 0);
        }
      } else if (c <= 15) {  // slower blink (even counters)
        if (c % 2 == 0) {
          d3Spr("spr_map_d3_v2", 0, 0, d3.map);
          d3Spr("spr_map_cover", d3MapPos[d3.map][4][0] - 1, d3MapPos[d3.map][4][1] - 1, 0);
          d3Spr("spr_char_point_d3_v2", d3.px, d3.py, 0);
        }
      } else if (c <= 47) d3Pose(sid, 2, 32 + px2, 0, c % 2);          // 16..47: runs in facing left, to the FAR-LEFT edge
      else if (c <= 59) d3Pose(sid, 5, 0, 0, (c / 2) % 2, true);        // 48..59: turned right at x=0, firing stance
      else if (c <= 76) {                                               // 60..76: its OWN attack flies left -> right
        d3Spr("spr_attack_run_d3_v1", 16 + px2, 0, 0);
        d3Pose(sid, 5, 0, 0, 1, true);
      } else if (c == 77) d3Pose(sid, 5, 0, 0, 1, true);
      else if (c == 78) { d3Pose(sid, 5, 0, 0, 1, true); d3Spr("spr_happy", 24, 0, 0); }
      else if (c == 79) d3Pose(sid, 5, 0, 0, 0, true);
      else if (c <= 96) {                                               // 80..96: the counterattack flies right -> left
        d3Spr("spr_attack_run_d3_v2", 32 + px2, 0, 0);
        d3Pose(sid, 5, 0, 0, 0, true);
      } else if (c <= 105) d3Spr("spr_attack_d3_v1", 0, 0, c % 2);      // 97..105: impact at the digimon
      else if (c <= 107) d3Pose(sid, 3, 0, 0, 0);                       // falls at the far left
      else if (c <= 116) { if (c % 2) d3Pose(sid, 3, 0, 0, 0); }
      else if (c <= 142) d3Pose(d3.cur, 2, 32 + px2, 0, c % 2);
      break;
    }
    case D3_EVENT: case D3_EGGEVENT: case D3_EVENTEND:
      if (d3Ev2Show) d3Spr(d3St == D3_EVENTEND ? "spr_alert" : "spr_event", 0, 0, 0);
      d3Pose(d3.cur, 0, 8, 0, d3Idle());
      break;
    case D3_EVSTART: {  // ready-set-go gate + energy digits
      if (d3RsgMenu == 0) d3Pose(d3.cur, 2, d3RsgPos, 0, d3Anim2());
      else if (d3RsgMenu == 1) {
        d3Spr("spr_ready_set_go", 0, 0, d3RsgImg);
        d3Pose(d3.cur, d3RsgImg == 0 ? 5 : 0, 25, 0, 0);
        if (d3RsgActive) d3Num(d3RsgEnergy, 25, 8);
      } else d3Pose(d3.cur, 2, d3RsgPos + 8, 0, d3Anim2());
      break;
    }
    case D3_EVRECOVER: {  // new partner walks in from the right
      if (d3EvChar >= 0) d3Pose(d3EvChar, d3Ev2Ctr < 24 ? 2 : 4, std::min(8, -16 + d3Ev2Ctr), 0, d3Anim2(), true);
      break;
    }
    case D3_EVRUN: {  // thief chase
      const char* villain[3] = {"spr_blackwargreymon_v2", "spr_arukerimon", "spr_mummymon"};
      if (d3Ev2Ctr < 24) d3Spr(villain[d3EvFriendId], -24 + d3Ev2Ctr, 0, 0, true);
      else if (d3EvWindow > 0) {
        d3Spr("spr_push_d3_v1", 0, 0, 0);
        d3Num(d3EvPress, 25, 8);
        int arrows = std::min(4, d3EvPress / 10);
        for (int i = 0; i < arrows; i++) d3Spr("spr_attack_run_d3_v1", 2 + i * 8, 12, 0);
      } else if (d3Ev2Ctr >= 100) {
        if (d3EvPress > 40) { d3Pose(d3.cur, 4, 8, 0, 0); d3Spr("spr_happy", 24, 0, 0); }
        else d3Spr("spr_steal_d3_v2", 0, 0, 0);
      }
      break;
    }
    case D3_EVVILLAGE: {  // helper brings an egg
      const char* helpers[7] = {"spr_koromon","spr_tsunomon","spr_tanemon","spr_pukamon","spr_mochimon","spr_yokomon","spr_gummymon"};
      d3Spr("spr_village_d3_v2", 0, 0, 0);
      if (d3Ev2Ctr >= 5 && d3Ev2Ctr < 23) d3Spr(helpers[d3EvFriendId], std::min(16, -8 + (d3Ev2Ctr - 5)), 0, 0);
      if (d3Ev2Ctr >= 10 && d3Ev2Ctr < 13) { d3Spr("spr_menu_stats_d3_v1", 0, 0, 2); d3Num(d3.dpower, 21, 8); }
      if (d3Ev2Ctr >= 18 && d3Ev2Ctr < 23) d3Spr("spr_digimentals_v2", 8, 0, d3EvChar + 1);
      if (d3Ev2Ctr >= 23 && d3Ev2Ctr < 40) { d3Spr(helpers[d3EvFriendId], 16, 0, 0); d3Spr("spr_digimentals_v2", 24, 0, d3EvChar + 1); }
      break;
    }
    case D3_EVFRIEND: {  // andromon / saberleomon heals us
      const char* fr[2] = {"spr_andromon", "spr_saberleomon"};
      int c = d3Ev2Ctr;
      if (c < 12) d3Spr(fr[d3EvFriendId], -24 + c * 2, 0, 0, true);
      else if (c < 45) { d3Spr(fr[d3EvFriendId], 0, 0, 0, true); if (c % 12 < 6) d3Spr("spr_call_d3_v1", 16, 0, c < 30 ? 0 : 1); }
      else if (c < 76) d3Spr(fr[d3EvFriendId], 0, std::min(0, -(c - 45) / 4), 0, true);
      else { d3Pose(d3.cur, 4, 8, 0, 0); d3Spr("spr_happy", 24, 0, 0); }
      break;
    }
    case D3_EVBIGVIL: {  // big village: helpers + dpower panel + egg
      d3Spr("spr_village_d3_v2", 0, 0, 0);
      if (d3Ev2Ctr < 37) { for (int i = 0; i < 4; i++) d3Spr("spr_koromon", std::min(28, -8 + d3Ev2Ctr * 2) - i * 7, 0, 0); }
      else if (d3Ev2Ctr < 48) { d3Spr("spr_menu_stats_d3_v1", 0, 0, 2); d3Num(d3.dpower, 21, 8); }
      else if (d3Ev2Ctr < 58) { d3Pose(d3.cur, 4, 8, 0, 0); d3Spr("spr_happy", 24, 0, 0); }
      else if (d3Ev2Ctr < 63) d3Spr("spr_digimentals_v2", 8, 0, d3EvChar + 1);
      break;
    }
    case D3_BONUS:
      d3Spr("spr_bonus_dpower_d3_v1", 0, 0, 0);
      if (d3Ev2Ctr >= 6 && d3Ev2Ctr < 8) d3Num(d3.dpower, 25, 8);
      break;
    case D3_FRIENDFIGHT: {  // helper one-shots the enemy
      const char* fr[2] = {"spr_andromon", "spr_saberleomon"};
      int c = d3Ev2Ctr;
      if (c < 13) { if (d3Ev2Ctr % 2 == 0) d3Spr("spr_blackscreen", 0, 0, 0); }
      else if (c < 21) d3Spr(fr[d3.helper < 0 ? 0 : d3.helper], 0, std::min(0, -16 + (c - 13) * 4), 0);
      else if (c < 85) { d3Spr(fr[d3.helper < 0 ? 0 : d3.helper], 0, 0, 1); d3Spr("spr_attack_d3", std::max(0, 16 - (c - 21)), 0, 2); }
      else if (c < 87) { d3Spr("spr_hp_d3_v1", 0, 0, 0, true); d3Spr(d3Enemies[d3EnemyId], 16, 0, 0); }
      else d3Spr("spr_attack_d3_v1", 0, 0, c % 2);
      break;
    }
    case D3_EGGMASH: {  // unidentified egg + mash counter
      if (d3Ev2Ctr < 7) { if (d3Ev2Ctr % 2 == 0) d3Spr("spr_digimentals_v2", 8, 0, 0); }
      else if (d3EvWindow > 0) {
        d3Spr("spr_digimentals_v2", 8, 0, 0);
        d3Num(d3EvPress, 25, 8);
        int hits = std::min(4, (d3EvPress + 5) / 10);
        for (int i = 0; i < hits; i++) d3Spr("spr_happy", 0 + i * 8, 10, 0);
      } else {
        d3Spr("spr_digimentals_v2", 8, 0, (d3EvChar & 0x80) ? (d3EvChar & 0x7F) + 1 : 0);
      }
      break;
    }
    case D3_GAMEMENU: d3Spr("spr_game_menu_d3_v2", 0, 0, d3MenuIdx); break;
    case D3_BLOCK: {  // two rows approach; player piece on the right
      d3Spr("spr_game_line_d3_v2", 0, 0, 0);
      for (int r = 0; r < 2; r++) {
        int y = r * 8;
        d3Spr("spr_game_piece_d3_v2", 8 + d3BlOff[r], y, d3BlRow[r], true);
      }
      d3Spr("spr_game_piece_d3_v2", 24, d3BlRowSel * 8, d3BlSel);
      if (d3BlProjX >= 0) d3Spr("spr_game_piece_d3_v2", d3BlProjX, d3BlRowSel * 8, d3BlProjPiece);
      if (d3BlFlash) d3Spr("spr_happy", 8 + d3BlOff[d3BlRowSel], d3BlRowSel * 8, 0);
      break;
    }
    case D3_EGGGAME: {
      if (d3EgPhase == 0) d3Spr("spr_push_d3_v1", 0, 0, 0);
      else if (d3EgPhase == 1) {
        if (d3EgPrep) d3Spr("spr_ready_go_d3_v1", 0, 0, 0);
        else if (d3EgIdx < d3EgN) { d3Spr("spr_digimentals_v2", 8, 0, d3EgSeq[d3EgIdx] + 1); d3Num(d3EgIdx + 1, 25, 8); }
      } else if (d3EgPhase == 2) {
        d3Spr("spr_digimentals_v2", 0, 0, d3EgSel + 1);
        d3Num(d3EgIdx + 1, 25, 8);
        if (d3Frames % 30 < 15) d3Spr("spr_char_point_d3_v2", 26, 4, 1);
      } else {
        if (d3EgIdx < d3EgN) {
          bool hit = d3EgSeq[d3EgIdx] == d3EgPick[d3EgIdx];
          d3Spr("spr_digimentals_v2", 0, 0, d3EgPick[d3EgIdx] + 1);
          d3Spr(hit ? "spr_happy" : "spr_defeat", 24, 0, 0);
        } else { d3Spr("spr_menu_stats_d3_v1", 0, 0, 0); d3Num(d3EgScore, 25, 8); }
      }
      break;
    }
    case D3_SCORE: {
      if (d3ScMenu == 0) {
        if (d3ScVal >= 40 && d3ScFrom == 0) d3Spr("spr_score_d3_v2", 0, 0, 1);
        else { d3Spr("spr_score_d3_v2", 0, 0, 0); d3Num(d3ScVal, 25, 8); }
      } else { d3Spr("spr_menu_stats_d3_v1", 0, 0, 0); d3Num(d3.distance, 25, 8); }
      break;
    }
    case D3_SWAPFINAL: {  // six partners file in, kuramon flashes
      int c = d3SmCtr;
      d3Spr("spr_map_d3_v2", 0, 0, d3.map);
      if (c < 16) { if ((c / 3) % 2 == 0) d3DrawMap(false); }
      else if (c < 113) {
        for (int i = 0; i < 6; i++) {
          int id = (d3.cicle % 2 == 0) ? 6 + i : i;
          int x = std::min(0, -40 + (c - 16) * 2) + (5 - i) * 6;
          if (x > -16) d3Pose(id, 2, x, 0, d3Anim2(), true);
        }
      } else if (c < 124) { d3Pose(d3.cur, 4, 8, 0, 0); d3Spr("spr_happy", 24, 0, 0); }
      else if (c < 146) { if ((c / 4) % 2 == 0) d3Spr("spr_kuramon", 24, 0, 0, true); }
      else if (c < 171) d3Pose(d3.cur, 2, std::max(0, 8 - (c - 146) / 3), 0, d3Anim2());
      break;
    }
    case D3_UNLOCKFA: {  // zone-4 sweep
      d3Spr("spr_map_d3_v2", 0, 0, d3.map);
      for (int z = 0; z < 3; z++) if (d3.areaStatus[z] == 2) d3Spr("spr_map_cover_d3_v2", d3MapPos[d3.map][z + 1][0], d3MapPos[d3.map][z + 1][1] - 3, 1);
      int frame = (d3FinCtr >= 42) ? (d3FinCtr % 2) : 1;
      d3Spr("spr_map_cover_final_d3_v2", d3MapPos[d3.map][4][0], d3MapPos[d3.map][4][1] - 3, d3.map == 7 ? (frame ^ 1) : frame);
      break;
    }
    case D3_ENDMAP: {  // farewell: rescue target walks away
      int sid = d3SaveId[d3.cicle % 2][d3.mapOrder[d3.map]];
      if (d3FinCtr < 24) d3Pose(sid, 2, std::max(-16, 8 - d3FinCtr), 0, d3Anim2());
      else if (d3FinCtr < 83) { d3Pose(sid, 0, -8, 0, 0); d3Pose(d3.cur, 0, 16, 0, 0); if (d3FinCtr % 20 < 10) d3Spr("spr_call_d3_v1", 12, 0, 0); }
      else d3Pose(d3.cur, 2, std::min(8, -8 + (d3FinCtr - 83) / 2), 0, d3Anim2());
      break;
    }
    case D3_ENDMAPT: {  // Terriermon farewell
      if (d3FinCtr < 24) d3Pose(12, 2, std::max(-16, 8 - d3FinCtr), 0, d3Anim2());
      else if (d3FinCtr < 57) { d3Pose(12, 0, 0, 0, 0); d3Pose(d3.cur, 4, 16, 0, 0); }
      else if (d3FinCtr < 91) d3Pose(12, 2, std::max(-16, 0 - (d3FinCtr - 57) / 2), 0, d3Anim2());
      else { d3Pose(12, 4, -8, 0, 0); d3Spr("spr_happy", 0, 0, 0); }
      break;
    }
    case D3_SAVECHAR: {  // walk to the fallen partner, revive, celebrate
      int sid = d3SaveId[d3.cicle % 2][d3.mapOrder[d3.map]];
      if (d3FinCtr < 17) d3Pose(d3.cur, 2, std::max(0, 8 - d3FinCtr / 2), 0, d3Anim2());
      else if (d3FinCtr < 34) { d3Pose(d3.cur, 2, std::min(8, (d3FinCtr - 17) / 2), 0, d3Anim2()); d3Pose(sid, 3, 16, 0, 0, true); }
      else if (d3FinCtr < 50) { d3Pose(d3.cur, 0, 8, 0, 0); d3Pose(sid, d3FinCtr < 42 ? 3 : 0, 16, 0, 0, true); }
      else { d3Pose(d3.cur, 4, 8, 0, 0); d3Pose(sid, 4, 16, 0, 0, true); d3Spr("spr_happy", 24, 0, 0); }
      break;
    }
    case D3_SAVETERRIER: {  // Wendimon rises away
      if (d3FinCtr <= 12 || d3FinCtr % 2 == 0) d3Spr("spr_wendimon", 24, std::min(0, -(std::max(0, d3FinCtr - 12) * 2)), 0, true);
      break;
    }
    case D3_ENDGAME: {  // diaboromon falls -> partner parade -> END card
      int c = d3FinCtr;
      if (c < 8) { if (c % 2 == 0) d3Spr("spr_diaboromon", 8, 0, 0); }
      else if (c < 24) d3Spr("spr_ani_baihu_defeat", 0, 0, (c - 8) % 14);
      else if (c < 318) {
        for (int i = 0; i < 8; i++) {
          int id = (d3.cicle % 2 == 0) ? i % 6 : 6 + i % 6;
          int x = 8 + i * 16 - (c - 24);
          if (x > -16 && x < 32) d3Pose(id, ((c / 8) % 2) ? 0 : 4, x, 0, 0);
        }
      } else if (c < 362) d3Spr("spr_end_d3_v2", 0, 0, (c / 12) % 2);
      break;
    }
    case D3_STARTTERRIER:  // injured Terriermon crawls in
      if (d3FinCtr <= 24 || d3FinCtr % 2 == 1) d3Pose(12, 3, -16 + d3FinCtr, 0, 0, true);
      break;
    case D3_SOON: centerText("D3 STAGE 5", 5); centerText("COMING", 10); break;
    case D3_BATTLE:  // alert blink + partner attack pose
      if (d3AlertAnim2) d3Spr("spr_alert", 0, 0, 0);
      d3Pose(d3.cur, 5, 8, 0, d3AlertAnim ? 1 : 0);
      break;
    case D3_BSTART: {
      const char* es = d3BossEvoSpr ? d3BossEvoSpr : d3Enemies[d3EnemyId];
      if (d3BsAnim) {
        if (d3Enemy24) d3Spr(es, 8 + d3BsX, d3BsY, d3BsImg, true);
        else d3Spr(es, 12, 0, d3BsImg, true);
      }
      break;
    }
    case D3_BMENU: d3Spr("spr_battle_menu_d3_v2", 0, 0, d3BMenuIdx); break;
    case D3_EGGSMENU: {
      d3Spr("spr_menu_sel", 0, 0, 0);
      int8_t e = d3Partners[d3.cur].eggs[d3EggsMenuIdx];
      d3Spr("spr_digimentals_v2", 8, 0, (e >= 0 && d3EggsSnap[e]) ? e + 1 : 0);
      break;
    }
    case D3_EVOMENU: {
      const D3Partner& p = d3Partners[d3.cur];
      if (d3EvoConfirm) {  // cost panel (spr_menu_stats_d3_v1 frame 2 = D-POWER)
        d3Spr("spr_menu_stats_d3_v1", 0, 0, 2);
        d3Num(d3.dpower, 21, 8);
      } else {
        d3Spr("spr_menu_sel", 0, 0, 0);
        d3Spr(p.evo[d3EvoMenuIdx].spr, 4, 0, 0);
      }
      break;
    }
    case D3_READYGO: {
      d3Spr("spr_ready_go_d3_v1", 0, 0, d3ReadyImg);
      if (d3ReadyImg == 2) d3Num(d3Energy * 10, 25, 8);
      else {  // charge meter like the dv1 app (firmware extra)
        for (int i = 0; i < 10 && i < d3Energy; i++) pixel(4 + i * 3, 14, ink);
      }
      break;
    }
    case D3_FIGHT: {
      const D3Partner& p = d3Partners[d3.cur];
      const char* mine = d3CurArmor ? p.armor[d3CurArmor - 1].spr : p.evo[d3CurEvo].spr;
      bool mineAtk = d3AtkPow[d3Energy][d3FTurns % 4];
      bool eneAtk = d3AtkPow[d3FEneEnergy][d3FTurns % 4];
      int mA = std::min(3, d3MineAtk - 1), eA = std::min(3, d3EnemyAtk - 1);
      const char* es = d3Enemies[d3EnemyId];
      if (d3FTurn == 0) {  // my charge
        d3Spr(mine, (d3CurArmor == 0 && d3CurEvo == 0) ? 4 : 0, 0, d3FAnim ? 1 : 0);
        d3Spr("spr_hp_d3_v1", 24, 0, d3MineHp);
      } else if (d3FTurn == 1) {  // enemy charge
        d3Spr(es, d3Enemy24 ? 8 : 12, 0, d3FAnim ? 1 : 0, true);
        d3Spr("spr_hp_d3_v1", 0, 0, d3EnemyHp, true);
      } else if (d3FTurn == 2) {  // clash
        if (mineAtk) {
          if (d3FMineStop) { if (!d3FHidden) { d3Spr("spr_collision_d3_v1", 16, 0); if (mA >= 1) d3Spr("spr_collision_d3_v1", 16, 8); } }
          else d3Spr("spr_attack_d3", 24 - d3FPos, 0, mA);
        } else if (!d3FHidden) d3Spr("spr_collision_d3_v1", 24, 0);
        if (eneAtk) {
          if (d3FEnemyStop) { if (!d3FHidden) { d3Spr("spr_collision_d3_v1", 7, 0); if (eA >= 1) d3Spr("spr_collision_d3_v1", 7, 8); } }
          else d3Spr("spr_attack_d3", -8 + d3FPos, 0, eA, true);
        } else if (!d3FHidden) d3Spr("spr_collision_d3_v1", 0, 0);
      } else if (d3FTurn == 3) {  // I take the hit
        if (d3FHit) d3Spr("spr_attack_d3_v1", 0, 0, d3FAnim ? 1 : 0);
        else d3Spr(mine, (d3CurArmor == 0 && d3CurEvo == 0) ? 4 : 0, 0, 0);
        d3Spr("spr_hp_d3_v1", 24, 0, d3MineHp);
      } else {  // enemy takes the hit
        if (d3FHit) d3Spr("spr_attack_d3_v1", 8, 0, d3FAnim ? 1 : 0);
        else d3Spr(es, d3Enemy24 ? 8 : 12, 0, 0, true);
        d3Spr("spr_hp_d3_v1", 0, 0, d3EnemyHp, true);
      }
      break;
    }
    case D3_TOWER: {  // siege: our wave vs the tower + hp bar
      const D3Partner& p = d3Partners[d3.cur];
      const char* mine = d3CurArmor ? p.armor[d3CurArmor - 1].spr : p.evo[d3CurEvo].spr;
      if (d3FinCtr % 12 >= 6) {  // wave flight half-phase
        d3Spr(mine, d3CurArmor ? 8 : 16, 0, 0);
        d3Spr("spr_attack_d3_transparent", 16 - (d3FinCtr % 6) * 4, 0, d3CurArmor ? 1 : 0);
      } else {  // tower + hp bar
        d3Spr("spr_dark_tower", 8, 0, d3FinCtr % 12 < 3 ? 1 : 0);
        d3Spr("spr_hp_d3_v1", 0, 0, d3EnemyHp, true);
      }
      break;
    }
    case D3_EVCHAMP: case D3_EVULT2: case D3_EVMEGA: case D3_EVSM1: case D3_EVSM2: {
      // shared cutscene: logo -> old-form blink -> evo stream -> new form
      const D3Partner& p = d3Partners[d3.cur];
      int c = d3EvCtr;
      int newTier = (d3St == D3_EVCHAMP) ? 1 : (d3St == D3_EVULT || d3St == D3_EVULT2) ? 2 : (d3St == D3_EVMEGA) ? 3 : 4;
      if (c < 12) d3Spr("spr_evo_d3_v1", 0, 0, c % 12);
      else if (c < 24) { if (c % 2 == 0) d3Spr(d3CurEvo ? p.evo[d3CurEvo].spr : p.pose[0], 8, 0, 0); }
      else if (c < 56) d3Spr("spr_evo_animation", 0, 0, (c - 24) % 38);
      else if (c < 68) d3Spr(p.evo[newTier].spr, 4, -8 + (c - 56), 0);  // rises into place
      else d3Spr(p.evo[newTier].spr, 4, 0, 0);
      break;
    }
    case D3_EVULT: {  // DNA fusion: partner walks in, both rise, fusion form lands
      const D3Partner& p = d3Partners[d3.cur];
      const D3Partner& mate = d3Partners[5 - d3.cur];
      int c = d3EvCtr;
      if (c < 8) d3Spr(mate.pose[2], -16 + c * 2, 0, 0);
      else if (c < 11) { d3Spr(mate.pose[2], 16, 0, 0); d3Spr(p.pose[0], 8, 0, 0); }
      else d3Spr(p.evo[2].spr, 4, 0, 0);
      break;
    }
    case D3_EVEGG: {  // armor: logo -> egg blink -> walk-in -> armor form
      const D3Partner& p = d3Partners[d3.cur];
      const D3Armor& a = p.armor[d3CurArmor - 1];
      int c = d3EvCtr;
      if (c < 12) d3Spr("spr_evo_d3_v1", 0, 0, c % 12);
      else if (c < 29) { if (c % 2 == 0) d3Spr("spr_digimentals_v2", 8, 0, a.egg + 1); }
      else if (c < 53) d3Spr(p.pose[2], 32 - (c - 29), 0, 0);
      else d3Spr(a.spr, 0, 0, 0);
      break;
    }
    case D3_BSWAP:
      if (!d3SwLocked) d3Spr("spr_menu_sel", 0, 0, 0);
      if (d3SwAnim && d3PartySnap[d3SwIdx]) d3Pose(d3SwIdx, 5, 8, 0, d3SwSprite);
      break;
    case D3_EVOENEMY: {  // enemy evolves: old flashes, new form appears
      if (d3FinCtr < 12) { if (d3FinCtr % 2 == 0) d3Spr(d3Enemies[d3PrevEnemyId()], 8, 0, 0, true); }
      else { if (d3FinCtr % 2 == 0) d3Spr(d3Enemies[d3EnemyId], 8, 0, 0, true); }
      break;
    }
    case D3_EVOBATTLE: {  // partner story evolution (rookie -> champion -> ultimate)
      const D3Partner& p = d3Partners[d3PrevEnemyId() >= 0 ? d3SaveId[d3.cicle % 2][d3.mapOrder[d3.map]] : 0];
      int c = d3FinCtr;
      if (c < 8) { if (c % 2 == 0) d3Spr(d3BossEvoSpr ? d3BossEvoSpr : d3Enemies[d3EnemyId], 8, 0, 1, true); }
      else if (c < 20) d3Spr(p.pose[0], -24 + (c - 8) * 2, 0, 0);
      else if (c < 30) d3Spr(p.evo[1].spr, 4, 0, 0);
      else d3Spr(p.evo[2].spr, 4, 0, 0);
      break;
    }
    case D3_FINB: d3Pose(d3.cur, 0, d3FinX, 0, 0); break;
    case D3_FIND: {
      const D3Partner& p = d3Partners[d3.cur];
      int tier = (d3FinCtr <= 7 && d3FinCtr % 2 == 1) ? d3CurEvo : 0;
      d3Spr(tier ? p.evo[tier].spr : p.pose[0], tier ? 4 : 8, 0, 0);
      if (d3FinCtr > 3 && d3FinCtr % 2 == 0) d3Spr("spr_evo_filter", 0, 0, 0);
      break;
    }
    case D3_FINE: {
      const D3Partner& p = d3Partners[d3.cur];
      const char* mine = d3CurArmor ? p.armor[d3CurArmor - 1].spr : p.pose[0];
      int c = d3FinCtr;
      if (c < 12) {  // armor form / egg alternate
        if (c % 2 == 0) d3Spr(mine, 0, 0, 0);
        else d3Spr("spr_digimentals_v2", 8, 0, d3FinEggIdx + 1);
      } else if (c < 44) {  // walk-off; broken egg shows the burst
        if (d3FinEggBreak) d3Spr("spr_attack_d3_v1_small", 32 - (c - 12), 0, 0);
        else d3Spr("spr_digimentals_v2", 32 - (c - 12), 0, d3FinEggIdx + 1);
        d3Spr(d3FinEggBreak && c > 30 ? p.pose[3] : p.pose[2], std::max(0, 16 - (c - 12) / 2), 0, 0);
      } else {
        d3Spr(d3FinEggBreak ? p.pose[3] : p.pose[2], 0, 0, 0);
      }
      break;
    }
    case D3_FINWT: {  // tower crumbles
      int c = d3FinCtr;
      d3Spr("spr_dark_tower", 8, std::min(0, -16 + c / 2), 0);
      if (c < 18 && c % 2 == 0) d3Spr("spr_happy", 16, 0, 0);
      if (c >= 9) d3Spr("spr_tower_cover_d3_v2", 8, c / 2, c % 2);
      break;
    }
    case D3_FINLT: {  // Guardromon counterattack
      int c = d3FinCtr;
      d3Spr("spr_guardromon", 0, 0, c < 20 ? 0 : (c % 2), true);
      if (c >= 15 && c < 60) d3Spr("spr_attack_d3", ((c - 15) % 12) * 3, 0, 1, true);
      else if (c >= 60) d3Spr("spr_attack_d3_v1", 8, 0, c % 4);
      break;
    }
    case D3_TSTART: {  // dark tower rises
      int c = d3FinCtr;
      d3Spr("spr_dark_tower", 8, std::max(0, 16 - c * 2), c % 2);
      break;
    }
    case D3_TDEST: {  // wrecked tower
      d3Spr("spr_dark_tower", 8, 0, 0);
      if (d3FinCtr % 2 == 1) d3Spr("spr_tower_cover_d3_v2", 8, 0, 1);
      break;
    }
  }
  canvas.pushSprite(0, 0);
}

// ---- serial commands: d3 <cmd> ----
void d3Command(String s) {
  s.trim();
  if (s == "state") {
    Serial.printf("D3 {\"char\":%d,\"evo\":%d,\"distance\":%ld,\"steps\":%ld,\"dpower\":%ld,\"wins\":%ld,\"battles\":%ld,\"map\":%d,\"area\":%d,\"status\":[%d,%d,%d,%d],\"cicle\":%d,\"start\":%s,\"state\":%d,\"st\":\"%s\",\"battle\":%d,\"event\":%d,\"px\":%d,\"py\":%d,\"bmIdx\":%d,\"curEvo\":%d,\"armor\":%d,\"mHp\":%d,\"eHp\":%d,\"energy\":%d,\"fT\":%d,\"fN\":%d,\"fPos\":%d,\"fA0\":%d,\"fA1\":%d,\"fA2\":%d,\"fA3\":%d,\"fHc\":%d,\"rsgM\":%d,\"rsgP\":%d,\"rsgA\":%d,\"rsgE\":%d,\"rsgAct\":%d,\"defeat\":%d,\"helper\":%d,\"readyA\":%d,\"readyImg\":%d,\"isTower\":%d,\"evoIdx\":%d,\"bootP\":%d,\"bootA\":%d,\"bootT\":%d,\"screenOff\":%d}\n",
      d3.cur, d3.evoLevel, (long)d3.distance, (long)d3.steps, (long)d3.dpower, (long)d3.wins, (long)d3.battles,
      d3.map, d3.area, d3.areaStatus[0], d3.areaStatus[1], d3.areaStatus[2], d3.areaStatus[3],
      d3.cicle, d3.start ? "true" : "false", (int)d3St, d3StateNames[(int)d3St],
      d3BattleStart ? 1 : 0, d3EventStart ? 1 : 0, d3.px, d3.py,
      d3BMenuIdx, d3CurEvo, d3CurArmor, d3MineHp, d3EnemyHp, d3Energy,
      d3FTurn, d3FTurns, d3FPos, d3FA0, d3FA1, d3FA2, d3FA3, d3FHitCtr,
      d3RsgMenu, d3RsgPos, d3RsgA, d3RsgEnergy, d3RsgActive ? 1 : 0, d3.defeat ? 1 : 0, (int)d3.helper,
      d3ReadyA, d3ReadyImg, d3IsTower ? 1 : 0, d3EvoMenuIdx,
      d3BootPhase, d3BootAnim, d3BootTimer, screenOff ? 1 : 0);
  } else if (s.startsWith("step")) {
    long n = s.length() > 4 ? s.substring(5).toInt() : 1;
    if (n < 1) n = 1; if (n > 100000) n = 100000;
    for (long i = 0; i < n; i++) d3StepAdd();
    d3SaveNow();
    Serial.printf("D3 steps=%ld distance=%ld dpower=%ld battle=%d event=%d\n",
      (long)d3.steps, (long)d3.distance, (long)d3.dpower, d3BattleStart ? 1 : 0, d3EventStart ? 1 : 0);
  } else if (s == "reset") {
    Preferences p; p.begin("d3-save", false); p.clear(); p.end();
    d3Defaults(); d3LastSave = d3; d3Pause = false;
    d3St = D3_BOOT; d3BootPhase = 0; d3BootAnim = 0; d3BootTimer = 30; d3BootShow = false;
    d3BootSel = 0;
    Serial.println("D3 reset");
  } else if (s == "walk") {  // QA/promo: skip the boot chain straight to the walk state
    d3.start = false; d3Go(D3_WALK); Serial.println("D3 walk");
  } else if (s == "cheat") {
    d3.dpower = 99;
    d3.evoLevel = 4;   // debug Q parity: unlock every evolution tier
    d3.defeat = false;  // debug W parity: clear the defeat freeze
    for (int i = 0; i < 13; i++) { d3.unlocked[i] = true; d3.party[i] = i != 12; }
    for (int i = 0; i < 11; i++) d3.eggs[i] = true;
    Serial.println("D3 cheat applied");
  } else if (s == "autorun") { d3Autorun = !d3Autorun; d3AutoT = d3Frames; Serial.printf("D3 autorun=%s\n", d3Autorun ? "on" : "off"); }
  else if (s.startsWith("sens")) {
    float v = s.length() > 4 ? s.substring(5).toFloat() : 0.5f;
    if (v < 0.1f) v = 0.1f; if (v > 2.0f) v = 2.0f;
    d3Sens = v;
    Preferences p; p.begin("digipocket", false); p.putFloat("d3sens", v); p.end();
    Serial.printf("D3 sens=%.2f\n", v);
  }
  else if (s.startsWith("anim")) {
    String rest = s.length() > 5 ? s.substring(5) : String(""); rest.trim();
    if (rest.length()) {
      int sp = rest.indexOf(' ');
      int a = rest.toInt();
      int b = sp > 0 ? rest.substring(sp + 1).toInt() : 0;
      if (a >= 1 && a <= 240) d3IdleDiv = a;
      if (b >= 1 && b <= 240) d3StepDiv = b;
      Preferences p; p.begin("digipocket", false);
      p.putInt("d3idle", d3IdleDiv); p.putInt("d3step", d3StepDiv); p.end();
    }
    Serial.printf("D3 anim idle=%df (%.1fHz) step=%df (%.1fHz)\n", d3IdleDiv, 60.0f / d3IdleDiv, d3StepDiv, 60.0f / d3StepDiv);
  } else if (s == "pause") { d3Pause = true; Serial.printf("D3 pause=1 state=%s\n", d3StateNames[(int)d3St]); }
  else if (s == "run") { d3Pause = false; Serial.printf("D3 pause=0 state=%s\n", d3StateNames[(int)d3St]); }
  else if (s.startsWith("tap")) {  // serial equivalent of a centre-LCD tap
    long n = s.length() > 4 ? s.substring(4).toInt() : 1;
    if (n < 1) n = 1; if (n > 500) n = 500;
    for (long i = 0; i < n; i++) d3TapStep();
    Serial.printf("D3 tap=%ld energy=%d steps=%ld\n", n, d3Energy, (long)d3.steps);
  } else if (s.startsWith("adv")) {
    long n = s.substring(4).toInt();
    if (n < 0) n = 0; if (n > 100000) n = 100000;
    for (long i = 0; i < n; i++) d3Frame();
    Serial.printf("D3 adv=%ld frame=%lu state=%s\n", n, (unsigned long)d3Frames, d3StateNames[(int)d3St]);
  } else if (s == "sleep" || s == "wake") {
    screenOff = (s == "sleep");
    M5.Display.setBrightness(screenOff ? 0 : (brightness + 1) * 63);
    lastInput = millis();
    Serial.printf("D3 screen %s\n", screenOff ? "off" : "on");
  } else if (s.startsWith("warp")) {  // QA: jump to a zone of the current map
    int z = s.length() > 5 ? s.substring(5).toInt() : 0;
    z = std::max(0, std::min(3, z));
    d3.area = z;
    d3.distance = d3ZoneDistance(d3.map, z);
    d3BattleStart = d3EventStart = false;
    d3SaveNow();
    const char* znames[4] = {"tower", "event", "miniboss", "boss"};
    Serial.printf("D3 warp zone=%d(%s) distance=%ld\n", z, znames[d3.zoneType[d3.map][z]], (long)d3.distance);
  } else if (s.startsWith("map ")) {  // QA: jump to a map (the finale opens its cutscene)
    int m = s.substring(4).toInt();
    m = std::max(0, std::min(7, m));
    d3.map = m; d3.area = 0; d3.towerGone = false; d3.boost = false;
    for (int i = 0; i < 4; i++) d3.areaStatus[i] = (i == 3) ? 0 : 1;
    d3.px = d3MapPos[m][0][0]; d3.py = d3MapPos[m][0][1];
    d3.distance = d3ZoneDistance(m, 0);
    d3BattleStart = d3EventStart = false;
    d3SaveNow();
    Serial.printf("D3 map=%d distance=%ld\n", m, (long)d3.distance);
    d3Go(m >= 7 ? D3_SWAPFINAL : D3_SWAPMAP);
  } else if (s.startsWith("dist")) {  // QA: set the remaining distance
    long v = s.length() > 5 ? s.substring(5).toInt() : 0;
    if (v < 0) v = 0; if (v > 9999999) v = 9999999;
    d3.distance = v;
    d3SaveNow();
    Serial.printf("D3 dist=%ld\n", (long)d3.distance);
  } else if (s.startsWith("timeout")) {  // shared AUTO OFF setting (query or set)
    int v = s.length() > 8 ? s.substring(8).toInt() : screenTimeout;
    screenTimeout = std::max(0, std::min(3, v));
    Preferences pr; pr.begin("digipocket", false); pr.putInt("timeout", screenTimeout); pr.end();
    const char* tn[4] = {"NEVER", "30SEC", "1MIN", "5MIN"};
    Serial.printf("D3 auto off=%s\n", tn[screenTimeout]);
  } else if (s == "save") { d3SaveNow(); Serial.println("D3 saved"); }
  else Serial.println("D3 usage: step N|state|reset|cheat|autorun|sens X|anim I [S]|pause|run|adv N|tap N|warp N|dist N|timeout N|sleep|wake|save");
}
void d3Init() {
  d3Load();
  Preferences p;
  if (p.begin("digipocket", true)) {
    d3Sens = p.getFloat("d3sens", 0.5f);
    d3IdleDiv = p.getInt("d3idle", d3IdleDiv);
    d3StepDiv = p.getInt("d3step", d3StepDiv);
    p.end();
  }
  d3ImuOk = M5.Imu.begin();
  d3St = d3.start ? D3_BOOT : D3_WALK;
  if (d3St == D3_BOOT) { d3BootPhase = 0; d3BootTimer = 30; d3BootSel = (d3.cicle % 2 == 0) ? 0 : 6; }
  else d3Go(D3_WALK);
  Serial.printf("D3 init imu=%s sens=%.2f anim=%d/%d\n", d3ImuOk ? "ok" : "missing", d3Sens, d3IdleDiv, d3StepDiv);
}

// ---- hook chaining: slot 2 uses d3Init/d3SaveNow, other apps fall through ----
void (*d3PrevInit)() = nullptr;
void (*d3PrevSave)() = nullptr;
void d3ChainedInit() { if (deviceApp == 2) d3Init(); else if (d3PrevInit) d3PrevInit(); }
void d3ChainedSave() { if (deviceApp == 2) d3SaveNow(); else if (d3PrevSave) d3PrevSave(); }
bool (*d3PrevIdle)() = nullptr;
bool d3IdleOk() {   // walk/menus only; battles, evos, events and games veto the blank
  switch (d3St) {
    case D3_WALK: case D3_MENU: case D3_STATS: case D3_GALLERY:
    case D3_EVOSEL: case D3_EVOCHAR: case D3_EVOEGG: case D3_EVOSTATS:
    case D3_EGGGAL: case D3_MAP: case D3_MAPDIST:
      return true;
    default:
      return false;
  }
}
bool d3ChainedIdle() { if (deviceApp == 2) return d3IdleOk(); return d3PrevIdle ? d3PrevIdle() : true; }
const bool d3Registered = (d3PrevInit = appInitHook, d3PrevSave = appSaveHook, d3PrevIdle = appIdleOk,
                           appInitHook = d3ChainedInit, appSaveHook = d3ChainedSave,
                           appIdleOk = d3ChainedIdle, true);
