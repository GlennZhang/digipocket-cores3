// Digivice D-Power v1 (EU) for CoreS3.
// Stage 1+2: app slot 3, static tables, save, boot partner select, walk/step
// engine with the area-type encounter driver, aftermath settlement, menus
// (main 6 / stats 4 pages / gallery+evo stats / cards + delete + evo card /
// map + travel + final-area unlock). Battles, events and the minigame are
// Stage 3/4 (DP_SOON stubs). Logic runs at 60 Hz (1 frame = 16.667 ms).
#pragma once
#include "dp_sprites.h"

// ---- static data (spec section 1) ----
// partner stage table: evo[0] = base form stats; evo[1..4] = evolution forms
struct DpEvo { const char* spr; uint8_t hp, atk, def, spd; };
struct DpPartner {
  const char* name;
  const char* pose[5];      // base, step, defeat, happy, attack (16x16)
  DpEvo evo[5]; uint8_t evoCount;
};
const DpPartner dpPartners[7] = {
  {"Guilmon", {"spr_guil","spr_guil_step","spr_guil_defeat","spr_guil_happy","spr_guil_attack"},
   {{"spr_guil_attack",10,6,4,8},{"spr_growl",22,13,9,10},{"spr_wargrowl",35,22,19,18},{"spr_galant",45,35,26,30},{"spr_galant_cm",55,45,40,35}},5},
  {"Renamon", {"spr_rena","spr_rena_step","spr_rena_defeat","spr_rena_happy","spr_rena_attack"},
   {{"spr_rena_attack",9,5,5,10},{"spr_kyubi",20,12,12,16},{"spr_tao",30,17,20,22},{"spr_sakuya",38,30,30,45},{"",0,0,0,0}},4},
  {"Terriermon", {"spr_terrier","spr_terrier_step","spr_terrier_defeat","spr_terrier_happy","spr_terrier_attack"},
   {{"spr_terrier_attack",11,7,4,6},{"spr_gargo",18,14,9,8},{"spr_rapid",30,21,18,22},{"spr_megagargo",45,44,25,25},{"",0,0,0,0}},4},
  {"Lopmon", {"spr_lop","spr_lop_step","spr_lop_defeat","spr_lop_happy","spr_lop_attack"},
   {{"spr_lop_attack",10,7,5,8},{"spr_turei",17,14,14,8},{"spr_antyla",32,19,16,20},{"spr_cherubi",30,40,25,35},{"",0,0,0,0}},4},
  {"Impmon", {"spr_imp","spr_imp_step","spr_imp_defeat","spr_imp_happy","spr_imp_attack"},
   {{"spr_imp_attack",10,5,4,10},{"",0,0,0,0},{"",0,0,0,0},{"spr_belze",40,35,30,33},{"spr_belze_bm",52,52,35,40}},5},
  {"Cyberdramon", {"spr_cyberdra","spr_cyberdra_step","spr_cyberdra_defeat","spr_cyberdra_happy","spr_cyberdra_attack"},
   {{"spr_cyberdra_attack",23,15,7,15},{"",0,0,0,0},{"spr_cyberdra_u",38,24,16,18},{"spr_justi",44,38,28,30},{"",0,0,0,0}},4},
  {"Veemon", {"spr_vee","spr_vee_step","spr_vee_defeat","spr_vee_happy","spr_vee_attack"},
   {{"spr_vee_attack",9,6,6,7},{"spr_exvee",21,13,10,11},{"spr_paildra",33,22,20,21},{"spr_imperialdra",45,40,30,25},{"spr_imperialdra_fm",45,55,45,38}},5},
};
// enemy_stats[46] = hp, atk, def, spd, boost (0 none 1 heal 2 speed 3 attack 4 random)
const char* const dpEnemies[46] = {
  "spr_goburimon","spr_harpymon","spr_soulmon","spr_allomon","spr_mothmon","spr_sepikmon",
  "spr_yaksamon","spr_lynxmon","spr_dokugumon","spr_apemon","spr_rockmon","spr_darklizamon",
  "spr_devimon","spr_mecanorimon","spr_evilmon","spr_devidramon","spr_musyamon","spr_blossomon",
  "spr_vademon","spr_garbagemon","spr_sogungekomon","spr_knightmon","spr_metalmamemon","spr_extyranomon",
  "spr_sandiramon","spr_sinduramon","spr_pajiramon","spr_vajramon","spr_kumbhiramon","spr_indaramon",
  "spr_megadramon","spr_orochimon","spr_lopmon","spr_antylamon","spr_mihiramon","spr_vikaralamon",
  "spr_makuramon","spr_makuramon_u","spr_majiramon","spr_caturamon","spr_impmon","spr_belzemon",
  "spr_cyberdramon","spr_cyberdramon_u","spr_mephistomon","spr_gulfmon"};
const uint8_t dpEnemyStats[46][5] = {
  {6,3,2,3,0},{8,3,2,5,0},{11,6,4,8,2},{12,7,4,6,3},{6,7,3,9,0},{10,8,5,7,0},
  {18,8,8,7,3},{18,10,8,6,3},{20,12,8,6,1},{10,10,5,4,1},{18,18,15,4,3},{17,17,6,10,3},
  {17,14,17,21,3},{22,20,10,12,1},{6,11,3,8,2},{18,20,9,14,3},{10,16,6,9,3},{24,20,12,8,0},
  {21,21,7,15,2},{18,26,14,7,1},{35,24,15,10,3},{25,25,17,21,3},{12,28,15,14,3},{48,30,18,12,3},
  {25,12,10,15,2},{22,16,8,12,2},{32,22,14,9,1},{36,26,16,12,3},{18,18,11,15,2},{40,27,18,14,3},
  {35,25,15,17,3},{43,28,16,15,3},{10,7,5,8,3},{30,25,18,20,3},{30,28,15,18,3},{80,24,20,10,1},
  {16,22,8,16,4},{28,28,14,20,4},{48,35,20,18,2},{45,33,22,16,3},{20,7,6,8,4},{52,35,25,20,4},
  {30,15,12,18,3},{35,35,18,25,3},{55,30,25,18,4},{85,36,30,22,4}};
const uint16_t dpMapDistance[6][4] = {
  {2000,2200,2400,2600},{2200,2400,2600,2800},{2000,2400,2800,2800},
  {3200,3600,3400,3800},{3800,4400,4200,3800},{4200,5600,4800,5400}};
const uint8_t dpEncPool[6][9] = {
  {11,10,5,9,4,1,0,255,255},{15,17,18,8,10,2,3,9,0},{20,19,13,18,11,7,6,10,2},
  {21,22,20,17,12,19,6,3,14},{21,22,18,13,16,7,9,255,255},{23,21,22,19,15,16,12,255,255}};
const uint8_t dpEncPoolLen[6] = {7,9,9,9,7,7};
const uint8_t dpBossEnc[6][3] = {{24,255,25},{26,255,27},{28,255,29},{30,31,32},{34,35,36},{38,39,40}};
const uint8_t dpMapPos[6][4][2] = {
  {{11,4},{16,7},{20,4},{6,11}},{{11,10},{18,6},{22,9},{6,8}},{{10,7},{13,10},{18,11},{23,6}},
  {{13,4},{12,10},{22,6},{6,7}},{{9,4},{14,2},{20,4},{14,7}},{{5,9},{11,3},{19,3},{18,9}}};
const uint8_t dpBossEvolve[5][2] = {{32,33},{36,37},{40,41},{42,43},{44,45}};  // second phase
const char* const dpBossEvolveSpr[5] = {"spr_lopmon_evo","spr_makuramon_evo","spr_impmon_evo","spr_cyberdramon_evo","spr_mephistomon_evo"};
const char* const dpShopkeeper[3] = {"spr_gigimon","spr_pokomon","spr_gummymon"};
const char* const dpCardName[4] = {"SPEED","ATK","DEF","SNIPER"};

// ---- persistent state ----
struct DpSave {
  uint8_t version;
  int32_t distance, steps, dpower, battles, wins;
  int8_t cur;
  uint8_t cards[4], evoCards;
  bool unlocked[7], party[7];
  uint8_t map, area;
  uint8_t areaStatus[4];   // 0 locked 1 active 2 cleared
  uint8_t areaEnc[4];      // 0 shop 1 calumon 2/3/4 battle
  bool start, defeat;
};
DpSave dp;
DpSave dpLastSave; bool dpHaveSave = false;
bool dpBattleStart = false, dpEventStart = false, dpLastWasBattle = false;
int dpIdleDiv = 30, dpStepDiv = 30;
float dpSens = 0.5f;
bool dpImuOk = false;
bool dpPaused = false;
uint32_t dpFrames = 0;

void dpRandomizeEncounters() {  // randomize_map_encounters parity: fresh roll per map
  for (int a = 0; a < 3; a++) dp.areaEnc[a] = random(5);  // 0..4 any type in first three zones
  dp.areaEnc[3] = 2 + random(3);                           // final zone is always a battle
}
void dpDefaults() {
  dp = DpSave{}; dp.version = 1; dp.start = true;
  dp.cur = 0; dp.dpower = 0; dp.cards[0] = 2; dp.cards[1] = 2;
  dp.distance = dpMapDistance[0][0];
  for (int i = 0; i < 3; i++) { dp.unlocked[i] = true; dp.areaStatus[i] = 1; }
  dp.areaStatus[3] = 0;
  dpRandomizeEncounters();
}
bool dpSaveValid(const DpSave& v) {
  if (v.version != 1 || v.cur < 0 || v.cur > 6 || v.map > 5 || v.area > 3) return false;
  if (v.distance < 0 || v.distance > 9999999 || v.steps < 0 || v.steps > 9999999) return false;
  if (v.dpower < 0 || v.dpower > 99 || v.evoCards > 5) return false;
  for (int i = 0; i < 4; i++) if (v.cards[i] > 4 || v.areaEnc[i] > 4 || v.areaStatus[i] > 2) return false;
  return true;
}
void dpLoad() {
  dpDefaults();
  Preferences p;
  if (p.begin("dp-save", true)) {
    DpSave v{};
    size_t n = p.getBytesLength("v1");
    if (n == sizeof(v)) { p.getBytes("v1", &v, sizeof(v)); if (dpSaveValid(v)) dp = v; }
    p.end();
  }
  dpLastSave = dp; dpHaveSave = true;
}
void dpSaveNow() {
  if (!dpHaveSave || !memcmp(&dp, &dpLastSave, sizeof(dp))) return;
  Preferences p;
  if (p.begin("dp-save", false)) { p.putBytes("v1", &dp, sizeof(dp)); p.end(); }
  dpLastSave = dp;
}

// ---- runtime ----
enum DpState { DP_BOOT, DP_WALK, DP_MENU, DP_STATS, DP_GALLERY, DP_EVOSEL, DP_CHARSTATS,
  DP_CARDS, DP_CARDGAL, DP_CARDDEL, DP_EVOCARD, DP_MAP, DP_MAPDIST, DP_SOON,
  DP_BATTLE, DP_EVENT, DP_FINISH, DP_SWAPMAP,
  // battle chain (stage 3): obj_battle -> battle_start -> pre_battle_menu -> battle_menu
  // -> sel_card / sel_evo / swap -> use_card / evo_animation -> combat_main -> turn_attack
  // -> turn_collision -> prep_def -> turn_defense -> finish_devolve / enemy_evolve -> finish_battle
  DP_BSTART, DP_PREBM, DP_BMENU, DP_SELCARD, DP_SELEVO, DP_USECARD, DP_EVOANIM,
  DP_COMBAT, DP_TATK, DP_TCOL, DP_TPREP, DP_TDEF, DP_ENEMYEVO, DP_FINDEV, DP_FINB, DP_BSWAP,
  // event chain (stage 4): obj_event -> start_event -> recover/run/shop/save,
  // obj_lose_card, finish_2..5, obj_swap_map, obj_game/obj_game_dpower
  DP_EVWALK, DP_EVREC, DP_EVRUN, DP_EVSHOP, DP_EVSAVE, DP_LOSECARD, DP_GAME, DP_GAMEDONE };
DpState dpSt = DP_WALK;
const char* const dpStateNames[] = {"BOOT","WALK","MENU","STATS","GALLERY","EVOSEL","CHARSTATS",
  "CARDS","CARDGAL","CARDDEL","EVOCARD","MAP","MAPDIST","SOON",
  "BATTLE","EVENT","FINISH","SWAPMAP",
  "BSTART","PREBM","BMENU","SELCARD","SELEVO","USECARD","EVOANIM",
  "COMBAT","TATK","TCOL","TPREP","TDEF","ENEMYEVO","FINDEV","FINB","BSWAP",
  "EVWALK","EVREC","EVRUN","EVSHOP","EVSAVE","LOSECARD","GAME","GAMEDONE"};
int dpStFrame = 0;
// boot sub-state (obj_start): phase 0..9
int dpBootPhase = 0, dpBootTimer = 30, dpBootAnim = 0, dpBootSel = 0, dpBootPosX = 32;
bool dpBootShow = false;
// walk
bool dpWalkAnim = false, dpWalkHappy = false, dpWalkSad = false, dpStepAnim = false;
int dpWalkAnimT = 30, dpAfterT = 0, dpStepHold = 0;
bool dpAutorun = false; uint32_t dpAutoT = 0, dpNextSave = 0;
// menus
int dpMenuIdx = 0, dpStatsPage = 0, dpGalIdx = 0, dpEvoSel = 0, dpCharPage = 0;
int dpCardIdx = 0, dpCardMenu = 0, dpCardDelSel = 0, dpMapCur = 0;
bool dpMapBlink = false, dpMapUnlock = false;
int dpMapUnlockPhase = 0;
int32_t dpTravelDist = 0; uint8_t dpTravelArea = 0;
bool dpMuted = false;

// ---- battle runtime (mirrors the GML globals) ----
int32_t dpMineHp = 0, dpEnemyHp = 0;
int dpMineAtk = 0, dpMineDef = 0, dpMineSpd = 0;
int dpEnemyAtk = 0, dpEnemyDef = 0, dpEnemySpd = 0, dpEnemyBoost = 0;
int dpTurn = 0;              // 0 = mine, 1 = enemy
int dpSaveTurn = -4, dpTurnIdx = 0;
bool dpCounterAtk = false, dpUseMineAtk = false, dpUseEnemyAtk = false;
int dpPresses = 0;
int8_t dpEnemyId = 0, dpCurEvo = 0;
int8_t dpCardHand[4] = {-4, -4, -4, -4}, dpAllCards[4] = {0, 0, 0, 0};
bool dpIsHappy = false, dpSwapUsed = false, dpParty[7] = {false};
int dpBMenuSel = 0, dpPreCards = 4, dpPreX = 32;
int dpSelIdx = 0, dpSelSwipe = 0, dpSelTimer = 0;
int8_t dpSelCard = -1, dpSelStatus = 0; bool dpSelCounter = false;
int dpTdLives = 0, dpTdBoost = 0, dpTdShowBoost = 0, dpTdImpact = 0, dpTdDodge = 0, dpTdAnim = 0;
int dpTdNextLife = 0, dpTdT3 = 0, dpTdT6 = 0;
int8_t dpNewEnemyId = 0;
int dpAlertBlink = 0, dpAlertCancels = 0;
int dpEnemyEntryX = 0, dpEnemyEntryY = 0;
int dpFinPosX = 32, dpFinHappy = 0, dpDevSeg = 0;
int dpEvoPre = 0, dpEvoPosY = 0;   // obj_evo_animation pre_evo / pos_y
int dpMineSpriteEvo = 0, dpEnemySpriteW = 16;
int dpProjX = 0, dpProjVoice = 0;
int dpTcolTime = 198, dpTdDeathT = 0;
bool dpSelReady = false, dpTdRolled = false;
int dpSwapSel = 0, dpSwapTimer = 0; bool dpSwapLocked = false;
int dpForceEnemy = -1;   // QA: pin the next opponent
int dpForceEvent = -1;   // QA: pin the next event (0 rec 1 run 2 shop 3 save)
// event chain scratch (one active cutscene at a time)
int dpEvX = 0, dpEvX2 = 0, dpEvMenu = 0, dpEvPhase = 0, dpEvT = 0, dpEvPush = 0;
int dpEvIdx = 0, dpEvCard = 0, dpEvPrice = 0, dpEvCur = 0, dpEvKeeper = 0;
int dpEvEnergy = 10, dpEvEvoCard = 1, dpEvCancels2 = 0;
int8_t dpEvBuy = -1, dpEvShopList[4] = {0, 0, 0, 0};
bool dpEvShow = true, dpEvAnim = false, dpEvInteractive = false, dpEvVeemon = false, dpEvHappy = false;
// whack-a-mole (obj_game)
int dpGaPos[7] = {0,0,0,0,0,0,0}, dpGaCur = 0, dpGaPoints = 0, dpGaBonus = 0, dpGaBonusPts = 0, dpGaTime = 30, dpGaHalf = 0;
bool dpGaOver = false;
bool dpKeepStats = false;
bool dpFinCount = false;   // true when finish_battle came from the battle chain
uint32_t dpBattleStarted = 0;

void dpBattleEnter(DpState s);
void dpBattleTick(int f);
bool dpBattleKey(char key, bool hold);
bool dpBattleState();
void dpCardApply(int8_t card, int status, bool counter);

void dpDealCards() {  // fun_deal_cards: fill empty hand slots from the deck copy
  int empty = 0;
  for (int i = 0; i < 4; i++) if (dpCardHand[i] == -4) empty++;
  if (!empty) return;
  bool any = false;
  for (int i = 0; i < 4; i++) if (dpAllCards[i] > 0) any = true;
  if (!any) return;
  for (int i = 0; i < 4 && empty; i++) {
    if (dpCardHand[i] != -4) continue;
    int order[4] = {0, 1, 2, 3};
    for (int k = 3; k > 0; k--) { int j = random(k + 1); int t = order[k]; order[k] = order[j]; order[j] = t; }
    for (int k = 0; k < 4; k++) {
      int type = order[k];
      if (dpAllCards[type] > 0) { dpCardHand[i] = type; dpAllCards[type]--; empty--; break; }
    }
  }
}
const char* dpMineSpr() {  // current form sprite (obj_combat_main sprite pick)
  const DpPartner& p = dpPartners[dp.cur];
  if (dpCurEvo < 0) dpCurEvo = 0;
  if (dpCurEvo > 4) dpCurEvo = 4;
  if (p.evo[dpCurEvo].hp == 0) return p.evo[0].spr;
  return p.evo[dpCurEvo].spr;
}
const char* dpEnemySpr() { return (dpEnemyId >= 0 && dpEnemyId < 46) ? dpEnemies[dpEnemyId] : dpEnemies[0]; }
int dpEnemySpriteWidth() { const DPSprite* s = dpFind(dpEnemySpr()); return s ? s->w : 16; }
void dpLoadBattleStats() {  // obj_combat_main/Alarm_0 stat block
  const DpEvo& e = dpPartners[dp.cur].evo[dpCurEvo];
  dpMineAtk = e.atk; dpMineDef = e.def; dpMineSpd = e.spd;
  dpEnemyAtk = dpEnemyStats[dpEnemyId][1];
  dpEnemyDef = dpEnemyStats[dpEnemyId][2];
  dpEnemySpd = dpEnemyStats[dpEnemyId][3];
  dpEnemyBoost = dpEnemyStats[dpEnemyId][4];
  dpEnemySpriteW = dpEnemySpriteWidth();
  dpTurn = (dpMineSpd > dpEnemySpd) ? 0 : 1;  // ties go to the enemy
}

// ---- LCD helpers (same 32x16 stage as dv1/d3) ----
void dpBit(const DPSprite* s, int x, int y, int frame = 0, bool flip = false, bool punch = false) {
  if (!s) return;
  int f = frame % s->frames, stride = (s->w + 7) / 8;
  for (int yy = 0; yy < s->h; yy++) for (int xx = 0; xx < s->w; xx++) {
    int sx = flip ? s->w - 1 - xx : xx;
    if (s->bits[f * stride * s->h + yy * stride + sx / 8] & (0x80 >> (sx % 8))) pixel(x + xx, y + yy, ink);
    else if (punch) pixel(x + xx, y + yy, bg);   // white-on-panel glyphs punch their dark strokes
  }
}
void dpSpr(const char* name, int x, int y, int frame = 0, bool flip = false) { dpBit(dpFind(name), x, y, frame, flip); }
void dpNum(int32_t v, int rightX, int y, const char* spr = "spr_numbers") {
  const DPSprite* n = dpFind(spr);
  if (!n || v < 0) { if (v < 0) v = 0; }
  char buf[11]; snprintf(buf, sizeof(buf), "%ld", (long)v);
  int len = strlen(buf);
  bool punch = strcmp(spr, "spr_numbers_white") == 0;
  for (int i = 0; i < len; i++) dpBit(n, rightX - (len - 1 - i) * 5, y, buf[i] - '0', false, punch);
}
void dpPose(int ch, int pose, int x, int y, int frame = 0, bool flip = false) {
  dpSpr(dpPartners[ch].pose[pose], x, y, frame, flip);
}
int dpScanGrade = 0, dpScanStage = -1; uint32_t dpScanAt = 0;  // card-scan result
int dpIdle() { return (dpFrames / dpIdleDiv) % 2; }
int dpAnim2() { return (dpFrames / dpStepDiv) % 2; }

bool dpEventState();
void dpEventEnter(DpState s);
void dpEventTick(int f);
bool dpEventKey(char key, bool hold);
void dpEventRender(int f);
void dpRunTick(int f); void dpShopTick(int f); void dpSaveTick(int f);
void dpLoseTick(int f); void dpFinishTick(int f); void dpGameTick(int f);
void dpRunRender(int f); void dpShopRender(int f); void dpSaveRender(int f);
void dpLoseRender(int f); void dpFinishRender(int f);
void dpBonusStep();
extern int dpGaBonusAt;
void dpGo(DpState s) {
  dpSt = s; dpStFrame = 0;
  dpScanStage = -1; dpScanGrade = 0;
  if (s == DP_WALK) { dpNextSave = dpFrames + 60; dpWalkHappy = dpWalkSad = false; dpWalkAnim = false; dpWalkAnimT = 30; }
  if (s == DP_MAP) { dpMapCur = dp.area; dpMapBlink = false; }
  if (s == DP_SELCARD || s == DP_TPREP) { dpSelReady = false; dpTdRolled = false; dpSelSwipe = 0; }
  if (s == DP_TPREP) dpSelReady = false;
  dpBattleEnter(s);
  dpEventEnter(s);
}
void dpSound(const char* clip) { if (!dpMuted) playSound(clip); }

// ---- step engine (obj_main/Keyboard_32) ----
void dpStepAdd() {
  if (dp.start || dp.defeat) return;
  if (dpWalkHappy || dpWalkSad || dpBattleStart || dpEventStart) return;
  if (dpSt != DP_WALK) return;
  dp.steps++;
  if (dp.steps > 999999) dp.steps = 0;
  if (dp.distance > 0) dp.distance--;
  if (dp.steps % 100 == 0 && dp.dpower < 99) dp.dpower++;
  if (dp.distance == 0) {
    uint8_t enc = dp.areaEnc[dp.area];
    if (enc == 0 || enc == 1) dpEventStart = true;
    else dpBattleStart = true;
  } else if (dp.steps % 500 == 0) {
    bool chooseBattle = (random(2) == 1);
    if (!dpLastWasBattle) chooseBattle = true;  // no back-to-back events
    if (chooseBattle) dpBattleStart = true; else dpEventStart = true;
  }
}

// ---- aftermath settlement (obj_character/Alarm_2) ----
void dpAftermath() {  // called when the happy/sad timer expires
  dp.defeat = false;
  int stealCard = -1;
  if (dpWalkSad && random(100) < 50) {          // 50%: knocked out (defeat blocks walking)
    dp.defeat = true;
    int total = dp.cards[0] + dp.cards[1] + dp.cards[2] + dp.cards[3];
    int avail = 0; for (int i = 0; i < 4; i++) if (dp.cards[i] > 0) avail++;
    if (total > 5 && dp.map != 5 && dpLastWasBattle && avail > 0) {  // obj_lose_card
      int pick = random(avail);
      for (int i = 0; i < 4; i++) { if (dp.cards[i] > 0) { if (pick == 0) { stealCard = i; break; } pick--; } }
    }
  }
  bool arrive = dpWalkHappy && dp.distance == 0;
  dpWalkHappy = dpWalkSad = false;
  dpSaveNow();
  if (stealCard >= 0) { dpEvCard = stealCard; dpGo(DP_LOSECARD); return; }
  if (arrive) {
    if (dp.area == 3) {  // final zone of the map
      if (dp.map >= 2) { dpGo(DP_FINISH); return; }   // finish_2..5 cutscenes (stage 4)
      // map 0/1: straight to the next map
      dp.map = (dp.map + 1) % 6; dp.area = 0;
      for (int i = 0; i < 3; i++) { dp.areaStatus[i] = 1; dp.areaEnc[i] = random(5); }
      dp.areaStatus[3] = 0; dp.areaEnc[3] = 2 + random(3);
      dp.distance = dpMapDistance[dp.map][0];
      dpSaveNow();
      dpGo(DP_SWAPMAP); return;
    }
    dp.areaStatus[dp.area] = 2; dp.areaEnc[dp.area] = 0;
    dp.area++;
    if (dp.areaStatus[0] == 2 && dp.areaStatus[1] == 2 && dp.areaStatus[2] == 2 && dp.areaStatus[3] == 0) {
      dp.areaStatus[3] = 1;
      dp.distance = dpMapDistance[dp.map][dp.area];
      dpSaveNow();
      dpGo(DP_MAP); dpMapUnlock = true; dpMapUnlockPhase = 0; return;  // unlock animation
    }
    if (dp.area > 2) dp.area = 0;
    dp.distance = dpMapDistance[dp.map][dp.area];
    dpSaveNow();
    dpGo(DP_MAP);
  }
}

// ---- frame update ----
void dpFrame() {
  dpFrames++;
  int f = ++dpStFrame;
  if ((dpBattleStart || dpEventStart) && !dpWalkHappy && !dpWalkSad && !dpBattleState() &&
      (dpSt == DP_MENU || dpSt == DP_STATS || dpSt == DP_GALLERY || dpSt == DP_EVOSEL ||
       dpSt == DP_CHARSTATS || dpSt == DP_CARDS || dpSt == DP_CARDGAL || dpSt == DP_CARDDEL ||
       dpSt == DP_EVOCARD || dpSt == DP_MAP || dpSt == DP_MAPDIST || dpSt == DP_SOON)) {
    dpGo(DP_WALK);  // GML: menus bounce back to the walk object on an encounter
    return;
  }
  switch (dpSt) {
    case DP_BOOT: {
      if (dpBootTimer > 0 && --dpBootTimer == 0) {
        switch (dpBootPhase) {
          case 0:  // logo flip 10f x9
            dpBootTimer = 10; dpBootAnim++;
            if (dpBootAnim > 8) { dpBootPhase = 1; dpBootAnim = 0; }
            break;
          case 1:  // pop
            dpBootTimer = 10; dpBootAnim++;
            if (dpBootAnim >= 2) { dpBootPhase = 2; dpBootAnim = 0; dpBootTimer = 30; }
            break;
          case 2:  // blink 8 beats
            dpBootTimer = 30; dpBootShow = !dpBootShow; dpBootAnim++;
            if (dpBootAnim > 8) { dpBootPhase = 3; dpBootAnim = 0; dpBootShow = false; }
            break;
          case 4:  // blink 9 beats
            dpBootTimer = 30; dpBootShow = !dpBootShow; dpBootAnim++;
            if (dpBootAnim > 9) { dpBootPhase = 5; dpBootAnim = 0; dpBootShow = false; }
            break;
          case 5:  // walk in 32 -> 8, 6f per px
            if (dpBootPosX > 8) { dpBootPosX--; dpBootTimer = 6; }
            else { dpSound("d3happyl"); dpBootTimer = 60; dpBootPhase = 6; dpBootAnim = 0; }
            break;
          case 6:  // happy 5 beats x 60f
            dpBootTimer = 60; dpBootShow = !dpBootShow; dpBootAnim++;
            if (dpBootAnim == 5) { dpBootPhase = 7; dpBootAnim = 0; dpBootShow = false; }
            break;
          case 7:  // map preview ~90f
            dpBootTimer = 90; dpBootPhase = 8;
            break;
          case 8:  // settle beat
            dpBootTimer = 60; dpBootPhase = 9;
            break;
          case 9:  // randomize encounters + open the map menu, start=false
            dp.start = false; dpSaveNow();
            dpGo(DP_MAP);
            break;
        }
      }
      break;
    }
    case DP_WALK: {
      if (--dpWalkAnimT <= 0) { dpWalkAnimT = 30; dpWalkAnim = !dpWalkAnim; }
      if (dpStepAnim && --dpStepHold <= 0) dpStepAnim = false;
      if (dpAutorun && dpFrames >= dpAutoT) { dpAutoT = dpFrames + 1; dpStepAdd(); }
      if ((dpBattleStart || dpEventStart) && !dpWalkHappy && !dpWalkSad) {
        bool battle = dpBattleStart; dpBattleStart = dpEventStart = false;
        dpLastWasBattle = battle;
        dpGo(battle ? DP_BATTLE : DP_EVENT);  // stage 3/4 chains land here
        break;
      }
      if ((dpWalkHappy || dpWalkSad) && dpAfterT > 0 && --dpAfterT == 0) dpAftermath();
      if (dpFrames >= dpNextSave) { dpSaveNow(); dpNextSave = dpFrames + 60; }
      break;
    }
    case DP_MAP:
      if (f % 30 == 0) dpMapBlink = !dpMapBlink;
      if (dpMapUnlock) {  // unlock_final_area: three reveal beats
        if (f % 30 == 0 && dpMapUnlockPhase < 3) dpMapUnlockPhase++;
        if (dpMapUnlockPhase >= 3) { dpMapUnlock = false; }
      }
      break;
    case DP_MAPDIST: break;
    default: break;
  }
  if (dpBattleState()) dpBattleTick(f);
  else if (dpEventState()) dpEventTick(f);
}

void dpSampleImu();
void dpMenuKeyDir(int dir);
void dpKey(char key, bool hold);
void dpTouchEnd(int x0, int y0, int x1, int y1, uint32_t ms);

int dpSwipeLen = 0; uint32_t dpSwipeMs = 0;
const char* const dpStageName[5] = {"BASE", "ROOKIE", "CHAMPION", "ULTIMATE", "MEGA"};
const char* const dpGradeName[4] = {"", "OK", "GOOD", "PERFECT"};

// The card slot: one swipe = one card pass. Timing grade comes from swipe
// length + speed (the toy grades how cleanly the card goes through).
// card level (0..4) x timing grade -> target form, per obj_use_evo_card/Alarm_3
int dpEvoTargetForCard(int card, int grade) {
  int target;
  if (card == 0) target = (grade == 3) ? 2 : 1;
  else if (card == 1) target = (grade == 1) ? 1 : 2;
  else if (card == 2) target = (grade == 3) ? 3 : 2;
  else if (card == 3) target = (grade == 1) ? 2 : 3;
  else target = (grade == 3) ? 4 : 3;
  while (target > 0 && dpPartners[dp.cur].evo[target].hp == 0) target--;  // skip empty forms
  return target;
}
void dpScanEvoCard(int grade, int card) {
  int target = dpEvoTargetForCard(card, grade);
  dpScanGrade = grade; dpScanStage = target; dpScanAt = dpFrames + 150;
  dpSound("dpevo");
  Serial.printf("DP scan card=%d grade=%d -> stage=%d len=%d ms=%lu\n",
                card, grade, target, dpSwipeLen, (unsigned long)dpSwipeMs);
}
void dpTapScreen() {
  if (dpSt == DP_WALK) { dpSound("dv1step"); dpStepAnim = true; dpStepHold = 180; dpStepAdd(); }
  else dpKey('A', false);
}
void dpSwipeArmsCard(bool armed) { (void)armed; }
void dpTouchEnd(int x0, int y0, int x1, int y1, uint32_t ms) {
  int dx = x1 - x0, dy = y1 - y0;
  int adx = abs(dx), ady = abs(dy);
  int len = adx > ady ? adx : ady;
  if (len < 50) { dpTapScreen(); return; }          // a touch, not a swipe
  dpSwipeLen = len; dpSwipeMs = ms;
  if (dpSt == DP_EVOCARD) {                          // the card slot
    if (len < 70 || ms > 1500) { dpSound("dv1cancel"); return; }
    int grade = 1;
    if (len >= 150 && ms <= 280) grade = 3;          // long and fast = perfect
    else if (len >= 105 && ms <= 480) grade = 2;
    dpScanEvoCard(grade, dpEvoSel);
    return;
  }
  if (dpSt == DP_SELCARD || dpSt == DP_TPREP || dpSt == DP_SELEVO) {
    if (dpSt == DP_TPREP && dpSelIdx == 0) return;     // nothing highlighted yet
    dpSelSwipe = 1;                                   // a swipe both arms and scans
    if (len < 70 || ms > 1500) { dpSound("dv1cancel"); dpSelSwipe = 0; return; }
    int grade = 1;
    if (len >= 150 && ms <= 280) grade = 3;
    else if (len >= 105 && ms <= 480) grade = 2;
    if (dpSt == DP_SELEVO) {                          // evolution card in battle
      int card = dpSelIdx - 1;                        // current_menu-1 in the GML
      dpScanEvoCard(grade, card);
      int cost[5] = {4, 8, 12, 16, 24};
      int c = cost[min(4, card)];
      if (dp.dpower >= c) {
        dp.dpower -= c; dpSaveNow();
        dpEvoPre = dpCurEvo;
        if (dpCurEvo < dpScanStage) {                 // cards only ever evolve upward
          dpCurEvo = dpScanStage; dpMineHp = dpPartners[dp.cur].evo[dpCurEvo].hp;
        }
        dpSelSwipe = 0; dpGo(DP_EVOANIM);
      } else { dpSound("dv1cancel"); dpSelSwipe = 0; }
      return;
    }
    int slot = (dpSt == DP_SELCARD) ? dpSelIdx : dpSelIdx - 1;
    if (dpCardHand[slot] == -4) { dpSound("dv1cancel"); dpSelSwipe = 0; return; }  // empty slot: no card
    dpSelCard = dpCardHand[slot];
    dpSelStatus = grade;
    if (dpSt == DP_SELCARD) dpCardHand[dpSelIdx] = -4;
    else dpCardHand[dpSelIdx - 1] = -4;
    dpSelSwipe = 0;
    dpGo(DP_USECARD);
    return;
  }
  if (dpSt == DP_WALK) return;                       // walking stays tap-only
  if (adx < ady) return;                             // vertical: ignore
  dpKey(dx < 0 ? 'B' : 'C', false);                  // swipe left next, right back
}

// ---- scheduler ----
void dpTick() {
  static uint32_t last = 0;
  if (dpPaused) { last = millis(); return; }
  uint32_t now = millis();
  if (!last) last = now;
  while (now - last >= 16) { last += 16; dpSampleImu(); dpFrame(); if (dpStFrame > 120000) dpStFrame = 100000; }
}
void dpTapStep() {
  if (dpSt == DP_WALK) { dpSound("dv1step"); dpStepAnim = true; dpStepHold = 180; dpStepAdd(); }
}

// ---- input (A=confirm, B=next, B-hold=prev, C=back) ----
void dpKey(char key, bool hold) {
  if (dpBattleState() && dpBattleKey(key, hold)) return;
  if (dpEventState() && dpEventKey(key, hold)) return;
  if (key == 'B' && hold) { dpMenuKeyDir(-1); return; }  // long-press = reverse cycle
  if (key == 'A' && hold) return;                        // hold = card-swipe timing (stage 3)
  switch (dpSt) {
    case DP_BOOT:
      if (dpBootPhase == 0 && key == 'A') { dpSound("dv1start"); }  // obj_start down @ menu0
      else if (dpBootPhase == 3) {
        if (key == 'B') { dpBootSel = (dpBootSel + 1) % 3; dpSound("dv1sel"); }
        else if (key == 'A') {  // confirm partner (down)
          dp.cur = dpBootSel; dp.party[dpBootSel] = true; dpSound("dv1sel");
          dpBootPhase = 4; dpBootAnim = 0; dpBootTimer = 30;
        } else if (key == 'C') { dpBootPhase = 0; dpBootAnim = 0; dpBootTimer = 10; }  // replay boot
      }
      break;
    case DP_WALK:
      if (!dpWalkHappy && !dpWalkSad) {
        if (key == 'A') { dpSound("dv1sel"); dpStatsPage = 0; dpGo(DP_STATS); }
        else if (key == 'B') { dpSound("dv1sel"); dpMenuIdx = 0; dpGo(DP_MENU); }
        else if (key == 'C') { screenOff = true; M5.Display.setBrightness(0); Serial.println("DP screen off"); }
      }
      break;
    case DP_MENU:
      if (key == 'B') { dpMenuIdx = (dpMenuIdx + 1) % 6; dpSound("dv1sel"); }
      else if (key == 'C') dpGo(DP_WALK);
      else if (key == 'A') {
        switch (dpMenuIdx) {
          case 0: dpGalIdx = dp.cur; dpGo(DP_GALLERY); break;
          case 1: dpGo(DP_MAP); break;
          case 2: dpCardMenu = 0; dpGo(DP_CARDS); break;
          case 3: dpSound("dv1sel"); dpGo(DP_GAME); break;      // obj_game (whack-a-mole)
          case 4: case 5:
            if (dpMenuIdx == 4 && dp.defeat) { dp.defeat = false; dpWalkHappy = true; dpAfterT = 240; dpGo(DP_WALK); }
            else dpSound("dv1cancel");
            break;
        }
      }
      break;
    case DP_STATS:
      if (key == 'B' || key == 'A') { dpStatsPage = (dpStatsPage + 1) % 4; dpSound("dv1sel"); }
      else if (key == 'C') dpGo(DP_WALK);
      break;
    case DP_GALLERY: {
      if (key == 'B') {  // cycle unlocked+party partners
        int n = dpGalIdx;
        do { n = (n + 1) % 7; } while (n != dpGalIdx && !dp.party[n]);
        if (dp.party[n]) { dpGalIdx = n; dp.cur = n; dpSound("dv1sel"); }
      } else if (key == 'A') { dpEvoSel = 0; dpGo(DP_EVOSEL); }
      else if (key == 'C') dpGo(DP_MENU);
      break;
    }
    case DP_EVOSEL: {
      if (key == 'B') {
        int maxStage = min((int)dpPartners[dpGalIdx].evoCount - 1, (int)dp.evoCards);
        dpEvoSel = (dpEvoSel + 1) % (maxStage + 1); dpSound("dv1sel");
      } else if (key == 'A') { dpCharPage = 0; dpGo(DP_CHARSTATS); }
      else if (key == 'C') dpGo(DP_GALLERY);
      break;
    }
    case DP_CHARSTATS:
      if (key == 'B' || key == 'A') { dpCharPage = 1 - dpCharPage; dpSound("dv1sel"); }
      else if (key == 'C') dpGo(DP_EVOSEL);
      break;
    case DP_CARDS:
      if (key == 'B') { dpCardMenu = 1 - dpCardMenu; dpSound("dv1sel"); }
      else if (key == 'C') { dpMenuIdx = 2; dpGo(DP_MENU); }
      else if (key == 'A') {
        if (dpCardMenu == 0) { dpCardIdx = 0; dpGo(DP_CARDGAL); }
        else if (dp.evoCards > 0) dpGo(DP_EVOCARD);
        else dpSound("dv1cancel");
      }
      break;
    case DP_CARDGAL:
      if (key == 'B') { dpCardIdx = (dpCardIdx + 1) % 4; dpSound("dv1sel"); }
      else if (key == 'C') dpGo(DP_CARDS);
      else if (key == 'A') {
        if (dp.cards[dpCardIdx] > 0) { dpCardDelSel = 0; dpGo(DP_CARDDEL); }
        else dpSound("dv1cancel");
      }
      break;
    case DP_CARDDEL:
      if (key == 'B') { dpCardDelSel = 1 - dpCardDelSel; dpSound("dv1sel"); }
      else if (key == 'C' || (key == 'A' && dpCardDelSel == 0)) dpGo(DP_CARDGAL);
      else if (key == 'A' && dpCardDelSel == 1) {
        dp.cards[dpCardIdx]--; dpSaveNow(); dpSound("dv1sel"); dpGo(DP_CARDGAL);
      }
      break;
    case DP_EVOCARD:
      if (key == 'B') { int n = min(5, (int)dp.evoCards); if (n < 1) n = 1; dpEvoSel = (dpEvoSel + 1) % n; dpSound("dv1sel"); }
      else if (key == 'C') dpGo(DP_CARDS);
      break;
    case DP_MAP: {
      int maxArea = dp.areaStatus[3] == 0 ? 2 : 3;
      if (key == 'B') { dpMapCur = dpMapCur >= maxArea ? 0 : dpMapCur + 1; dpSound("dv1sel"); }
      else if (key == 'C') { if (dpMapUnlock) { dpMapUnlock = false; } else { dpMenuIdx = 1; dpGo(DP_MENU); } }
      else if (key == 'A' && !dpMapUnlock) {  // obj_menu_change_dis
        dpTravelArea = dpMapCur;
        if (dpMapCur == dp.area) dpTravelDist = dp.distance;
        else if (dp.areaStatus[dpMapCur] == 2) dpTravelDist = dpMapDistance[dp.map][dpMapCur] / 2;
        else dpTravelDist = dpMapDistance[dp.map][dpMapCur];
        dpSound("dv1sel");
        dpGo(DP_MAPDIST);
      }
      break;
    }
    case DP_MAPDIST:
      if (key == 'A') {  // travel
        dp.area = dpTravelArea; dp.distance = dpTravelDist; dpSaveNow();
        dpSound("dv1sel"); dpGo(DP_WALK);
      } else if (key == 'B' || key == 'C') {  // GML KeyPress_38: cursor returns to the browsed zone
        dpGo(DP_MAP);
        dpMapCur = dpTravelArea;   // after dpGo: it resets the cursor to the current area
      }
      break;
    default: break;
  }
}
void dpMenuKeyDir(int dir) {  // long-press B = reverse cycle on the active list
  if (dpSt == DP_MENU) { dpMenuIdx = (dpMenuIdx + dir + 6) % 6; dpSound("dv1sel"); }
  else if (dpSt == DP_CARDGAL) { dpCardIdx = (dpCardIdx + 4 + dir) % 4; dpSound("dv1sel"); }
  else if (dpSt == DP_MAP) {
    int maxArea = dp.areaStatus[3] == 0 ? 2 : 3;
    dpMapCur = (dpMapCur + maxArea + 1 + dir) % (maxArea + 1); dpSound("dv1sel");
  } else if (dpSt == DP_GALLERY) {
    int n = dpGalIdx;
    for (int i = 0; i < 7; i++) { n = (n + 7 + dir) % 7; if (dp.party[n]) break; }
    if (dp.party[n]) { dpGalIdx = n; dp.cur = n; dpSound("dv1sel"); }
  }
}


// ================= battle chain (stage 3) =================
// obj_battle_menu / sel_card / turn_* / finish_* parity, 60 Hz like the GML.

bool dpBattleState() {
  return dpSt == DP_BATTLE || dpSt == DP_BSTART || dpSt == DP_PREBM || dpSt == DP_BMENU ||
         dpSt == DP_SELCARD || dpSt == DP_SELEVO || dpSt == DP_USECARD || dpSt == DP_EVOANIM ||
         dpSt == DP_COMBAT || dpSt == DP_TATK || dpSt == DP_TCOL || dpSt == DP_TPREP ||
         dpSt == DP_TDEF || dpSt == DP_ENEMYEVO || dpSt == DP_FINDEV || dpSt == DP_FINB ||
         dpSt == DP_BSWAP;
}

// ---- obj_use_card: apply the card at the graded timing ----
void dpCardApply(int8_t card, int status, bool counter) {
  if (status < 1) status = 1;
  if (status > 3) status = 3;
  float inc = (status == 3) ? 1.5f : (status == 2) ? 1.25f : 1.1f;
  int baseAtk = dpPartners[dp.cur].evo[dpCurEvo].atk;
  int baseDef = dpPartners[dp.cur].evo[dpCurEvo].def;
  int baseSpd = dpPartners[dp.cur].evo[dpCurEvo].spd;
  auto bump = [](int v, float k) { int r = (int)ceilf(v * k); return r > 99 ? 99 : r; };
  int atk = dpMineAtk, def = dpMineDef, spd = dpMineSpd;
  if (card == 0) spd = bump(spd, inc);
  else if (card == 1) atk = bump(atk, inc);
  else if (card == 2 && !counter) def = bump(def, inc);
  else if (card == 2 && counter) {                     // defense card counters as a heal
    int r = (int)ceilf(dpPartners[dp.cur].evo[dpCurEvo].hp * inc);
    dpMineHp = r > 99 ? 99 : r;
  } else if (card == 3) { spd = bump(spd, inc); atk = bump(atk, inc); }
  dpMineAtk = atk; dpMineDef = def; dpMineSpd = spd;
  (void)baseAtk; (void)baseDef; (void)baseSpd;
  Serial.printf("DP card %d status %d -> atk %d def %d spd %d counter=%d\n",
                card, status, dpMineAtk, dpMineDef, dpMineSpd, counter ? 1 : 0);
}

// ---- turn flip helper ----
void dpFlipTurn() { dpTurn = dpTurn ? 0 : 1; }
const char* dpAttackTier(int power) {   // spr_attack_1..10 by wave strength
  int tier = 1;
  if (power >= 50) tier = 10; else if (power >= 45) tier = 9; else if (power >= 40) tier = 8;
  else if (power >= 35) tier = 7; else if (power >= 30) tier = 6; else if (power >= 25) tier = 5;
  else if (power >= 20) tier = 4; else if (power >= 15) tier = 3; else if (power >= 10) tier = 2;
  static char buf[16];
  snprintf(buf, sizeof(buf), "spr_attack_%d", tier);
  return buf;
}
bool dpSelTimer_Frame(int f) { return (f / 15) % 2 == 0; }

// ---- obj_finish_devolve / obj_finish_battle entries ----
void dpFinishBattle(bool happy, bool count = true) {
  dpIsHappy = happy; dpFinCount = count;
  dpFinPosX = 32; dpFinHappy = happy ? 1 : 0;
  dpCurEvo = 0;                       // post-battle: back to rookie
  dpGo(DP_FINB);
}
void dpAfterBattleWin(int8_t enemy) { (void)enemy; }
void dpFinishDevolve(bool happy) { dpIsHappy = happy; dpGo(DP_FINDEV); }
// obj_finish_devolve/Alarm_0 timeline: case n fires at these frames, each sets
// (sel_evo == current_evo?, draw_filter) until the next case takes over.
const int16_t dpDevStageAt[16] = {30,60,90,120,240,255,270,285,300,315,330,345,360,375,390,405};
const uint8_t dpDevStageEvo[16] = {1,1,1,1,0,1,0,1,0,0,0,0,0,0,0,0};
const uint8_t dpDevStageFilter[16] = {0,1,0,1,1,1,1,1,0,1,0,1,0,1,0,0};
int dpDevSegForFrame(int f) {
  int seg = 0;
  for (int i = 0; i < 16; i++) { if (f >= dpDevStageAt[i]) seg = i; else break; }
  return f < 30 ? -1 : seg;
}
bool dpDevSegIsEvo(int seg) { return seg < 0 ? true : dpDevStageEvo[seg]; }
bool dpDevSegFilter(int seg) { return seg < 0 ? false : dpDevStageFilter[seg]; }

// ---- entry hooks (called from dpGo) ----
void dpBattleEnter(DpState s) {
  switch (s) {
    case DP_BATTLE:  // obj_battle Create
      dpSound("dv1enc");
      dpLastWasBattle = true;
      dpAlertBlink = 0; dpAlertCancels = 0;
      break;
    case DP_BSTART: {  // obj_battle_start Create
      const uint8_t* pool = dpEncPool[dp.map];
      int len = dpEncPoolLen[dp.map];
      bool forced = (dpForceEnemy >= 0);
      if (forced) { dpEnemyId = dpForceEnemy; dpForceEnemy = -1; }
      else {
        dpEnemyId = pool[random(len)];
        if (dp.distance == 0) {                        // boss slot by area type
          int idx = (int)dp.areaEnc[dp.area] - 2;
          if (idx < 0) idx = 0; if (idx > 2) idx = 2;
          uint8_t b = dpBossEnc[dp.map][idx];
          if (b != 255) dpEnemyId = b;
        }
      }
      if (dpEnemyId == 32 && dp.unlocked[3]) dpEnemyId = 42;   // Lopmon -> Antylamon route
      if (dpEnemyId == 40 && dp.unlocked[4]) dpEnemyId = 44;
      dpCurEvo = 0;
      dpMineHp = dpPartners[dp.cur].evo[0].hp;
      dpEnemyHp = dpEnemyStats[dpEnemyId][0];
      for (int i = 0; i < 4; i++) { dpAllCards[i] = dp.cards[i]; dpCardHand[i] = -4; }
      for (int i = 0; i < 7; i++) dpParty[i] = dp.party[i];
      dpSwapUsed = false; dpIsHappy = false;
      dpLoadBattleStats();
      dpEnemyEntryX = -16; dpEnemyEntryY = -8;
      dpSound("d3enc");
      dpPreCards = 4; dpPreX = 32;
      break;
    }
    case DP_PREBM: dpPreX = 32; break;              // obj_pre_battle_menu Create
    case DP_BMENU:                                   // obj_battle_menu Create
      dpBMenuSel = 0;                                // fresh menu object each time
      dpDealCards();
      break;
    case DP_SELCARD: dpSelIdx = 0; dpSelSwipe = 0; dpSelTimer = 0; break;
    case DP_SELEVO: dpSelIdx = 1; dpSelSwipe = 0; dpSelTimer = 0; break;
    case DP_TPREP:  // obj_turn_prep_def Create: decide up front whether a card window opens
      dpSelIdx = 0; dpSelSwipe = 0; dpSelTimer = 0;
      dpSelCard = -1; dpSelStatus = 0; dpSelCounter = true;
      if (dpTurn != 0 && !dpCounterAtk) {
        if (dpPresses < 10) { Serial.printf("TPREP: presses %d < 10 -> plain defense\n", dpPresses); dpTdBoost = 5; dpGo(DP_TDEF); return; }
        int rv = (dpMineDef > dpEnemyDef) ? 100 : 50;
        int roll = random(100);
        Serial.printf("TPREP: presses %d rv %d roll %d -> %s\n", dpPresses, rv, roll, (rv < roll) ? "plain defense" : "card window");
        if (rv < roll) { dpTdBoost = 0; dpGo(DP_TDEF); return; }
      } else { dpTdBoost = 0; dpGo(DP_TDEF); return; }
      break;
    case DP_USECARD:
      dpSound("d3charge");
      dpTdBoost = 0;
      break;
    case DP_COMBAT:                                  // obj_combat_main Alarm_0
      if (dpKeepStats) dpKeepStats = false;          // card path keeps the boosted values
      else dpLoadBattleStats();
      break;
    case DP_TATK:                                    // obj_turn_attack Create
      if (dpSaveTurn != -4) {
        const DpEvo& e = dpPartners[dp.cur].evo[dpCurEvo];
        dpMineAtk = e.atk; dpEnemyAtk = dpEnemyStats[dpEnemyId][1];
        dpTurn = dpSaveTurn; dpSaveTurn = -4;
        dpCounterAtk = false; dpUseEnemyAtk = false; dpUseMineAtk = false;
      }
      break;
    case DP_TCOL:                                    // obj_turn_collision Create
      dpPresses = 0;
      dpTcolTime = 198 + ((dpUseMineAtk && dpUseEnemyAtk) ? 6 : 0);
      dpSound("d3col");
      break;
    case DP_TDEF: {                                  // obj_turn_defense Create
      dpSound("dv1hit");
      dpTdLives = 0; dpTdImpact = 0; dpTdDodge = 0; dpTdAnim = 0;
      dpTdShowBoost = 0; dpTdNextLife = 122; dpTdT3 = 0; dpTdT6 = 0; dpTdDeathT = 0;
      if (dpTurn == 0) {                             // we attack: the enemy may boost
        int rv = (dpEnemyDef > dpMineDef) ? 100 : 50;
        if (rv > random(100) && dpEnemyBoost != 0) {
          int b = dpEnemyBoost;
          if (b == 4) b = 1 + random(3);
          dpTdBoost = b;
          float k = (random(50) / 100.0f) + 1.0f;      // random(0.5)+1
          if (b == 1) { dpEnemyHp = (int)floorf(dpEnemyHp * k); if (dpEnemyHp > 99) dpEnemyHp = 99; }
          else if (b == 2) dpEnemySpd = (int)floorf(dpEnemySpd * k);
          else if (b == 3) dpEnemyAtk = (int)floorf(dpEnemyAtk * k);
        }
      }
      break;
    }
    case DP_ENEMYEVO: {                              // obj_enemy_evolve Create
      dpNewEnemyId = dpEnemyId;
      for (int i = 0; i < 5; i++) if (dpEnemyId == dpBossEvolve[i][0]) dpNewEnemyId = dpBossEvolve[i][1];
      dpEnemyEntryX = 0; dpEnemyEntryY = 0;
      dpSound("d3evoboss");
      break;
    }
    case DP_FINDEV: {                                // obj_finish_devolve Create
      bool bossPhase = (dp.distance == 0 && dp.map >= 3 && dpIsHappy &&
                        (dpEnemyId == 32 || dpEnemyId == 36 || dpEnemyId == 40 ||
                         dpEnemyId == 42 || dpEnemyId == 44));
      if (bossPhase) { dpGo(DP_ENEMYEVO); return; }
      if (dpCurEvo == 0) { dpFinishBattle(dpIsHappy); return; }
      dpDevSeg = 0;
      break;
    }
    case DP_FINB: dpFinPosX = 32; break;
    case DP_BSWAP: {  // obj_battle_swap Create: current partner steps out, next one steps in
      dpSwapTimer = 0; dpSwapLocked = false;
      dpParty[dp.cur] = false;
      int n = dp.cur;
      for (int i = 0; i < 7; i++) { n = (n + 1) % 7; if (dpParty[n]) break; }
      dpSwapSel = n;
      break;
    }
    default: break;
  }
}

// obj_enemy_evolve: a 4-phase boss shape-shift driven by alarm[0] chains.
// Simulated deterministically so the render can ask for the state at frame f.
struct DpBossEvo { int menu, anim, px, py, spr; bool disp; };
void dpBossEvoStep(DpBossEvo& b) {           // one alarm[0] firing
  if (b.menu == 0) {
    if (b.anim >= 0 && b.anim < 16) { b.anim++; b.px++; }
    else if (b.anim == 16) { b.menu = 1; }
  } else if (b.menu == 1) {
    if (b.anim >= 16 && b.anim < 24) { b.disp = !b.disp; b.anim++; }
    else if (b.anim >= 24 && b.anim < 29) { b.py -= 4; b.anim++; }
    else if (b.anim == 29) { b.menu = 2; b.py = -24; }
  } else if (b.menu == 2) {
    if (b.anim >= 29 && b.anim < 40) { b.disp = !b.disp; b.anim++; b.px = 0; }
    else if (b.anim >= 40 && b.anim < 46) { b.py += 4; b.anim++; }
    else if (b.anim == 46) { b.menu = 3; }
  } else if (b.menu == 3) {
    if (b.anim >= 46 && b.anim < 54) { b.disp = !b.disp; b.anim++; }
    else if (b.anim >= 54 && b.anim < 58) { b.disp = true; b.px--; b.anim++; }
    else if (b.anim >= 58 && b.anim < 66) { b.disp = !b.disp; b.anim++; }
    else if (b.anim == 66) { b.menu = 4; }
  } else if (b.menu == 4) {
    if (b.anim == 66) { b.disp = true; b.anim++; }
    else if (b.anim >= 67 && b.anim < 81) { b.disp = !b.disp; b.spr = 1; b.anim++; }
  }
}
// The GML schedules the next alarm 6/20/30/60 frames out; replay it frame by frame.
DpBossEvo dpBossEvoAt(int f) {
  DpBossEvo b = {0, 0, 0, 0, 0, true};
  int next = 30;
  for (int t = 0; t <= f; t++) {
    if (t == next) {
      int pa = b.anim, pm = b.menu;
      dpBossEvoStep(b);
      int iv = 6;                                   // alarm[0] = 6 by default
      if (pm == 1 && pa >= 24 && pa < 29) iv = 20;
      else if (pm == 2 && pa >= 40 && pa < 46) iv = 20;
      else if (pm == 3 && pa >= 54 && pa < 58) iv = 20;
      else if (pm == 4 && pa == 66) iv = 60;
      next = t + iv;
    }
  }
  return b;
}
// ---- per-frame battle logic ----
void dpBattleTick(int f) {
  switch (dpSt) {
    case DP_BATTLE:
      if (f % 15 == 0) dpAlertBlink = !dpAlertBlink;
      break;
    case DP_BSTART: {  // entrance, blink, then deal the hand
      int entryLen = (dpEnemySpriteWidth() == 24) ? 96 : 0;
      if (f <= entryLen && entryLen) {
        if (f <= 48) dpEnemyEntryX = -16 + f / 3;
        else dpEnemyEntryY = -8 + ((f - 48) / 12) * 4;
        break;
      }
      int blinkT = f - entryLen;
      if (blinkT < 30) break;                        // pre-blink hold
      int counter = (blinkT - 30) / 30;
      if (counter >= 2) { dpGo(DP_PREBM); }
      break;
    }
    case DP_PREBM:  // cards slide in two pixels every other frame
      if (dpPreCards <= 0) { dpGo(DP_BMENU); break; }
      if (f % 2 == 0) {
        dpPreX -= 2;
        int end = -((dpPreCards - 1) * 16 + 16);
        if (dpPreX < end) dpGo(DP_BMENU);
      }
      break;
    case DP_SELCARD:
      if (dpSelSwipe && dpSelTimer < 120) dpSelTimer++;
      break;
    case DP_SELEVO:
      if (dpSelSwipe && dpSelTimer < 120) dpSelTimer++;
      break;
    case DP_USECARD:
      if (f == 90 || f == 105) { /* flash → result screen */ }
      if (f == 105) {  // Alarm_3: apply, then hand over
        dpCardApply(dpSelCard, dpSelStatus, dpSelCounter);
        if (dpSelCounter) { dpTdBoost = (dpSelCard == 1 || dpSelCard == 3) ? 4 : 5; dpGo(DP_TDEF); }
        else { dpKeepStats = true; dpGo(DP_COMBAT); }
      }
      break;
    case DP_EVOANIM: {  // obj_evo_animation: flicker -> 36f clip -> new form drops in
      if (f < 216) break;
      if (f == 216) { dpEvoPosY = -8; break; }        // image 35 reached: switch form
      if (f < 246) break;
      if (f < 306) { dpEvoPosY = -4; break; }
      dpEvoPosY = 0;
      if (f >= 426) dpGo(DP_COMBAT);                  // 120f hold, then the fight
      break;
    }
    case DP_COMBAT:   // one frame: stats are set on entry, go swing
      if (f >= 1) dpGo(DP_TATK);
      break;
    case DP_TATK:
      if (f == 30) {
        if (dpTurn == 0) { dpProjX = 8; dpUseMineAtk = true; }
        else { dpProjX = (dpEnemySpriteWidth() == 24) ? 24 : 24; dpUseEnemyAtk = true; }
        dpSound("dv1atk");
      }
      if (f >= 130) dpGo(DP_TCOL);
      break;
    case DP_TCOL:
      if (f >= dpTcolTime) {
        if (dpUseMineAtk && dpUseEnemyAtk) {
          dpSaveTurn = dpTurn;
          if (dpMineAtk < dpEnemyAtk) { dpUseEnemyAtk = false; dpTurn = 1; }
          if (dpMineAtk > dpEnemyAtk) { dpUseMineAtk = false; dpTurn = 0; }
          if (dpMineAtk == dpEnemyAtk) {
            dpUseEnemyAtk = dpUseMineAtk = false;
            dpCounterAtk = false;
            if (dpTurnIdx == 0) { dpTurnIdx++; dpGo(DP_TATK); }
            else dpGo(DP_BMENU);
            break;
          }
        }
        dpGo(DP_TPREP);
      }
      break;
    case DP_TPREP:
      if (f >= 120) dpSelReady = true;               // cd_button cleared
      break;
    case DP_TDEF: {
      if (dpCounterAtk) dpTdBoost = 0;
      if (dpTdDeathT > 0) {                          // 60f death hold -> finish chain
        if (--dpTdDeathT == 0) dpGo(DP_FINDEV);
        break;
      }
      if (dpTdBoost > 0) {                           // boost presentation freezes the swing
        if (dpTdT3 == 0) dpTdT3 = (dpTdBoost == 4 || dpTdBoost == 5) ? 1 : 120;
        if (--dpTdT3 <= 0) {
          if (dpTdBoost == 3 || dpTdBoost == 4) {
            dpFlipTurn(); dpCounterAtk = true; dpGo(DP_TATK);
          } else { dpTdBoost = 0; dpTdT3 = 0; dpTdRolled = false; }
        }
        dpTdShowBoost = !dpTdShowBoost;
        break;
      }
      if (f == 1 && !dpTdRolled) {                   // dodge roll + approach projectile
        dpTdRolled = true;
        int rv = (dpTurn == 0) ? ((dpEnemySpd > dpMineSpd) ? 50 : 25) : ((dpMineSpd > dpEnemySpd) ? 50 : 25);
        if (rv > random(100)) dpTdDodge = 1;
        else dpTdT6 = 32;
      }
      if (f == 32) dpTdImpact = 1;
      if (dpTdT6 > 0 && --dpTdT6 == 0) dpSound("dv1hit");
      if (f % 30 == 0) dpTdAnim = !dpTdAnim;
      if (f >= dpTdNextLife) {
        if (dpTdLives == 2 || dpTdLives == 3) dpSound("dv1sel");
        if (dpTdLives == 3 && dpTdDodge <= 0) {       // damage lands
          if (dpTurn == 0) {
            dpEnemyHp -= dpMineAtk;
            if (dpEnemyHp <= 0) { dpEnemyHp = 0; dpTdDeathT = 60; dpIsHappy = true; break; }
          } else {
            dpMineHp -= dpEnemyAtk;
            if (dpMineHp <= 0) { dpMineHp = 0; dpTdDeathT = 60; dpIsHappy = false; break; }
          }
        }
        if (dpTdLives == 5) {                         // round over
          if (!dpCounterAtk) {
            if (dpTurn == 0) { dpTurn = 1; dpUseMineAtk = false; }
            else { dpTurn = 0; dpUseEnemyAtk = false; }
          }
          if (dpTurnIdx == 0) { dpTurnIdx++; dpGo(DP_TATK); }
          else { dpPreCards = 1; dpGo(DP_PREBM); }
          break;
        }
        dpTdImpact = 0;
        dpTdLives++;
        dpTdNextLife += 60;
      }
      break;
    }
    case DP_ENEMYEVO: {  // boss second phase: shape-shift then straight back to the menu
      DpBossEvo b = dpBossEvoAt(f);
      if (b.menu == 4 && b.anim >= 81) {              // final alarm: swap the enemy in
        dpEnemyId = dpNewEnemyId;
        dpEnemyHp = dpEnemyStats[dpEnemyId][0];
        dpEnemyEntryX = 0; dpEnemyEntryY = 0;
        dpLoadBattleStats();
        dpGo(DP_BMENU);
      }
      break;
    }
    case DP_FINDEV: {  // obj_finish_devolve/Alarm_0: 15-stage dissolvable flicker
      if (f >= 405) { dpFinishBattle(dpIsHappy); break; }
      dpDevSeg = dpDevSegForFrame(f);
      break;
    }
    case DP_BSWAP:                                   // obj_battle_swap: confirm then hand over
      if (!dpSwapLocked) break;
      if (++dpSwapTimer >= 330) {                    // obj_battle_swap/Alarm_1
        dp.cur = dpSwapSel; dpCurEvo = 0;
        dpMineHp = dpPartners[dp.cur].evo[0].hp;
        dpParty[dp.cur] = false;
        dpSwapUsed = true;
        dpSaveNow();
        dpPreCards = 1; dpGo(DP_PREBM);
      }
      break;
    case DP_FINB:
      if (dpFinPosX > 8) { if (f % 3 == 0) dpFinPosX--; }
      else {
        if (dpFinCount) dp.battles++;
        if (dpFinCount && dpFinHappy && dpEnemyHp <= 0) dp.wins++;   // source never counts; we count fights and kills
        dpSaveNow();
        dpGo(DP_WALK);
        Serial.printf("DP result happy=%d mHp=%ld eHp=%ld dist=%ld battles=%ld wins=%ld cur=%d\n",
                      dpFinHappy ? 1 : 0, (long)dpMineHp, (long)dpEnemyHp, (long)dp.distance,
                      (long)dp.battles, (long)dp.wins, dp.cur);
        if (dpFinHappy) { dpWalkHappy = true; dpAfterT = 240; }
        else { dpWalkSad = true; dp.distance += 500; dpAfterT = 270; }
      }
      break;
    default: break;
  }
}

// ---- battle keys ----
bool dpBattleKey(char key, bool hold) {
  if (hold) {                        // the GML's other arrow key: cycle backwards
    if (key == 'B') {
      if (dpSt == DP_BMENU) {
        int n = (dpBMenuSel + 4) % 5;
        if (dpSwapUsed && n == 2) n = (n + 4) % 5;
        dpBMenuSel = n; dpSound("dv1sel");
      } else if (dpSt == DP_SELCARD && !dpSelSwipe) {
        dpSelIdx = (dpSelIdx + 3) % 4; dpSound("dv1sel");
      } else if (dpSt == DP_SELEVO && !dpSelSwipe) {
        int n = dpSelIdx - 1; if (n < 1) n = dp.evoCards; dpSelIdx = n; dpSound("dv1sel");
      } else if (dpSt == DP_TPREP && !dpSelSwipe) {
        int n = dpSelIdx - 1; if (n < 1) n = 4; dpSelIdx = n; dpSound("dv1sel");
      } else if (dpSt == DP_BSWAP && !dpSwapLocked) {
        int n = dpSwapSel;
        for (int i = 0; i < 7; i++) { n = (n + 6) % 7; if (dpParty[n] && n != dp.cur) break; }
        if (dpParty[n] && n != dp.cur) { dpSwapSel = n; dpSound("dv1sel"); }
      }
    }
    return dpBattleState();
  }
  switch (dpSt) {
    case DP_BATTLE:
      if (key == 'A' || key == 'B') { dpSound("dv1sel"); dpGo(DP_BSTART); }
      else if (key == 'C') { dpSound("dv1enc"); if (++dpAlertCancels > 2) dpFinishBattle(false); }
      return true;
    case DP_BSTART: case DP_PREBM: case DP_USECARD: case DP_EVOANIM: case DP_COMBAT:
    case DP_TATK: case DP_FINDEV: case DP_FINB: case DP_ENEMYEVO:
      return true;   // pure animation screens: input is ignored
    case DP_BMENU: {
      auto next = [](int i, int d) {
        int n = (i + d + 5) % 5;
        return n;
      };
      if (key == 'B') {
        int n = next(dpBMenuSel, 1);
        if (dpSwapUsed && n == 2) n = next(n, 1);
        Serial.printf("BMENU B %d -> %d\n", dpBMenuSel, n);
        dpBMenuSel = n; dpSound("dv1sel");
      } else if (key == 'C') {
        dpSound("dv1cancel");
      } else if (key == 'A') {
        dpSound("dv1sel");
        switch (dpBMenuSel) {
          case 0: dpGo(DP_SELCARD); break;
          case 1: if (dp.evoCards > 0) dpGo(DP_SELEVO); else dpSound("dv1cancel"); break;
          case 2: {
            bool has = false;
            for (int i = 0; i < 7; i++) if (dpParty[i] && i != dp.cur) has = true;
            Serial.printf("BMENU swap: cur=%d has=%d party=%d%d%d%d%d%d%d\n", dp.cur, has ? 1 : 0,
                          dpParty[0], dpParty[1], dpParty[2], dpParty[3], dpParty[4], dpParty[5], dpParty[6]);
            if (has) dpGo(DP_BSWAP); else dpSound("dv1cancel");
            break;
          }
          case 3: {  // flee: 20% (always on a boss tile)
            int chance = random(100);
            if (dp.distance == 0) chance = 100;
            dpFinishDevolve(20 > chance);
            break;
          }
          case 4: dpGo(DP_COMBAT); dpDealCards(); break;
        }
      }
      return true;
    }
    case DP_SELCARD:
      if (key == 'B') {
        if (!dpSelSwipe) { dpSelIdx = (dpSelIdx + 3) % 4; dpSound("dv1sel"); }
      } else if (key == 'C') {
        if (dpSelSwipe) { dpSelSwipe = 0; dpSelTimer = 0; dpSound("dv1cancel"); }
        else { dpPreCards = 0; dpGo(DP_BMENU); }
      } else if (key == 'A') {
        if (!dpSelSwipe && dpCardHand[dpSelIdx] != -4) { dpSelSwipe = 1; dpSelTimer = 0; dpSound("dv1sel"); }
      }
      return true;
    case DP_SELEVO:
      if (key == 'B') {
        if (!dpSelSwipe) {
          int n = dpSelIdx + 1;
          if (n > dp.evoCards) n = 1;
          dpSelIdx = n; dpSound("dv1sel");
        }
      } else if (key == 'C') {
        if (dpSelSwipe) { dpSelSwipe = 0; dpSelTimer = 0; dpSound("dv1cancel"); }
        else { dpPreCards = 0; dpGo(DP_BMENU); }
      } else if (key == 'A') {
        if (!dpSelSwipe) { dpSelSwipe = 1; dpSelTimer = 0; dpSound("dv1sel"); }
      }
      return true;
    case DP_TPREP:
      if (key == 'B') {
        if (!dpSelSwipe) {
          int n = dpSelIdx + 1;
          if (n > 4) n = 1;
          dpSelIdx = n; dpSound("dv1sel");
        }
      } else if (key == 'C') {
        if (dpSelSwipe) { dpSelSwipe = 0; dpSelTimer = 0; dpSound("dv1cancel"); }
        else { dpTdBoost = 0; dpGo(DP_TDEF); }
      } else if (key == 'A') {
        if (dpSelReady && !dpSelSwipe) {
          if (dpSelIdx == 0) dpSelIdx = 1;
          else if (dpCardHand[dpSelIdx - 1] != -4) { dpSelSwipe = 1; dpSelTimer = 0; dpSound("dv1sel"); }
        }
      }
      return true;
    case DP_TCOL:
      if (key == 'C' || key == 'A') dpPresses++;     // mashing feeds the defense roll
      return true;
    case DP_BSWAP: {
      if (dpSwapLocked) return true;
      if (key == 'B') {
        int n = dpSwapSel;
        for (int i = 0; i < 7; i++) { n = (n + 1) % 7; if (dpParty[n] && n != dp.cur) break; }
        if (dpParty[n] && n != dp.cur) { dpSwapSel = n; dpSound("dv1sel"); }
      } else if (key == 'C') { dpPreCards = 0; dpGo(DP_BMENU); }
      else if (key == 'A') {
        if (dpSwapSel != dp.cur) { dpSwapLocked = true; dpSwapTimer = 0; dpSound("d3enc"); }
      }
      return true;
    }
    default:
      return false;
  }
}


// ================= event chain (stage 4) =================
// obj_event -> obj_start_event -> recover / run / shop / save; obj_lose_card;
// finish_2..5; obj_swap_map; obj_game + obj_game_dpower. Frame timelines are
// replayed from the GML alarm chains (6f walk steps, 30f blinks).

bool dpEventState() {
  return dpSt == DP_EVENT || dpSt == DP_FINISH || dpSt == DP_SWAPMAP || dpSt == DP_EVWALK ||
         dpSt == DP_EVREC || dpSt == DP_EVRUN || dpSt == DP_EVSHOP || dpSt == DP_EVSAVE ||
         dpSt == DP_LOSECARD || dpSt == DP_GAME || dpSt == DP_GAMEDONE;
}

// thief cast: Impmon, or Makuramon once Impmon has been recruited (chars[4])
const char* dpThief(int pose) {   // 0 stop / 1 happy / 2 step
  if (dp.unlocked[4])
    return pose == 1 ? "spr_makura_happy" : pose == 2 ? "spr_makura_step" : "spr_makura";
  return pose == 1 ? "spr_imp_happy" : pose == 2 ? "spr_imp_step" : "spr_imp";
}
// partner pose sprite by index (pose 0 idle 1 step 2 defeat 3 happy)
const char* dpCharPose(int ch, int pose) { return dpPartners[ch].pose[pose]; }
// Kalumon sprite set
const char* dpKalu(int pose) {   // 0 stop / 1 happy / 2 step / 3 defeat
  static const char* const k[4] = {"spr_kalu", "spr_kalu_happy", "spr_kalu_step", "spr_kalu_defeat"};
  return k[pose];
}

// obj_start_event/Step_0: roll 0..2 with forced slots and eligibility re-rolls
void dpEventDispatch() {
  bool veemon = dpEvVeemon;
  int countAvail = 0, countParty = 0;
  for (int i = 0; i < 7; i++) { if (dp.unlocked[i]) countAvail++; if (dp.party[i]) countParty++; }
  bool more = countAvail > countParty;
  if (veemon) { dp.unlocked[6] = true; more = true; dpSaveNow(); }
  for (int guard = 0; guard < 64; guard++) {
    int roll = random(3);
    if (dp.areaEnc[dp.area] == 0 && dp.distance == 0) roll = 2;   // card-shop slot
    if (dp.areaEnc[dp.area] == 1 && dp.distance == 0) roll = 3;   // Calumon rescue slot
    if (veemon) roll = 0;
    if (dpForceEvent >= 0 && dpForceEvent <= 3) roll = dpForceEvent;
    if (roll == 0 && more) { dpGo(DP_EVREC); return; }
    if (roll == 1 && countParty > 2 && dp.map != 5) { dpGo(DP_EVRUN); return; }
    if (roll == 2) { dpGo(DP_EVSHOP); return; }
    if (roll == 3) { dpGo(DP_EVSAVE); return; }
  }
  dpGo(DP_EVSHOP);   // unreachable fallback
}

// area settlement shared by the shop exit and the aftermath (obj_event_shop/Alarm_0)
void dpAreaSettle() {
  dp.areaStatus[dp.area] = 2; dp.areaEnc[dp.area] = 0;
  dp.area++;
  if (dp.areaEnc[0] == 0 && dp.areaEnc[1] == 0 && dp.areaEnc[2] == 0 && dp.areaStatus[3] == 0) {
    dp.areaStatus[3] = 1;
    dp.distance = dpMapDistance[dp.map][dp.area];
    dpSaveNow();
    dpGo(DP_MAP); dpMapUnlock = true; dpMapUnlockPhase = 0;   // unlock_final_area
    return;
  }
  if (dp.area > 2) dp.area = 0;
  dp.distance = dpMapDistance[dp.map][dp.area];
  dpSaveNow();
  dpGo(DP_MAP);
}

void dpEventEnter(DpState s) {
  switch (s) {
    case DP_EVENT: {  // obj_event Create
      dpSound("dv1enc");
      dpLastWasBattle = false;
      dpEvShow = true; dpEvCancels2 = 0;
      bool fullParty = true;
      for (int i = 0; i < 6; i++) if (!dp.party[i]) fullParty = false;
      dpEvVeemon = (dp.areaEnc[dp.area] == 0 && dp.distance == 0 && dp.map == 5 && fullParty &&
                    dp.cards[0] == 4 && dp.cards[1] == 4 && dp.cards[2] == 4 && dp.cards[3] == 4 &&
                    dp.areaStatus[3] == 1);
      break;
    }
    case DP_EVWALK: dpEvX = 8; dpEvAnim = false; break;        // obj_start_event
    case DP_EVREC: {                                           // obj_event_recover: recruit next slot
      dpEvIdx = 0;
      for (int i = 0; i < 7; i++) if (!dp.party[i]) { dpEvIdx = i; dp.party[i] = true; break; }
      dpSaveNow();
      dpEvX = 0; dpEvMenu = 0; dpEvHappy = false;
      break;
    }
    case DP_EVRUN:                                             // obj_event_run
      dpEvX = 8; dpEvMenu = 0; dpEvPush = 0; dpEvAnim = true; dpEvT = 0;
      break;
    case DP_EVSHOP: {                                          // obj_event_shop
      dpEvPrice = (2 + random(5)) * 5;                         // irandom(2..6)*5
      for (int i = 0; i < 4; i++) dpEvShopList[i] = random(4);
      dpEvKeeper = random(3);
      dpEvCur = 0; dpEvBuy = -1; dpEvPhase = 0; dpEvT = 0; dpEvShow = true;
      break;
    }
    case DP_EVSAVE: {                                          // obj_event_save
      dpEvEvoCard = (dp.map < 3) ? dp.map + 1 : 3;             // map 0/1/2 -> card 1/2/3
      if (dp.map == 0 && dp.evoCards != 5 && dp.unlocked[6]) dpEvEvoCard = 5;
      dpEvMenu = 0; dpEvX = 32; dpEvEnergy = 10; dpEvInteractive = false;
      dpEvT = 0; dpEvShow = true; dpEvAnim = false;
      break;
    }
    case DP_LOSECARD:                                          // obj_lose_card (card picked by caller)
      dp.cards[dpEvCard]--;                                    // Alarm_0 contador==0
      dpSaveNow();
      dpEvPhase = 0; dpEvX = 0; dpEvT = 0; dpEvMenu = 0; dpEvShow = true;
      break;
    case DP_FINISH: {                                          // finish_2..5 by map
      dpEvX = 32; dpEvMenu = 0; dpEvPhase = dp.map; dpEvT = 0; dpEvShow = true; dpEvAnim = false;
      if (dp.map == 3) {                                       // finish_3: recruit Lopmon/Cyberdramon
        if (dp.unlocked[3]) { dp.unlocked[5] = true; dp.party[5] = true; }
        else { dp.unlocked[3] = true; dp.party[3] = true; }
        dpSaveNow();
      }
      break;
    }
    case DP_SWAPMAP:                                           // obj_swap_map
      dpEvX = 32; dpEvMenu = 0; dpEvT = 0; dpEvShow = true;
      dpSound("d3newmap");
      break;
    case DP_GAME: {                                            // obj_game Create
      for (int i = 0; i < 7; i++) dpGaPos[i] = 0;
      dpGaCur = 0; dpGaPoints = 0; dpGaBonus = 0; dpGaBonusPts = 0; dpGaTime = 30;
      dpGaOver = false; dpEvT = 0;
      dpSound("dv1ready");
      break;
    }
    case DP_GAMEDONE: {                                        // obj_game_dpower
      int gain = (dpGaPoints + 2) / 5 + (dpGaBonusPts + 2) / 5;  // round(n/5)
      dp.dpower += gain; if (dp.dpower > 99) dp.dpower = 99;
      dpSaveNow();
      break;
    }
    default: break;
  }
}

void dpEventTick(int f) {
  switch (dpSt) {
    case DP_EVENT:
      if (f % 30 == 0) dpEvShow = !dpEvShow;
      break;
    case DP_EVWALK: {   // walk off-screen then dispatch
      if (f % 6 == 0) {
        dpEvX--; dpEvAnim = !dpEvAnim;
        if (dpEvX <= -18) { dpEventDispatch(); return; }
      }
      break;
    }
    case DP_EVREC: {    // rescued partner walks in, celebrates, then finish_battle(happy)
      if (dpEvMenu == 0) {
        if (f % 6 == 0) {
          if (dpEvX < 24) { dpEvX++; dpEvAnim = !dpEvAnim; }
          else { dpEvMenu = 1; dpEvT = 0; dpEvHappy = true; }
        }
      } else {
        dpEvT++;
        if (f % 30 == 0) dpEvShow = !dpEvShow;
        if (dpEvT >= 180) dpFinishBattle(true, false);   // recruit celebration: not a battle
      }
      break;
    }
    case DP_EVRUN: dpRunTick(f); break;
    case DP_EVSHOP: dpShopTick(f); break;
    case DP_EVSAVE: dpSaveTick(f); break;
    case DP_LOSECARD: dpLoseTick(f); break;
    case DP_FINISH: dpFinishTick(f); break;
    case DP_SWAPMAP: {  // blink the next map, then the party walks in (obj_swap_map)
      if (dpEvMenu == 0) {
        if (f % 30 == 0) { dpEvShow = !dpEvShow; if (++dpEvT >= 4) { dpEvMenu = 1; dpEvT = 0; } }
      } else {
        int members = 0;
        for (int i = 0; i < 7; i++) if (dp.party[i] && i != dp.cur) members++;
        if (f % 6 == 0) {
          int stop = dpEvX + members * 16 + 32;
          if (stop > 8) { dpEvX -= 2; dpEvAnim = !dpEvAnim; }
          else if (++dpEvT >= 10) {          // alarm[1] 60f: apply the swap
            dp.map = (dp.map + 1) % 6; dp.area = 0;
            dp.distance = dpMapDistance[dp.map][0];
            for (int i = 0; i < 3; i++) dp.areaStatus[i] = 1;
            dp.areaStatus[3] = 0;
            dpRandomizeEncounters();
            dpSaveNow();
            dpGo(DP_MAP);
          }
        }
      }
      break;
    }
    case DP_GAME: dpGameTick(f); break;
    case DP_GAMEDONE:
      if (f >= 120) { dpMenuIdx = 3; dpGo(DP_MENU); }
      break;
    default: break;
  }
}

// ---- obj_event_run: thief chase ----
// contador 0..5 @6f appear, 6..8 @30f blink, 9..24 @6f thief walks to 24,
// 25 "MASH!" (A starts the window), 26..28 @30f, 29..116 @3f chase,
// 117 outcome: push>40 escape, else choose(5,7): dpower wiped / partner swapped.
void dpRunTick(int f) {
  if (dpEvMenu == 0) {                          // appearance, then the MASH! prompt
    if (f % 6 == 0 || (f >= 60 && f < 120 && (f - 60) % 30 == 0)) dpEvAnim = !dpEvAnim;
    if (f >= 126 && f < 222 && (f - 126) % 6 == 0) dpEvX++;
    if (f >= 222) { dpEvMenu = 1; dpSound("dv1enc"); }
    return;
  }
  if (dpEvMenu == 1 || dpEvMenu == 2) {          // mash window open until the chase starts
    if (f < 348) { if (f % 30 == 0) dpEvShow = !dpEvShow; return; }
    dpEvMenu = 4; dpSound("d3run");
  }
  if (dpEvMenu == 4) {                           // chase, then the verdict at 612
    if (f % 3 == 0) dpEvAnim = !dpEvAnim;
    if (f >= 612) {
      if (dpEvPush > 40) dpEvMenu = 10;
      else dpEvMenu = (random(2) == 0) ? 5 : 7;
      dpEvT = 0; dpEvX = 0;
      if (dpEvMenu == 5) dpSound("dv1sad");
    }
    return;
  }
  dpEvT++;
  int t = dpEvT;
  if (dpEvMenu == 5 || dpEvMenu == 6) {          // caught: dpower wiped
    if (t <= 270) { if (t % 30 == 0) dpEvShow = !dpEvShow; }   // 9 blinks
    else if (t == 271) dpEvMenu = 6;                            // stats screen
    else if (t == 361) { dp.dpower = 0; dpSaveNow(); }          // alarm 128
    else if (t >= 450) { dpWalkSad = true; dp.distance += 500; dpAfterT = 270; dpGo(DP_WALK); }
  } else if (dpEvMenu == 7 || dpEvMenu == 8 || dpEvMenu == 9) { // dragged off: partner replaced
    if (t <= 204) { if (t % 3 == 0) dpEvAnim = !dpEvAnim; }     // dragged left
    else if (t <= 237) { if (t % 30 == 0) dpEvShow = !dpEvShow; dpEvMenu = 8; }
    else if (t == 238) {                                        // alarm 192: swap the partner out
      dp.party[dp.cur] = false;
      int n = dp.cur;
      for (int i = 0; i < 7; i++) { n = (n + 1) % 7; if (dp.party[n]) break; }
      dp.cur = n; dp.distance += 500; dpSaveNow();
      dpEvMenu = 9; dpEvX = -8;
    } else if (t <= 490) { if (t % 6 == 0 && dpEvX < 16) { dpEvX++; dpEvAnim = !dpEvAnim; } }
    else if (t >= 520) dpGo(DP_WALK);
  } else if (dpEvMenu == 10 || dpEvMenu == 11) { // escaped clean
    if (t <= 129) { if (t % 3 == 0) dpEvAnim = !dpEvAnim; }     // thief bolts left
    else if (t <= 252) { if (t % 3 == 0) dpEvAnim = !dpEvAnim; } // treadmill chase
    else if (t <= 432) { if (t % 60 == 0) dpEvShow = !dpEvShow; dpEvMenu = 11; }
    else if (t > 432) { dpWalkHappy = true; dpAfterT = 240; dpGo(DP_WALK); }
  }
}

// ---- obj_event_shop ----
void dpShopTick(int f) {
  dpEvT++;
  if (dpEvBuy == -1) {                                   // intro blink (8 beats)
    if (dpEvPhase >= 8) dpEvBuy = 0;
    else if (dpEvT >= 30) { dpEvT = 0; dpEvShow = !dpEvShow; dpEvPhase++;
                            if (dpEvPhase == 5) dpSound("d3happy"); }
    return;
  }
  if (dpEvBuy == -2) {                                   // outro blink, then settle
    if (dpEvPhase >= 11) {
      if (dp.distance == 0 && dp.area != 3) dpAreaSettle();
      else dpGo(DP_WALK);
      return;
    }
    if (dpEvT >= 30) { dpEvT = 0; dpEvShow = !dpEvShow; dpEvPhase++; }
    return;
  }
  if (dpEvBuy == 3 && dpEvT >= 90) { dpEvBuy = 5; dpEvT = 0; dp.cards[dpEvShopList[dpEvCur]]++; dpSound("dv1sel"); return; }
  if (dpEvBuy == 5 && dpEvT >= 60) { dpEvBuy = 2; dpEvT = 0; return; }
  if (dpEvBuy == 2 && dpEvT >= 90) { dpEvBuy = 4; dpEvT = 0; dp.dpower -= dpEvPrice; dpSaveNow(); dpSound("dv1sel"); return; }
  if (dpEvBuy == 4 && dpEvT >= 90) {
    dpEvShopList[dpEvCur] = -4;
    dpEvBuy = (dp.distance == 0) ? (int8_t)0 : (int8_t)-2;
    dpEvPhase = 4; dpEvT = 0;
    return;
  }
  if ((dpEvBuy == -3 || dpEvBuy == -4) && dpEvT >= 90) { dpEvBuy = 0; dpEvT = 0; }
}

// ---- obj_event_save: Calumon rescue ----
void dpSaveTick(int f) {
  dpEvT++;
  int t = dpEvT;
  switch (dpEvMenu) {
    case 0:   // Calumon walks off left; at -16 the thief appears
      if (t % 6 == 0) { dpEvX--; dpEvAnim = !dpEvAnim;
        if (dpEvX <= -16) { dpSound("dv1alert"); dpEvMenu = 1; dpEvX = 8; dpEvT = 0; dpEvShow = true; } }
      break;
    case 1:   // thief blinks 8x6f then walks to -18
      if (t <= 48) { if (t % 6 == 0) dpEvShow = !dpEvShow; }
      else if (t % 6 == 0) { dpEvX--; dpEvAnim = !dpEvAnim;
        if (dpEvX <= -18) { dpEvMenu = 2; dpEvX = 32; dpEvT = 0; } }
      break;
    case 2:   // Calumon + thief close in to x=16
      if (t % 6 == 0) { dpEvX--; dpEvAnim = !dpEvAnim;
        if (dpEvX <= 16) { dpEvMenu = 3; dpEvT = 0; } }
      break;
    case 3:   // face-off: two 60f blinks, then READY-SET-GO
      if (t >= 60) { dpEvShow = !dpEvShow; dpEvT = 0; dpEvPhase++;
        if (dpEvPhase >= 2) { dpEvMenu = 4; dpEvX = 32; dpEvT = 0; dpEvPhase = 0; } }
      break;
    case 4:   // ready_set_go sweeps right->left, two hold frames, then the 5s mash window
      if (!dpEvInteractive) {
        if (dpEvPhase == 0) {
          if (t % 6 == 0) { dpEvX--;
            if (dpEvX == 10) dpSound("dv1ready");
            if (dpEvX <= -9) { dpEvPhase = 1; dpEvT = 0; } }
        } else if (dpEvPhase == 1) { if (t >= 60) { dpEvPhase = 2; dpEvT = 0; } }
        else if (t >= 60) { dpEvInteractive = true; dpEvT = 0; dpEvX2 = 0; }
      } else if (t >= 300) { dpEvMenu = 5; dpEvT = 0; dpEvPhase = 0; }   // window closed
      break;
    case 5:   // shake it off or fail
      if (dpEvEnergy != 0) { dpEvMenu = 6; dpEvT = 0; dpSound("dv1sad"); }
      else if (t % 6 == 0) { dpEvX--; dpEvAnim = !dpEvAnim;
        if (dpEvX <= -42) { dpEvMenu = 7; dpEvX = 0; dpEvT = 0; dpEvShow = true; } }
      break;
    case 6:   // failed: mocked, sad, distance+500
      if (t <= 300) { if (t % 15 == 0) dpEvShow = !dpEvShow; }
      else { dpWalkSad = true; dp.distance += 500; dpAfterT = 270; dpGo(DP_WALK); }
      break;
    case 7:   // thief drags Calumon away
      if (t <= 96) { if (t % 6 == 0) { dpEvX--; dpEvAnim = !dpEvAnim; } }
      else if (t <= 216) { if (t % 30 == 0 || (t > 120 && t % 10 == 0)) dpEvShow = !dpEvShow; }
      else if (t > 240) { dpEvMenu = 8; dpEvX = 0; dpEvT = 0; dpEvShow = true; }
      break;
    case 8: { // saved: celebration + evolution card + dpower 99
      if (t <= 150) { if (t % 30 == 0) dpEvShow = !dpEvShow; }             // happy blink
      else if (t <= 210) { if (t % 6 == 0) dpEvShow = !dpEvShow; }         // card blink
      else if (t <= 306) { if (t % 6 == 0) { dpEvX++; dpEvAnim = !dpEvAnim; } }  // walk in
      else if (t <= 336) ;                                                  // pose
      else if (t <= 432) { if (t % 6 == 0) dpEvX--; }                       // walk out
      else if (t <= 442) ;
      else if (t <= 592) { if (t % 30 == 0) dpEvShow = !dpEvShow; }         // evo card reveal
      else if (t <= 652) { if (t == 593 + 30) { dp.dpower = 99; dpSaveNow(); } }
      else if (t > 712) {
        if (dp.evoCards < dpEvEvoCard) dp.evoCards = dpEvEvoCard;
        dpSaveNow();
        dpWalkHappy = true; dpAfterT = 240; dpGo(DP_WALK);
      }
      break;
    }
  }
}

// ---- obj_lose_card ----
void dpLoseTick(int f) {
  dpEvT++;
  int t = dpEvT;
  // phase boundaries in alarm firings (contador): blink 0-8, walk 9-29, back 30-44,
  // hold 44, steal 45-75, show 76-95, reveal 96-103, count 104-105, end 106
  if (t <= 66) { if (t % 6 == 0) dpEvAnim = !dpEvAnim; }                 // appear blink
  else if (t <= 156) { if (t % 30 == 0) dpEvAnim = !dpEvAnim; }          // stare
  else if (t <= 258) { if (t % 6 == 0) { dpEvX++; dpEvAnim = !dpEvAnim; } } // walk right (16 steps)
  else if (t <= 264) { dpEvPhase = 1; dpEvX = -16; }
  else if (t <= 348) { if (t % 6 == 0) { dpEvX++; dpEvAnim = !dpEvAnim; } } // walk back
  else if (t <= 378) { dpEvPhase = 2; }                                   // card lifted
  else if (t <= 570) { if (t % 6 == 0) { dpEvX--; dpEvAnim = !dpEvAnim; } } // thief backs away
  else if (t <= 576) { dpEvPhase = 3; dpEvX = 20; }
  else if (t <= 708) { if (t % 6 == 0) { dpEvX--; dpEvAnim = !dpEvAnim; } } // flee left
  else if (t <= 840) { dpEvPhase = 4; if (t % 30 == 0) dpEvShow = !dpEvShow; } // gloat
  else if (t <= 960) { dpEvPhase = 5; }                                   // was N+1
  else if (t <= 1080) { dpEvPhase = 6; }                                  // now N
  else dpGo(DP_WALK);
}

// ---- finish_2..5 (map finale cutscenes) ----
void dpFinishTick(int f) {
  dpEvT++;
  int t = dpEvT;
  switch (dpEvPhase) {
    case 2:   // finish_2: thief mugs Calumon; you arrive; thief flees
      if (t <= 312) { if (t % 6 == 0) { dpEvX--; dpEvAnim = !dpEvAnim; } }      // kalu walks off
      else if (t <= 372) { dpEvMenu = 1; if (t % 10 == 0) dpEvShow = !dpEvShow; } // thief blinks
      else if (t <= 498) { dpEvMenu = 2; dpEvX = 32 - (t - 372) / 6; if ((t - 372) % 6 == 0) dpEvAnim = !dpEvAnim; }
      else if (t <= 606) { dpEvMenu = 3; dpEvX = 48 - min(16, (t - 498) / 6); if ((t - 498) % 6 == 0) dpEvAnim = !dpEvAnim; }
      else if (t <= 681) { if (t % 15 == 0) dpEvShow = !dpEvShow; }             // flash
      else if (t <= 741) { dpEvMenu = 4; dpEvX = 0; }                           // hold
      else if (t <= 1005) { if (t % 6 == 0) { dpEvX--; dpEvAnim = !dpEvAnim; } } // both leave
      else if (t >= 1065) dpGo(DP_SWAPMAP);
      break;
    case 3: { // finish_3: recruit Lopmon (or Cyberdramon when Lopmon is owned)
      if (t <= 300) { if (t % 30 == 0 || (t > 120 && t % 6 == 0)) dpEvShow = !dpEvShow; } // reveal blink
      else if (t <= 414) { dpEvMenu = 1; dpEvX = 32 - min(18, (t - 300) / 6); if ((t - 300) % 6 == 0) dpEvAnim = !dpEvAnim; } // walk in
      else if (t <= 534) { if (t % 30 == 0) dpEvShow = !dpEvShow; }
      else if (t <= 840) { dpEvMenu = 2; }                                      // happy reveal
      else if (t >= 870) dpGo(DP_SWAPMAP);
      break;
    }
    case 4:   // finish_4: Calumon rescue -> evo card 4
      if (t <= 300) { if (t % 30 == 0 || (t > 120 && t % 6 == 0)) dpEvShow = !dpEvShow; }
      else if (t <= 414) { dpEvMenu = 1; dpEvX = 32 - min(18, (t - 300) / 6); if ((t - 300) % 6 == 0) dpEvAnim = !dpEvAnim; }
      else if (t <= 534) { if (t % 30 == 0) dpEvShow = !dpEvShow; }
      else if (t <= 1140) { dpEvMenu = 2; if (t % 30 == 0) dpEvShow = !dpEvShow; } // card payout beats
      else if (t >= 1170) {
        if (dp.evoCards < 4) dp.evoCards = 4;
        dpSaveNow();
        dpGo(DP_SWAPMAP);
      }
      break;
    case 5: { // finish_5: partner parade, Impmon reveal, Mephistomon teaser
      // 4 pairs x (walk 16px + blink ~150f) ≈ 380f each; impmon cutscene inserted after pair 1
      int pair = t / 380;
      if (pair < 4) {
        dpEvMenu = pair;
        int lt = t % 380;
        if (lt <= 96) { dpEvX = 32 - lt / 6; if (lt % 6 == 0) dpEvAnim = !dpEvAnim; }
        else if (lt <= 300) { if ((lt - 96) % 30 == 0) dpEvShow = !dpEvShow; }
        else { dpEvShow = true; }
        if (pair == 1 && !dp.unlocked[4] && lt >= 300) {   // Impmon reveal -> recruit
          dp.unlocked[4] = true; dp.party[4] = true; dpSaveNow();
          dpSound("d3happy");
        }
      } else {
        int lt = t - 4 * 380;
        dpEvMenu = 4;   // finale: thanks / blackscreen / mephistomon
        if (lt <= 180) { if (lt % 30 == 0) dpEvShow = !dpEvShow; dpEvX2 = 0; }
        else if (lt <= 240) { if (lt % 6 == 0) dpEvShow = !dpEvShow; }
        else if (lt <= 312) { dpEvShow = true; dpEvX2 = min(8, (lt - 240) / 6) * 2 - 16; }  // rises
        else if (lt <= 480) { if (lt % 15 == 0) dpEvShow = !dpEvShow; }
        else if (lt <= 660) { dpEvShow = true; dpEvX2 -= 1; }                                // exits
        else if (t >= 4 * 380 + 700) dpGo(DP_SWAPMAP);
      }
      break;
    }
  }
}

// ---- obj_game: whack-a-mole ----
int dpGaBonusAt = 0;   // frame at which the next bonus pattern lands
void dpBonusStep();
void dpGameTick(int f) {
  if (dpGaOver) {
    dpEvT++;
    if (dpEvT >= 180) dpGo(DP_GAMEDONE);
    return;
  }
  dpEvT++;
  if (dpEvT % 60 == 0) {                    // alarm[1]: countdown runs from Create (lead-in included)
    if (dpGaBonus == 0) {
      dpGaTime--;
      if (dpGaTime <= 0) { dpGaOver = true; dpEvT = 0; dpSound("dv1sad"); return; }
    }
  }
  if (dpEvT % 30 == 0 && dpGaBonus == 0) {  // alarm[3]: random mole (board shows after 240f)
    dpGaPos[random(7)] = random(3);
  }
  // bonus patterns (alarm[3] re-armed per pattern)
  if (dpGaBonus > 0 && dpEvT >= dpGaBonusAt) dpBonusStep();
}
void dpBonusStep() {
  static const int patterns[10][7] = {
    {1,1,1,1,1,1,1},{1,0,1,0,1,0,1},{1,0,1,0,1,0,1},{0,1,0,1,0,1,0},{0,1,0,1,0,1,0},
    {1,0,2,0,1,0,2},{2,0,1,0,2,0,1},{0,2,0,2,0,2,0},{2,2,2,2,2,2,2},{0,0,0,0,0,0,0}};
  if (dpGaBonus == 1) { for (int i = 0; i < 7; i++) dpGaPos[i] = 0; dpGaCur = 0; dpGaBonusAt += 120; dpGaBonus = 2; return; }
  int idx = dpGaBonus - 2;                  // 2..10 -> pattern 0..8
  if (idx < 9) {
    for (int i = 0; i < 7; i++) dpGaPos[i] = patterns[idx][i];
    dpGaBonusAt += (idx == 0 || idx == 8) ? 300 : 180;
    dpGaBonus++;
  } else {                                   // back to the main round
    for (int i = 0; i < 7; i++) dpGaPos[i] = 0;
    dpGaBonus = 0; dpGaBonusAt = 0;
    dpSound("dv1start");
  }
}

// ---- keys ----
bool dpEventKey(char key, bool hold) {
  if (hold) {
    if (key == 'B') {   // reverse cycle where a list exists
      if (dpSt == DP_EVSHOP && dpEvBuy == 0) { dpEvCur = (dpEvCur + 3) % 4; dpSound("dv1sel"); }
      else if (dpSt == DP_GAME && !dpGaOver && dpGaBonus != 2) { dpGaCur = (dpGaCur + 6) % 7; dpSound("dv1sel"); }
    }
    return dpEventState();
  }
  switch (dpSt) {
    case DP_EVENT:
      if (key == 'A') {
        dpSound("dv1sel");
        if (dp.distance == 0 && dp.areaEnc[dp.area] == 0 && !dpEvVeemon) dpGo(DP_EVSHOP);  // card-shop area: straight in
        else dpGo(DP_EVWALK);
      } else if (key == 'B') { dpSound("dv1sel"); dpGo(DP_EVWALK); }
      else if (key == 'C') {  // three presses to bail (distance +500)
        dpSound("dv1enc");
        if (++dpEvCancels2 > 2) { dp.distance += 500; dpSaveNow(); dpGo(DP_WALK); }
      }
      return true;
    case DP_EVRUN:   // obj_event_run KeyPress_40: mash while the window is open
      if (key == 'A') {
        if (dpEvMenu == 1) dpEvMenu = 2;
        if (dpEvMenu == 2) { dpEvPush++; dpSound("dv1sel"); }
      }
      return true;
    case DP_EVSAVE:  // KeyPress_32: shake/tap drains the energy meter
      if (key == 'A' && dpEvInteractive) { if (dpEvEnergy > 0) dpEvEnergy--; }
      return true;
    case DP_EVSHOP:
      if (dpEvBuy == 0) {
        if (key == 'B') { dpEvCur = (dpEvCur + 1) % 4; dpSound("dv1sel"); }
        else if (key == 'C') { dpSound("dv1cancel"); dpEvBuy = -2; dpEvPhase = 4; dpEvT = 0; dpEvShow = true; }
        else if (key == 'A' && dpEvShopList[dpEvCur] != -4) { dpSound("dv1sel"); dpEvBuy = 1; dpEvT = 0; }
      } else if (dpEvBuy == 1) {
        int card = dpEvShopList[dpEvCur];
        int price = dpEvPrice + card * 5;
        if (key == 'C') { dpSound("dv1cancel"); dpEvBuy = 0; }
        else if (key == 'A') {
          if (price > dp.dpower) { dpSound("dv1cancel"); dpEvBuy = -3; dpEvT = 0; }
          else if (dp.cards[card] >= 4) { dpSound("dv1cancel"); dpEvBuy = -4; dpEvT = 0; }
          else { dpSound("dv1sel"); dpEvBuy = 3; dpEvT = 0; }
        }
      }
      return true;
    case DP_GAME:
      if (dpGaOver) return true;
      if (key == 'B' && dpGaBonus != 2) { if (dpGaCur < 6) { dpGaCur++; dpSound("dv1sel"); } return true; }
      if (key == 'C') { dpMenuIdx = 3; dpGo(DP_MENU); return true; }
      if (key == 'A') {
        int v = dpGaPos[dpGaCur];
        if (v == 2) { dpGaPos[dpGaCur] = -2; dpSound("dv1sel"); }
        else if (v == -2 || v == 1) {
          dpGaPos[dpGaCur] = -1;
          if (dpGaBonus == 0) { dpGaPoints += (v == -2) ? 2 : 1; if (++dpGaHalf >= 2) { dpGaTime++; dpGaHalf = 0; } }
          else dpGaBonusPts++;
          dpSound("dv1sel");
          if (dpGaBonus == 0 && dpGaPoints > 0 && dpGaPoints % 20 == 0) {
            dpGaBonus = 1; dpGaBonusPts += dpGaPoints; dpGaPoints = 0;
            dpGaBonusAt = dpEvT + 1;   // pattern chain starts next tick
          }
        } else dpSound("dv1cancel");
      }
      return true;
    case DP_GAMEDONE:
      if (key == 'A' || key == 'C') { dpMenuIdx = 3; dpGo(DP_MENU); }
      return true;
    default:
      return true;   // cutscenes take no input
  }
}

// ---- render ----
void dpEventRender(int f) {
  switch (dpSt) {
    case DP_EVENT: {  // obj_event/Draw_0
      bool shopArea = (dp.distance == 0 && dp.areaEnc[dp.area] == 0 && !dpEvVeemon);
      if (shopArea) {
        if (dpEvShow) dpSpr("spr_alert", 0, 0, 0);
        dpPose(dp.cur, dpEvShow ? 3 : 0, 8, 0, 0);
      } else {
        if (dpEvShow) dpSpr("spr_event", 0, 0, 0);
        dpPose(dp.cur, 0, 8, 0, 0);
      }
      break;
    }
    case DP_EVWALK:  // obj_start_event: partner walks off-screen
      dpSpr(dpCharPose(dp.cur, 1), dpEvX, 0, dpEvAnim ? 1 : 0);
      break;
    case DP_EVREC: { // obj_event_recover: the recruit walks in (flipped)
      int pose = dpEvHappy ? (dpEvShow ? 3 : 0) : 1;
      dpSpr(dpCharPose(dpEvIdx, pose), dpEvX, 0, dpEvHappy ? 0 : (dpEvAnim ? 1 : 0), true);
      break;
    }
    case DP_EVRUN: dpRunRender(f); break;
    case DP_EVSHOP: dpShopRender(f); break;
    case DP_EVSAVE: dpSaveRender(f); break;
    case DP_LOSECARD: dpLoseRender(f); break;
    case DP_FINISH: dpFinishRender(f); break;
    case DP_SWAPMAP: {  // obj_swap_map/Draw_0
      if (dpEvMenu == 0) {
        if (dpEvShow) {
          int next = (dp.map + 1) % 6;
          dpSpr("spr_maps", 0, 0, next);
          for (int a = 0; a < 4; a++)
            dpSpr("spr_map_cover", dpMapPos[next][a][0], dpMapPos[next][a][1], next == 5 ? 1 : 0);
        }
      } else {
        int d = 0;
        for (int i = 0; i < 7; i++)
          if (dp.party[i] && i != dp.cur) { dpSpr(dpCharPose(i, 1), dpEvX + d, 0, dpEvAnim ? 1 : 0); d += 16; }
        d += 32;
        int stop = dpEvX + d;
        if (stop != 8) dpSpr(dpCharPose(dp.cur, 1), dpEvX + d, 0, dpEvAnim ? 1 : 0);
        else dpSpr(dpCharPose(dp.cur, 0), dpEvX + d, 0, 0);
      }
      break;
    }
    case DP_GAME: {
      if (f < 240) { dpSpr("spr_game_ready", 0, 0, (f / 8) % 4); break; }   // obj_game image_speed 1
      if (dpGaOver) { dpSpr("spr_game_over", 0, 0, 0); break; }
      static const int gx[7] = {0, 4, 8, 12, 16, 20, 24};
      static const int gy[7] = {0, 8, 0, 8, 0, 8, 0};
      for (int i = 0; i < 7; i++) {
        int v = dpGaPos[i];
        if (v == 1) dpSpr("spr_point1", gx[i], gy[i], 0);
        else if (v == 2 || v == -2) dpSpr("spr_point2", gx[i], gy[i], 0);
        else if (v == -1) dpSpr("spr_happy", gx[i], gy[i], 0);
      }
      if (dpGaBonus != 2 || (f / 15) % 2 == 0) dpSpr("spr_target", gx[dpGaCur], gy[dpGaCur], 0);
      break;
    }
    case DP_GAMEDONE:  // obj_game_dpower: stats page with the new dpower
      dpSpr("spr_menu_stats", 0, 0, 2);
      dpNum(dp.dpower, 21, 8);
      break;
    default: break;
  }
}

void dpRunRender(int f) {
  const char* thief = dpThief(0);
  if (dpEvMenu == 0) {
    if (dpEvAnim) { dpSpr("spr_steal", dpEvX, 0, 0); dpSpr(dpThief(2), 8, 0, (f / 6) % 2); }
  } else if (dpEvMenu == 1) {
    dpSpr("spr_push", 0, 0, 0);
  } else if (dpEvMenu == 2) {   // mash meter
    dpSpr("spr_push", 0, 0, 1);
    if (dpEvPush > 10) dpSpr("spr_attack_run", 0, 8, 0);
    if (dpEvPush > 20) dpSpr("spr_attack_run", 8, 8, 0);
    if (dpEvPush > 30) dpSpr("spr_attack_run", 16, 8, 0);
    if (dpEvPush > 40) dpSpr("spr_attack_run", 24, 8, 0);
  } else if (dpEvMenu == 4) {   // chase: bobbing thief ahead of the partner
    int t = f - 348;
    int tx = (t < 96) ? (-16 + t / 6) : ((t / 9) % 2 ? 0 : 2);
    if (tx < 0) tx = 0;
    dpSpr("spr_steal", tx, 0, dpEvAnim ? 0 : 1);
    dpSpr(dpCharPose(dp.cur, 1), 16, 0, dpEvAnim ? 1 : 0, true);
  } else if (dpEvMenu == 5) {   // caught: flash the victim
    if (dpEvShow) dpSpr(dpCharPose(dp.cur, 1), 16, 0, dpEvAnim ? 1 : 0, true);
    else dpSpr("spr_steal", 8, 0, 1);
  } else if (dpEvMenu == 6) {   // dpower zeroed
    dpSpr("spr_menu_stats", 0, 0, 2);
    dpNum(dp.dpower, 21, 8);
  } else if (dpEvMenu == 7 || dpEvMenu == 8) {  // dragged away
    int t = dpEvT;
    if (t <= 204) { dpSpr("spr_steal", 8, 0, dpEvAnim ? 0 : 1); dpSpr(dpCharPose(dp.cur, 1), 16 - t / 12, 0, dpEvAnim ? 1 : 0, true); }
    else if (dpEvShow) dpSpr(dpCharPose(dp.cur, 2), 16, 0, 0, true);
  } else if (dpEvMenu == 9) {   // replacement walks in
    if (dpEvX < 16) dpSpr(dpCharPose(dp.cur, 1), dpEvX, 0, dpEvAnim ? 1 : 0, true);
    else { if (dpEvShow) dpSpr("spr_question", 8, 0, 0); dpSpr(dpCharPose(dp.cur, 0), 16, 0, dpEvAnim ? 1 : 0, true); }
  } else if (dpEvMenu == 10) {  // escaped: thief bolts, partner gives chase
    int t = dpEvT;
    dpSpr("spr_steal", 16 - min(17, t / 6), 0, dpEvAnim ? 0 : 1);
    dpSpr(dpCharPose(dp.cur, 1), 16, 0, dpEvAnim ? 1 : 0, true);
  } else if (dpEvMenu == 11) {
    if (dpEvShow) dpSpr("spr_question", 8, 0, 0);
    dpSpr(dpCharPose(dp.cur, 0), 16, 0, 0, true);
  }
}

void dpShopRender(int f) {
  if (dpEvBuy == 0) {         // card picker
    dpSpr("spr_select_buy", 0, 0, 0);
    if (dpEvShopList[dpEvCur] == -4) dpSpr("spr_card_noone", 0, 0, 0);
    else dpSpr("spr_card_battle", 0, 0, dpEvShopList[dpEvCur]);
  } else if (dpEvBuy == 1) {  // price tag
    dpSpr("spr_buy", 0, 0, 0);
    dpNum(dpEvPrice + dpEvShopList[dpEvCur] * 5, 10, 8);
  } else if (dpEvBuy == 2 || dpEvBuy == 4 || dpEvBuy == -3) {  // dpower readout
    dpSpr("spr_menu_stats", 0, 0, 2);
    dpNum(dp.dpower, 21, 8);
  } else if (dpEvBuy == 3 || dpEvBuy == 5 || dpEvBuy == -4) {  // card stock
    int card = dpEvShopList[dpEvCur];
    if (dp.cards[card] != 0) dpSpr("spr_card_battle", 4, 0, card);
    else dpSpr("spr_card", 4, 0, 0);
    dpNum(dp.cards[card], 22, 8);
  } else if (dpEvPhase < 3) { // shop front
    if (dpEvShow) {
      if (dp.distance != 0) { dpSpr("spr_shop", 0, 0, 0); dpSpr(dpShopkeeper[dp.map < 3 ? dp.map : dpEvKeeper], 0, 0, 0); }
      else dpSpr("spr_card_shop", 0, 0, 0);
    }
  } else if (dpEvPhase <= 7) {  // keeper greeting
    if (dpEvShow) dpSpr(dpShopkeeper[dp.map < 3 ? dp.map : dpEvKeeper], 8, 0, 0);
    else { dpSpr(dpShopkeeper[dp.map < 3 ? dp.map : dpEvKeeper], 8, 0, 1); dpSpr("spr_happy", 24, 0, 0); }
  } else if (dpEvShow) {
    dpSpr("spr_thanks", 0, 0, 0);
  }
}

void dpSaveRender(int f) {
  int t = dpEvT;
  switch (dpEvMenu) {
    case 0: dpSpr(dpKalu(2), dpEvX, 0, dpEvAnim ? 1 : 0); break;
    case 1:
      if (dpEvShow) dpSpr((dpEvX == 8) ? dpThief(0) : dpThief(2), dpEvX, 0, dpEvAnim ? 1 : 0, true);
      break;
    case 2:
      dpSpr(dpKalu(0), 0, 0, 0);
      dpSpr(dpThief(2), dpEvX, 0, dpEvAnim ? 1 : 0);
      break;
    case 3:  // face-off
      dpSpr(dpKalu(0), 0, 0, 0, true);
      dpSpr(dpThief(0), 16, 0, dpEvAnim ? 1 : 0, true);
      break;
    case 4: {  // ready-set-go sweep + energy counter
      int sx = (dpEvPhase == 0) ? dpEvX : -9;
      dpSpr("spr_ready_set_go", sx, 0, dpEvInteractive ? 2 : dpEvPhase);
      dpPose(dp.cur, 0, sx + 25, 0, 0);
      dpNum(dpEvEnergy, 8, 8);
      break;
    }
    case 5:  // breaking free
      if (dpEvEnergy != 0) dpPose(dp.cur, 0, dpEvX + 25, 0, 0);
      else dpPose(dp.cur, 1, dpEvX + 25, 0, dpEvAnim ? 1 : 0);
      break;
    case 6:  // failed: the thief taunts
      if (dpEvShow) dpSpr(dpThief(0), 32, 0, (t / 10) % 2, true);
      else dpSpr(dpThief(1), 16, 0, 0);
      break;
    case 7:  // dragged away
      dpSpr(dpKalu(0), dpEvX, 0, 0, true);
      dpSpr(dpThief(2), 16 + dpEvX, 0, dpEvAnim ? 1 : 0, true);
      dpPose(dp.cur, 4, 16 + dpEvX, 0, 1);
      break;
    case 8: {  // saved: card + celebration
      if (t <= 150) { if (dpEvShow) dpSpr(dpKalu(1), 24, 0, 0); }
      else if (t <= 210) { if (dpEvShow) dpSpr("spr_card_evo_back", 8, 0, 0); }
      else if (t <= 306) dpSpr(dpKalu(2), dpEvX, 0, dpEvAnim ? 1 : 0, true);
      else if (t <= 336) dpSpr(dpKalu(0), dpEvX, 0, 0, true);
      else if (t <= 432) dpSpr(dpKalu(2), dpEvX, 0, dpEvAnim ? 1 : 0, true);
      else if (t <= 442) dpSpr(dpKalu(0), dpEvX, 0, 0, true);
      else if (t <= 592) { dpSpr(dpKalu(0), dpEvX, 0, 0, true); dpSpr("spr_evo_card", dpEvX, 0, dpEvEvoCard - 1); if (dpEvShow) dpPose(dp.cur, 0, dpEvX + 16, 0, 0); else dpPose(dp.cur, 3, dpEvX + 16, 0, 0); }
      else { dpSpr("spr_menu_stats", 0, 0, 2); dpNum(dp.dpower, 21, 8); }
      break;
    }
  }
}

void dpLoseRender(int f) {
  int t = dpEvT;
  if (dpEvPhase == 0) {
    if (dpEvAnim) { dpSpr("spr_steal", dpEvX, 0, (t <= 66) ? 0 : dpEvAnim ? 1 : 0); dpSpr(dpThief(0), 0, 0, dpEvAnim ? 1 : 0); }
  } else if (dpEvPhase == 1) {
    dpSpr("spr_steal", dpEvX, 0, dpEvAnim ? 1 : 0);
    dpSpr(dpCharPose(dp.cur, 2), 16, 0, dpEvAnim ? 1 : 0);
  } else if (dpEvPhase == 2) {
    dpSpr("spr_card", dpEvX + 17, 0, 0);
    dpSpr("spr_steal", dpEvX, 0, dpEvAnim ? 1 : 0);
    dpSpr(dpCharPose(dp.cur, 2), 16, 0, dpEvAnim ? 1 : 0);
  } else if (dpEvPhase == 3) {
    dpSpr("spr_card", dpEvX + 17, 0, (t / 30) % 4);
    dpSpr("spr_steal", dpEvX, 0, dpEvAnim ? 1 : 0);
    dpSpr(dpThief(0), 0, 0, dpEvAnim ? 1 : 0);
  } else if (dpEvPhase == 4) {
    dpSpr("spr_card_battle", dpEvX + 17, 0, dpEvCard);
    if (dpEvShow) dpSpr(dpThief(0), 0, 0, 0);
    else dpSpr(dpThief(1), 16, 0, 0);
  } else {
    dpSpr("spr_card_battle", dpEvX + 4, 0, dpEvCard);
    dpNum(dp.cards[dpEvCard] + (dpEvPhase == 5 ? 1 : 0), 22, 8);
  }
}

void dpFinishRender(int f) {
  int t = dpEvT;
  switch (dpEvPhase) {
    case 2:   // finish_2
      if (dpEvMenu == 0) dpSpr(dpKalu(2), dpEvX, 0, dpEvAnim ? 1 : 0);
      else if (dpEvMenu == 1) { if (dpEvShow) dpSpr(dpThief(0), 24, 0, 0, true); }
      else if (dpEvMenu == 2) { dpSpr("spr_steal", dpEvX, 0, 1); dpSpr(dpThief(1), 24, 0, 1, true); }
      else if (dpEvMenu == 3) {
        if (dpEvX != 32) { dpSpr("spr_steal", dpEvX, 0, 1); dpSpr(dpKalu(2), 0, 0, dpEvAnim ? 1 : 0); }
        else if (dpEvShow) dpSpr(dpKalu(0), 0, 0, 0);
        else dpSpr(dpKalu(0), 0, 0, 0);
      } else {
        if (dpEvX > -40 + 8) { dpSpr(dpKalu(3), dpEvX, 0, 0); if (dpEvShow) dpSpr(dpThief(2), 16 + dpEvX, 0, 0); else dpSpr(dpThief(2), 16 + dpEvX, 0, 1); }
        else { dpSpr(dpKalu(3), dpEvX, 0, 0); if (dpEvShow) dpSpr(dpThief(1), 16, 0, 0); }
      }
      break;
    case 3: { // finish_3: Lopmon / Cyberdramon reveal
      int who = dp.unlocked[3] && dp.unlocked[5] ? 5 : 3;
      if (dpEvMenu == 0) { if (dpEvShow) dpSpr(dpCharPose(who, 2), 8, 0, 0); dpSpr(dpCharPose(dp.cur, 1), dpEvX, 0, dpEvAnim ? 1 : 0); }
      else if (dpEvMenu == 1) { dpSpr(dpCharPose(who, 2), 8 + dpEvX, 0, 0); dpSpr(dpCharPose(dp.cur, 0), 24 + dpEvX, 0, dpEvAnim ? 1 : 0); }
      else {  // happy reveal cycle
        static const int cyc[11] = {0, 2, 1, 0, 1, 0, 1, 0, 3, 0, 3};
        int idx = min(10, (t - 540) / 30);
        if (idx >= 0) dpSpr(dpCharPose(who, cyc[idx]), 16, 0, 0, idx >= 3 && idx <= 6);
        dpSpr(dpCharPose(dp.cur, 0), 16, 0, dpEvAnim ? 1 : 0);
      }
      break;
    }
    case 4: { // finish_4: Calumon rescue + evo card
      if (dpEvMenu == 0) { if (dpEvShow) dpSpr(dpKalu(3), 8, 0, 0); dpSpr(dpCharPose(dp.cur, 1), dpEvX, 0, dpEvAnim ? 1 : 0); }
      else if (dpEvMenu == 1) { dpSpr(dpKalu(3), 8 + dpEvX, 0, 0); dpSpr(dpCharPose(dp.cur, 0), 24 + dpEvX, 0, dpEvAnim ? 1 : 0); }
      else {
        int lt = t - 540;
        if (lt < 0) { dpSpr(dpKalu(1), 16, 0, 0); dpSpr(dpCharPose(dp.cur, 0), 16, 0, 0); }
        else if (lt < 300) { if (dpEvShow) { dpSpr("spr_card_evo_back", 8, 0, 0); } }
        else if (lt < 480) { dpSpr(dpKalu(0), 16, 0, 0); dpSpr("spr_evo_card", 16, 0, 3); if (dpEvShow) dpPose(dp.cur, 0, 0, 0, 0); }
        else { dpSpr("spr_menu_stats", 0, 0, 2); dpNum(dp.dpower, 21, 8); }
      }
      break;
    }
    case 5: { // finish_5: parade + Impmon + Mephistomon
      static const int base[8] = {1, 0, 3, 2, 5, 4, 6, -1};   // rena guil lop terrier cyberdra imp vee kalu
      int pairIdx = dp.cur / 2;
      int order[8];
      order[0] = base[pairIdx * 2]; order[1] = base[pairIdx * 2 + 1];
      for (int i = 0, k = 2; i < 8; i++) if (i != pairIdx * 2 && i != pairIdx * 2 + 1) order[k++] = base[i];
      if (dpEvMenu < 4) {
        int p = dpEvMenu;
        int a = order[p * 2], b = order[p * 2 + 1];
        // Impmon joins during pair 1's finale
        if (p == 1 && !dp.unlocked[4] && (t % 380) > 300) {
          if (dpEvShow) dpSpr("spr_imp_defeat", 8, 0, 0);
          dpSpr(dpKalu(2), dpEvX, 0, dpEvAnim ? 1 : 0);
        } else {
          if (a >= 0) dpSpr(dpCharPose(a, 1), dpEvX + 16, 0, dpEvAnim ? 1 : 0);
          if (b >= 0) dpSpr(dpCharPose(b, 1), dpEvX, 0, dpEvAnim ? 1 : 0, true);
          if (b == -1) dpSpr(dpKalu(2), dpEvX, 0, dpEvAnim ? 1 : 0, true);
        }
      } else {
        int lt = t - 4 * 380;
        if (lt <= 180) { if (dpEvShow) dpSpr("spr_thanks", 0, 0, 0); }
        else if (lt <= 240) { if (dpEvShow) canvas.fillRect(16, 64, 224, 112, 0x0000); }
        else if (lt <= 480) { dpSpr("spr_mephistomon", 4, dpEvX2, 0); if (lt > 312 && dpEvShow) dpSpr("spr_alert", 0, dpEvX2, 0); }
        else dpSpr("spr_mephistomon", 4, dpEvX2, (f / 10) % 2);
      }
      break;
    }
  }
}

// ---- render ----
void dpFrameBG(const char* hint) {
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
void dpRenderLCD() {
  int f = dpStFrame;
  switch (dpSt) {
    case DP_BOOT: {
      if (dpBootPhase == 0) dpSpr("spr_start", 0, 0, dpBootAnim % 9);
      else if (dpBootPhase == 1) dpSpr("spr_start_pop", 0, 0, dpBootAnim);
      else if (dpBootPhase == 2 && dpBootShow) dpSpr("spr_start_pop", 0, 0, 1);
      else if (dpBootPhase == 3) dpPose(dpBootSel, 0, 8, 0, dpAnim2());
      else if (dpBootPhase == 4 && dpBootShow) dpPose(dpBootSel, 4, 8, 0, 0);
      else if (dpBootPhase == 5) dpPose(dpBootSel, 1, dpBootPosX, 0, dpAnim2());
      else if (dpBootPhase == 6) { dpPose(dpBootSel, 3, 8, 0, 0); if (dpBootShow) dpSpr("spr_happy", 24, 0, 0); }
      else if (dpBootPhase == 7 || dpBootPhase == 8) {
        dpSpr("spr_maps", 0, 0, dp.map);
        for (int a = 0; a < 4; a++) dpSpr("spr_map_cover", dpMapPos[dp.map][a][0], dpMapPos[dp.map][a][1], 0);
        if (dpBootPhase == 8) dpPose(dp.cur, 0, 8, 0, dpIdle());
      } else dpSpr("spr_maps", 0, 0, dp.map);
      break;
    }
    case DP_WALK: {
      if (dp.defeat) { dpPose(dp.cur, 2, 8, 0, 0); dpSpr("spr_defeat", 24, 0, 0); }
      else if (dpWalkHappy) { dpPose(dp.cur, 3, 8, 0, 0); dpSpr("spr_happy", 24, 0, 0); }
      else if (dpWalkSad) dpPose(dp.cur, 2, 8, 0, 0);
      else if (dpStepAnim) dpPose(dp.cur, 1, 8, 0, dpAnim2());
      else dpPose(dp.cur, 0, 8, 0, dpIdle());
      break;
    }
    case DP_MENU: dpSpr("spr_main_menu", 0, 0, dpMenuIdx); break;
    case DP_STATS: {  // obj_menu_stats/Draw_0: sprite frame + number slots, all black digits
      dpSpr("spr_menu_stats", 0, 0, dpStatsPage);
      if (dpStatsPage == 0) dpNum(dp.distance, 25, 8);
      else if (dpStatsPage == 1) dpNum(dp.steps, 25, 8);
      else if (dpStatsPage == 2) dpNum(dp.dpower, 21, 8);
      else {
        dpNum(dp.wins, 5, 0);
        dpNum(dp.battles, 26, 0);
        int pct = dp.battles ? (dp.wins * 100 + dp.battles / 2) / dp.battles : 0;  // round(wins/battles*100)
        dpNum(pct, 18, 8);
      }
      break;
    }
    case DP_GALLERY:
      dpSpr("spr_menu_sel", 0, 0, 0);
      dpPose(dpGalIdx, 0, 8, 0, dpIdle());
      break;
    case DP_EVOSEL: {  // obj_show_sel_char: spr_sel border, base at (8,0), forms at (4,0)
      dpSpr("spr_sel", 0, 0, 0);
      const DpEvo& e = dpPartners[dpGalIdx].evo[dpEvoSel];
      if (dpEvoSel == 0) dpPose(dpGalIdx, 0, 8, 0, 0);
      else dpSpr(e.spr, 4, 0, 0);
      break;
    }
    case DP_CHARSTATS: {  // obj_show_stats: LIFE/ATTACK page then DEFENSE/SPEED, values right edge
      dpSpr("spr_show_stats", 0, 0, dpCharPage);
      const DpEvo& e = dpPartners[dpGalIdx].evo[dpEvoSel];
      if (dpCharPage == 0) { dpNum(e.hp, 28, 0); dpNum(e.atk, 28, 8); }
      else { dpNum(e.def, 28, 0); dpNum(e.spd, 28, 8); }
      break;
    }
    case DP_CARDS: dpSpr("spr_card_menu", 0, 0, dpCardMenu); break;
    case DP_CARDGAL: {  // obj_show_card: one card at a time, stock as a digit frame at (22,8)
      dpSpr("spr_menu_sel", 0, 0, 0);
      if (dp.cards[dpCardIdx] != 0) dpSpr("spr_card_battle", 4, 0, dpCardIdx);
      else dpSpr("spr_card", 4, 0, 0);
      dpBit(dpFind("spr_numbers"), 22, 8, dp.cards[dpCardIdx] > 9 ? 9 : (int)dp.cards[dpCardIdx]);
      break;
    }
    case DP_CARDDEL: dpSpr("spr_delete_card", 0, 0, dpCardDelSel); break;
    case DP_EVOCARD: {  // obj_show_evo_card: menu_sel border + the card at (8,0)
      bool showScan = dpScanStage >= 0 && dpFrames < dpScanAt;
      dpSpr("spr_menu_sel", 0, 0, 0);
      dpSpr("spr_evo_card", 8, 0, dpEvoSel);
      if (showScan) dpSpr(dpPartners[dp.cur].evo[dpScanStage].spr, 16, 0, 0);
      break;
    }
    case DP_MAP: {  // obj_menu_map/Draw_0: cover f0 = clear, f1 = solid
      dpSpr("spr_maps", 0, 0, dp.map);
      if (!dpMapUnlock) {
        for (int a = 0; a < 4; a++) {
          int fr = 0;                                        // uncleared / normal-map locked: nothing
          if (dp.areaStatus[a] == 0) fr = (dp.map == 5) ? 1 : 0;   // final map hides locked zones
          else if (dp.areaStatus[a] == 2) fr = (dp.map == 5) ? 0 : 1;  // cleared = solid footprint
          if (a == dpMapCur && !dpMapBlink) fr = 0;           // selected zone blinks its cover off
          dpSpr("spr_map_cover", dpMapPos[dp.map][a][0], dpMapPos[dp.map][a][1], fr);
        }
        // GML Draw_0 has no spr_map_change here; the sweep line only exists in unlock_final_area
      } else {                                               // unlock_final_area: reveal blinks zone 3
        for (int a = 0; a < 4; a++) {
          if (a != 3 || !dpMapBlink) dpSpr("spr_map_cover", dpMapPos[dp.map][a][0], dpMapPos[dp.map][a][1], 0);
        }
        if (dpMapBlink) dpSpr("spr_map_cover", dpMapPos[dp.map][3][0], dpMapPos[dp.map][3][1], 1);
      }
      break;
    }
    case DP_MAPDIST: {  // obj_menu_change_dis/Draw_0: draw_self (menu_stats f0) + number at x=25
      dpSpr("spr_menu_stats", 0, 0, 0);
      dpNum(dpTravelDist, 25, 8);
      break;
    }
    case DP_BATTLE: {  // obj_battle: alert icon + the partner psyching up
      if ((f / 15) % 2 == 0) dpSpr("spr_alert", 0, 0, 0);
      dpSpr(dpPartners[dp.cur].pose[4], 8, 0, (f / 15) % 2);
      break;
    }
    case DP_BSTART: {  // enemy walks in, then blinks
      const char* es = dpEnemySpr();
      int w = dpEnemySpriteWidth();
      int x = (w == 24) ? dpEnemyEntryX : (32 - w) / 2;
      int y = (w == 24) ? dpEnemyEntryY : 0;
      if ((f / 15) % 2 == 0 || f < 96) dpSpr(es, x, y, (f / 15) % 2);
      break;
    }
    case DP_PREBM:  // cards slide in from the right
      for (int i = 0; i < dpPreCards; i++) dpSpr("spr_card", dpPreX + i * 16, 0, 0);
      break;
    case DP_BMENU: dpSpr("spr_battle_menu", 0, 0, dpBMenuSel); break;
    case DP_SELCARD: {
      int8_t c = dpCardHand[dpSelIdx];
      if (!dpSelSwipe) {
        dpSpr("spr_menu_sel", 0, 0, 0);
        if (c >= 0) dpSpr("spr_card_battle", 8, 0, c);
        else dpSpr("spr_card_noone", 8, 0, 0);
      } else {
        if (c >= 0) dpSpr("spr_card_battle", 0, 0, c);
        dpSpr("spr_card_sel", 16, 0, 0);
      }
      break;
    }
    case DP_SELEVO: {
      if (!dpSelSwipe) { dpSpr("spr_menu_sel", 0, 0, 0); dpSpr("spr_evo_card", 8, 0, dpSelIdx - 1); }
      else { dpSpr("spr_evo_card", 0, 0, dpSelIdx - 1); dpSpr("spr_card_sel", 16, 0, 0); }
      break;
    }
    case DP_BSWAP: {  // partner picker
      int ch = dpSwapSel;
      dpSpr("spr_menu_sel", 0, 0, 0);
      if (ch >= 0 && ch < 7) dpSpr(dpPartners[ch].pose[(f / 10) % 2 ? 1 : 0], 8, 0, 0);
      break;
    }
    case DP_USECARD: {
      if (f < 90) dpSpr(dpSelTimer_Frame(f) ? "spr_card_battle" : "spr_card_noone", 0, 0, dpSelCard < 0 ? 0 : dpSelCard);
      else {
        int frame = (dpSelCard == 0) ? 0 : (dpSelCard == 1) ? 3 : (dpSelCard == 2 && !dpSelCounter) ? 1 : (dpSelCard == 2) ? 2 : 4;
        dpSpr("spr_card_boost", 0, 0, frame);
        int val = (dpSelCard == 0) ? dpMineSpd : (dpSelCard == 1) ? dpMineAtk : (dpSelCard == 2) ? (dpSelCounter ? dpMineHp : dpMineDef) : dpMineSpd;
        dpNum(val, 28, 0);
      }
      break;
    }
    case DP_EVOANIM: {  // evolution: flicker, clip, then the new form drops in
      int px = (dpEvoPre > 0) ? 4 : 8;
      if (f < 120) {
        dpSpr(dpPartners[dp.cur].evo[dpEvoPre].spr, px, 0, 0);
        if ((f / 5) % 2 == 0) canvas.fillRect(16, 64, 224, 112, 0xFFFF);  // spr_background flash
      } else if (f < 180) {
        dpSpr(dpPartners[dp.cur].evo[dpEvoPre].spr, px, 0, 1);
      } else if (f < 216) {
        dpSpr("spr_evo_animation", 0, 0, min(35, f - 180));
      } else {
        int ny = (f < 246) ? -8 : (f < 306) ? -4 : 0;
        dpSpr(dpPartners[dp.cur].evo[dpCurEvo].spr, (dpCurEvo > 0) ? 4 : 8, ny, (f / 10) % 2);
      }
      break;
    }
    case DP_COMBAT: dpSpr(dpMineSpr(), 8, 0, 0); break;
    case DP_TATK: {  // obj_turn_attack: shooter stance + projectile leaving
      int idx = (f >= 30) ? 1 : 0;
      if (dpTurn == 0) {
        dpSpr(dpMineSpr(), 8, 0, idx);
        if (f >= 30) dpSpr(dpAttackTier(dpMineAtk), dpProjX - (f - 30) / 4 * 4, 0, 0);
      } else {
        int w = dpEnemySpriteWidth();
        dpSpr(dpEnemySpr(), w == 24 ? 0 : 8, 0, idx);
        if (f >= 30) dpSpr(dpAttackTier(dpEnemyAtk), 24 - (f - 30) / 4 * 4, 0);
      }
      break;
    }
    case DP_TCOL: {  // both waves meet in the middle
      int t = min(f, dpTcolTime);
      int mineX = 32 - (t * 32) / max(1, dpTcolTime);
      int enemyX = (t * 32) / max(1, dpTcolTime);
      if (dpUseMineAtk) dpSpr(dpAttackTier(dpMineAtk), mineX, 0, 0);
      if (dpUseEnemyAtk) dpSpr(dpAttackTier(dpEnemyAtk), enemyX, 0, 0);
      if (!dpUseMineAtk && !dpUseEnemyAtk) dpSpr(dpAttackTier(dpMineAtk), 16, 0, 0);
      break;
    }
    case DP_TPREP: {  // incoming wave, then the defense-card window
      if (!dpSelReady && f < 60) dpSpr(dpAttackTier(dpEnemyAtk), 0, 0, 0);
      else if (dpSelIdx == 0) dpSpr("spr_battle_card", 0, 0, (f / 10) % 2);
      else {
        int8_t c = dpCardHand[dpSelIdx - 1];
        dpSpr("spr_menu_sel", 0, 0, 0);
        if (c >= 0) dpSpr("spr_card_battle", 8, 0, c); else dpSpr("spr_card_noone", 8, 0, 0);
      }
      break;
    }
    case DP_TDEF: {  // defender / dodge / hit + LIFE meter
      bool mineDefending = (dpTurn != 0);
      if (dpTdDodge > 0) {
        if (mineDefending) { dpSpr(dpMineSpr(), 8 + 16, 0, 0); dpSpr("spr_happy", 0, 5, 0); }
        else { dpSpr(dpEnemySpr(), 24, 0, (f / 10) % 2); dpSpr("spr_happy", 25, 5, 0); }
      } else if (dpTdImpact) {
        if (mineDefending) dpSpr("spr_hit", 0, 0, dpTdAnim);
        else dpSpr("spr_hit", 0, 0, dpTdAnim);
      } else {
        if (mineDefending) dpSpr(dpMineSpr(), 8, 0, 0);
        else dpSpr(dpEnemySpr(), dpEnemySpriteWidth() == 24 ? 0 : 8, 0, 0);
      }
      if (dpTdLives > 1) dpBit(dpFind("spr_battle_msg"), 0, 0, 0, false, true);   // LIFE strip: dark strokes punch through
      if (dpTdLives > 2) dpNum(mineDefending ? dpMineHp : dpEnemyHp, 27, 9, "spr_numbers_white");
      if (dpTdShowBoost && dpTdBoost > 0 && dpTdBoost != 4 && dpTdBoost != 5)
        dpBit(dpFind("spr_battle_msg"), 0, 0, min(3, dpTdBoost), false, true);   // boost messages share the inverse style
      break;
    }
    case DP_ENEMYEVO: {  // boss shape-shift, sprite-for-sprite with obj_enemy_evolve/Draw_0
      DpBossEvo b = dpBossEvoAt(f);
      const char* evoSpr = nullptr;
      for (int i = 0; i < 5; i++) if (dpEnemyId == dpBossEvolve[i][0]) evoSpr = dpBossEvolveSpr[i];
      const char* oldSpr = dpEnemySpr();
      const char* newSpr = (dpNewEnemyId >= 0 && dpNewEnemyId < 46) ? dpEnemies[dpNewEnemyId] : oldSpr;
      int incOld = (dpEnemySpriteWidth() == 24) ? 4 : 8;
      const DPSprite* ns = dpFind(newSpr);
      int incNew = (ns && ns->w == 24) ? 4 : 8;
      if (b.menu == 0) {
        dpSpr(oldSpr, incOld, b.py, 0);
        if (evoSpr) { dpSpr(evoSpr, incOld + b.px, b.py, 0); dpSpr(evoSpr, incOld - b.px, b.py, 0); }
      } else if (b.menu == 1) {
        if (b.disp) dpSpr(oldSpr, incOld, b.py, 0);
      } else if (b.menu == 2) {
        if (b.disp) canvas.fillRect(16, 64, 224, 112, 0x0000);   // spr_blackscreen
        dpSpr(newSpr, incNew + b.px, b.py, 0);
      } else if (b.menu == 3) {
        if (b.disp) dpSpr(newSpr, incNew + b.px, b.py, 0);
      } else {
        int inc = (dpEnemySpriteWidth() == 24) ? 8 : 16;
        if (b.disp) dpSpr(dpMineSpr(), inc, 0, b.spr);
      }
      break;
    }
    case DP_FINDEV: {  // dissolve back down the evolution chain
      int seg = dpDevSegForFrame(f);
      bool showEvo = dpDevSegIsEvo(seg);
      if (showEvo) dpSpr(dpPartners[dp.cur].evo[dpCurEvo].spr, 4, 0, 0);
      else dpSpr(dpPartners[dp.cur].pose[0], 8, 0, 0);
      if (dpDevSegFilter(seg)) dpSpr("spr_evo_filter", 0, 0, 0);
      break;
    }
    case DP_FINB: dpSpr(dpPartners[dp.cur].pose[0], dpFinPosX, 0, 0); break;
    // event states (DP_GAME etc.) are drawn entirely by dpEventRender below;
    // the default question mark must not leak underneath their sparse frames
    case DP_SOON: default: if (!dpEventState()) dpSpr("spr_question", 0, 0, 0); break;
  }
  if (dpEventState()) dpEventRender(f);
}
void dpRender() {
  const char* hint = "A:OK B:NEXT(hold:-) C:BACK";
  if (dpSt == DP_BOOT && dpBootPhase < 3) hint = "A: START";
  else if (dpSt == DP_BOOT && dpBootPhase == 3) hint = "B: NEXT  A: CONFIRM  C: REDO";
  else if (dpSt == DP_STATS) hint = "A/B: PAGE  C: BACK";
  else if (dpSt == DP_GALLERY) hint = "B: PARTNER  A: EVOS  C: BACK";
  else if (dpSt == DP_EVOSEL) hint = "B: STAGE  A: STATS  C: BACK";
  else if (dpSt == DP_CHARSTATS) hint = "A/B: FLIP  C: BACK";
  else if (dpSt == DP_CARDGAL) hint = "B: CARD  A: DELETE?  C: BACK";
  else if (dpSt == DP_CARDDEL) hint = "B: CHOICE  A: OK";
  else if (dpSt == DP_MAP) hint = dpMapUnlock ? "FINAL ZONE UNLOCKED!" : "B: ZONE  A: TRAVEL  C: BACK";
  else if (dpSt == DP_MAPDIST) hint = "A: GO  C: BACK";
  else if (dpSt == DP_EVOCARD) hint = "SWIPE: SCAN  B: CARD  C: BACK";
  else if (dpSt == DP_WALK) hint = "TAP: STEP   A: STATS  B: MENU";
  else if (dpSt == DP_BMENU) hint = "B: NEXT   A: PICK   C: CANCEL";
  else if (dpSt == DP_SELCARD) hint = "SWIPE LCD: SCAN CARD   C: BACK";
  else if (dpSt == DP_SELEVO) hint = "SWIPE LCD: EVOLVE   C: BACK";
  else if (dpSt == DP_TPREP) hint = "SWIPE LCD: COUNTER   C: NO CARD";
  else if (dpSt == DP_BSWAP) hint = "B: PARTNER   A: GO   C: BACK";
  dpFrameBG(hint);   // theme colours + shell; sets the ink used by the sprites
  dpRenderLCD();
  canvas.setTextDatum(top_left);
  canvas.setFont(&fonts::Font0);
  if (dpSt == DP_EVOCARD) {  // scan feedback line above the hint
    canvas.setTextSize(1);
    if (dpScanStage >= 0 && dpFrames < dpScanAt) {
      canvas.setTextColor(0x05E0, bg);
      canvas.drawString(String(dpGradeName[dpScanGrade]) + "  SCAN OK  ->  " + dpStageName[dpScanStage], 16, 206);
    } else {
      canvas.setTextColor(ink, bg);
      canvas.drawString("SWIPE THE CARD ACROSS THE LCD", 16, 206);
    }
  }
  canvas.pushSprite(0, 0);
}

// ---- serial QA ----
void dpReportState() {
  Serial.printf("{\"st\":\"%s\",\"char\":%d,\"steps\":%ld,\"dist\":%ld,\"dpower\":%ld,\"cards\":[%d,%d,%d,%d],"
                "\"evoCards\":%d,\"map\":%d,\"area\":%d,\"areas\":[%d,%d,%d,%d],\"enc\":[%d,%d,%d,%d],"
                "\"party\":[%d,%d,%d,%d,%d,%d,%d],\"wins\":%ld,\"battles\":%ld,\"bootP\":%d,\"screenOff\":%d,\"defeat\":%d}\n",
                dpStateNames[dpSt], dp.cur, (long)dp.steps, (long)dp.distance, (long)dp.dpower,
                dp.cards[0], dp.cards[1], dp.cards[2], dp.cards[3], dp.evoCards,
                dp.map, dp.area, dp.areaStatus[0], dp.areaStatus[1], dp.areaStatus[2], dp.areaStatus[3],
                dp.areaEnc[0], dp.areaEnc[1], dp.areaEnc[2], dp.areaEnc[3],
                dp.party[0], dp.party[1], dp.party[2], dp.party[3], dp.party[4], dp.party[5], dp.party[6],
                (long)dp.wins, (long)dp.battles, dpBootPhase, screenOff ? 1 : 0, dp.defeat ? 1 : 0);
  Serial.printf("DP battle st=%s enemy=%d mHp=%ld eHp=%ld eAtk=%d mAtk=%d turn=%d evo=%d cards=[%d,%d,%d,%d] presses=%d menu=%d sel=%d swipe=%d boost=%d tdLives=%d swap=%d\n",
                dpStateNames[dpSt], dpEnemyId, (long)dpMineHp, (long)dpEnemyHp, dpEnemyAtk,
                dpMineAtk, dpTurn, dpCurEvo, dpCardHand[0], dpCardHand[1], dpCardHand[2], dpCardHand[3],
                dpPresses, dpBMenuSel, dpSelIdx, dpSelSwipe, dpTdBoost, dpTdLives, dpSwapSel);
  if (dpEventState())
    Serial.printf("DP ev st=%s menu=%d buy=%d phase=%d x=%d y=%d t=%d push=%d energy=%d pt=%d bp=%d time=%d\n",
                  dpStateNames[dpSt], dpEvMenu, dpEvBuy, dpEvPhase, dpEvX, dpEvX2, dpEvT,
                  dpEvPush, dpEvEnergy, dpGaPoints, dpGaBonusPts, dpGaTime);
}
void dpCommand(String s) {
  if (s == "state") dpReportState();
  else if (s == "reset") { dpDefaults(); dpSt = DP_BOOT; dpBootPhase = 0; dpBootTimer = 30; dpBootAnim = 0; dpBootPosX = 32; Serial.println("DP reset"); }
  else if (s.startsWith("step ")) { long n = s.substring(5).toInt(); for (long i = 0; i < n; i++) dpStepAdd(); Serial.printf("DP steps %ld dist %ld\n", (long)dp.steps, (long)dp.distance); }
  else if (s.startsWith("dist ")) { dp.distance = s.substring(5).toInt(); dpSaveNow(); Serial.printf("DP dist %ld\n", (long)dp.distance); }
  else if (s.startsWith("map ")) { dp.map = s.substring(4).toInt() % 6; dp.area = 0; dpSaveNow(); Serial.printf("DP map %d\n", dp.map); }
  else if (s.startsWith("card ")) { int i = s.substring(5).toInt(); if (i >= 0 && i < 4) dp.cards[i] = (dp.cards[i] + 1) % 5; dpSaveNow(); Serial.printf("DP cards %d %d\n", i, dp.cards[i]); }
  else if (s.startsWith("evo ")) { dp.evoCards = s.substring(4).toInt() % 6; dpSaveNow(); Serial.printf("DP evoCards %d\n", dp.evoCards); }
  else if (s.startsWith("dpower ")) { dp.dpower = s.substring(7).toInt(); if (dp.dpower > 99) dp.dpower = 99; dpSaveNow(); Serial.printf("DP dpower %ld\n", (long)dp.dpower); }
  else if (s == "cheat") {  // dpower debug keys (obj_dpower F1-F4 parity)
    dp.dpower = 99; for (int i = 0; i < 4; i++) dp.cards[i] = 4; dp.evoCards = 5;
    for (int i = 0; i < 7; i++) { dp.unlocked[i] = true; dp.party[i] = true; }
    dpSaveNow(); Serial.println("DP cheat: dpower99 cards4444 evo5 all party");
  } else if (s == "unlock") { for (int i = 0; i < 7; i++) { dp.unlocked[i] = true; } dpSaveNow(); Serial.println("DP all unlocked"); }
  else if (s == "party") { for (int i = 0; i < 7; i++) dp.party[i] = true; dpSaveNow(); Serial.println("DP full party"); }
  else if (s == "autorun") { dpAutorun = !dpAutorun; Serial.printf("DP autorun %s\n", dpAutorun ? "on" : "off"); }
  else if (s == "pause") { dpPaused = true; Serial.println("DP paused"); }
  else if (s == "run") { dpPaused = false; Serial.println("DP running"); }
  else if (s.startsWith("adv ")) { long n = s.substring(4).toInt(); for (long i = 0; i < n; i++) dpFrame(); Serial.println("DP adv ok"); }
  else if (s.startsWith("anim")) {
    int a = 0, b = 0; sscanf(s.c_str(), "anim %d %d", &a, &b);
    if (a > 0) { dpIdleDiv = a; if (b > 0) dpStepDiv = b;
      Preferences p; p.begin("digipocket", false); p.putInt("dpidle", dpIdleDiv); p.putInt("dpstep", dpStepDiv); p.end(); }
    Serial.printf("DP anim idle=%df (%.1fHz) step=%df (%.1fHz)\n", dpIdleDiv, 60.0 / dpIdleDiv, dpStepDiv, 60.0 / dpStepDiv);
  } else if (s == "sleep") { screenOff = true; M5.Display.setBrightness(0); Serial.println("DP screen off"); }
  else if (s == "wake") { screenOff = false; M5.Display.setBrightness((brightness + 1) * 63); Serial.println("DP screen on"); }
  else if (s.startsWith("swipe")) {  // QA: swipe LEN MS
    int len = 0, ms = 0; sscanf(s.c_str(), "swipe %d %d", &len, &ms);
    if (len <= 0) len = 160;
    if (ms <= 0) ms = 200;
    dpTouchEnd(60, 110, 60 - len, 110, ms);
  } else if (s.startsWith("scan ")) {  // QA: scan GRADE 1..3
    int g = s.substring(5).toInt(); if (g < 1) g = 1; if (g > 3) g = 3;
    dpSwipeLen = 150; dpSwipeMs = 200; dpScanEvoCard(g, dpSt == DP_SELEVO ? dpSelIdx - 1 : dpEvoSel);
  } else if (s.startsWith("battle")) {   // QA: jump straight into a fight
    int id = -1; sscanf(s.c_str(), "battle %d", &id);
    if (id >= 0 && id < 46) { dpForceEnemy = id; dpLastWasBattle = true; dpGo(DP_BSTART); }
    else dpGo(DP_BATTLE);
    Serial.printf("DP battle %s enemy=%d\n", dpStateNames[dpSt], dpEnemyId);
  } else if (s == "party 0") {  // QA: empty the party except the active partner
    for (int i = 0; i < 7; i++) dp.party[i] = (i == dp.cur);
    dpForceEvent = -1; dpSaveNow(); Serial.println("DP solo party");
  } else if (s == "lose") {      // QA: play the card-theft cutscene
    int pick = -1; for (int i = 0; i < 4; i++) if (dp.cards[i] > 0) { pick = i; break; }
    if (pick < 0) pick = 0;
    dpEvCard = pick; dpGo(DP_LOSECARD);
    Serial.printf("DP lose card %d\n", pick);
  } else if (s == "finish") {    // QA: play the current map's finale cutscene
    dpGo(DP_FINISH);
    Serial.printf("DP finish map %d\n", dp.map);
  } else if (s == "swapmap") {   // QA: play the party walk-in + map swap
    dpGo(DP_SWAPMAP);
    Serial.println("DP swapmap");
  } else if (s == "game") {      // QA: jump into the minigame
    dpGo(DP_GAME);
    Serial.println("DP game");
  } else if (s.startsWith("event")) {   // QA: jump into the event chain (0 rec 1 run 2 shop 3 save)
    int e = -1; sscanf(s.c_str(), "event %d", &e);
    if (e >= 0 && e <= 3) dpForceEvent = e; else dpForceEvent = -1;
    if (dp.distance == 0 && (e == 0 || e == 1)) dp.distance = 500;   // rec/run only roll on the road
    dpGo(DP_EVENT);
    Serial.printf("DP event %d st=%s\n", dpForceEvent, dpStateNames[dpSt]);
  } else if (s.startsWith("dpush ")) {  // QA: pre-load the chase mash counter
    dpEvPush = s.substring(6).toInt();
    Serial.printf("DP push %d\n", dpEvPush);
  } else if (s.startsWith("evoboss")) {  // QA: jump straight into the boss shape-shift
    int a = 32, b = 33; sscanf(s.c_str(), "evoboss %d %d", &a, &b);
    dpEnemyId = a; dpNewEnemyId = b; dpEnemyHp = 1;
    dpGo(DP_ENEMYEVO);
    Serial.printf("DP evoboss %d -> %d\n", a, b);
  } else if (s.startsWith("hp ")) {      // QA: set the enemy HP down for quick finishes
    int v = s.substring(3).toInt(); dpEnemyHp = v;
    Serial.printf("DP enemy hp %ld\n", (long)dpEnemyHp);
  } else if (s.startsWith("mehp ")) {
    int v = s.substring(5).toInt(); dpMineHp = v;
    Serial.printf("DP mine hp %ld\n", (long)dpMineHp);
  } else if (s.startsWith("evoform ")) { // QA: jump to an evolution stage
    int v = s.substring(8).toInt(); if (v < 0) v = 0; if (v > 4) v = 4;
    if (dpPartners[dp.cur].evo[v].hp != 0) { dpCurEvo = v; dpMineHp = dpPartners[dp.cur].evo[v].hp; }
    Serial.printf("DP form %d hp %ld\n", dpCurEvo, (long)dpMineHp);
  } else if (s == "dbg") {
    Serial.printf("DP dbg st=%s scanStage=%d grade=%d frames=%lu scanAt=%lu ink=%04X bg=%04X evoSel=%d cur=%d\n",
                  dpStateNames[dpSt], dpScanStage, dpScanGrade, (unsigned long)dpFrames,
                  (unsigned long)dpScanAt, ink, bg, dpEvoSel, dp.cur);
  } else if (s == "save") { dpSaveNow(); Serial.println("DP saved"); }
  else Serial.println("DP usage: step|state|reset|cheat|unlock|party [0]|lose|finish|swapmap|game|autorun|anim I S|pause|run|adv N|dist N|map N|card N|evo N|dpower N|swipe L M|scan G|battle N|event N|dpush N|hp N|mehp N|evoform N|evoboss|dbg|sleep|wake|save");
}

void dpInit() {
  dpLoad();
  Preferences p;
  if (p.begin("digipocket", true)) {
    dpSens = p.getFloat("dpsens", 0.5f);
    dpIdleDiv = p.getInt("dpidle", dpIdleDiv);
    dpStepDiv = p.getInt("dpstep", dpStepDiv);
    p.end();
  }
  dpImuOk = M5.Imu.begin();
  dp.defeat = false;   // obj_main/Create: global.defeat = false at boot
  dpSt = dp.start ? DP_BOOT : DP_WALK;
  if (dpSt == DP_BOOT) { dpBootPhase = 0; dpBootTimer = 30; dpBootAnim = 0; dpBootPosX = 32; }
  else dpGo(DP_WALK);
  Serial.printf("DP init imu=%s sens=%.2f anim=%d/%d\n", dpImuOk ? "ok" : "missing", dpSens, dpIdleDiv, dpStepDiv);
}

// ---- IMU shake-to-step (same sampling as dv1/d3, own threshold) ----
float dpPrevAcc[3] = {0}; uint8_t dpShakeCd = 0;
void dpSampleImu() {
  if (!dpImuOk) return;
  M5.Imu.update();
  float ax, ay, az;
  M5.Imu.getAccelData(&ax, &ay, &az);
  float d = fabsf(ax - dpPrevAcc[0]);
  if (fabsf(ay - dpPrevAcc[1]) > d) d = fabsf(ay - dpPrevAcc[1]);
  if (fabsf(az - dpPrevAcc[2]) > d) d = fabsf(az - dpPrevAcc[2]);
  dpPrevAcc[0] = ax; dpPrevAcc[1] = ay; dpPrevAcc[2] = az;
  if (dpShakeCd > 0) dpShakeCd--;
  if (d > dpSens && dpShakeCd == 0) {
    dpShakeCd = 5;
    if (dpSt == DP_EVSAVE && dpEvInteractive) { if (dpEvEnergy > 0) dpEvEnergy--; }
    else if (dpSt == DP_WALK) {
      dpSound("dv1step");
      dpStepAnim = true; dpStepHold = 180;
      dpStepAdd();
    }
  }
}

// ---- hook chaining: slot 3 uses dpInit/dpSaveNow, others fall through ----
void (*dpPrevInit)() = nullptr;
void (*dpPrevSave)() = nullptr;
void dpChainedInit() { if (deviceApp == 3) dpInit(); else if (dpPrevInit) dpPrevInit(); }
void dpChainedSave() { if (deviceApp == 3) dpSaveNow(); else if (dpPrevSave) dpPrevSave(); }
bool (*dpPrevIdle)() = nullptr;
bool dpIdleOk() {   // walk/menus only; the BATTLE alert (3xC escape mash) and
                    // every battle/event/minigame chain veto the blank
  switch (dpSt) {
    case DP_WALK: case DP_MENU: case DP_STATS: case DP_GALLERY:
    case DP_CHARSTATS: case DP_CARDS: case DP_CARDGAL: case DP_CARDDEL:
    case DP_EVOSEL: case DP_MAP: case DP_MAPDIST:
      return true;
    default:
      return false;
  }
}
bool dpChainedIdle() { if (deviceApp == 3) return dpIdleOk(); return dpPrevIdle ? dpPrevIdle() : true; }
const bool dpRegistered = (dpPrevInit = appInitHook, dpPrevSave = appSaveHook, dpPrevIdle = appIdleOk,
                           appInitHook = dpChainedInit, appSaveHook = dpChainedSave,
                           appIdleOk = dpChainedIdle, true);
