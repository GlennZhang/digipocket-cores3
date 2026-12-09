// Digivice V1 (EU) for CoreS3.
// Core loop + battle chain. Stage 4 chunk 1 (4a): encounter alert, battle intro
// (enemy blink / boss slide-in), battle menu, push mash window, attack turns on
// the GML `turno` timeline, escape, finish walk-off, walk aftermath.
// Still pending: evolution cutscene (READY_GO + EVO), partner swap, rescue event,
// minigames, ending.
// Logic runs at 60 Hz like the GML original (1 frame = 16.667 ms).
#pragma once
#include "dv1_sprites.h"

// ---- static data (spec section 3) ----
// pose order: normal, sleep, step, defeat, happy, attack
struct Dv1Partner { const char* name; const char* pose[6]; const char* evo[3]; uint8_t hp[3], atk[3]; };
const Dv1Partner dv1Partners[8] = {
  {"Agumon",   {"spr_agu","spr_agu_sleep","spr_agu_step","spr_agu_defeat","spr_agu_happy","spr_agu_attack"},   {"spr_agu","spr_grey","spr_metalgrey"},{3,5,7},{1,2,4}},
  {"Gabumon",  {"spr_gabu","spr_gabu_sleep","spr_gabu_step","spr_gabu_defeat","spr_gabu_happy","spr_gabu_attack"},{"spr_gabu","spr_garuru","spr_weregaruru"},{3,5,7},{1,2,4}},
  {"Biyomon",  {"spr_biyo","spr_biyo_sleep","spr_biyo_step","spr_biyo_defeat","spr_biyo_happy","spr_biyo_attack"},{"spr_biyo","spr_birdra","spr_garuda"},{3,5,7},{1,2,4}},
  {"Palmon",   {"spr_pal","spr_pal_sleep","spr_pal_step","spr_pal_defeat","spr_pal_happy","spr_pal_attack"},    {"spr_pal","spr_toge","spr_lily"},{3,5,7},{1,2,4}},
  {"Tentomon", {"spr_tento","spr_tento_sleep","spr_tento_step","spr_tento_defeat","spr_tento_happy","spr_tento_attack"},{"spr_tento","spr_kabuteri","spr_megakabuteri"},{3,5,7},{1,2,4}},
  {"Gomamon",  {"spr_goma","spr_goma_sleep","spr_goma_step","spr_goma_defeat","spr_goma_happy","spr_goma_attack"},{"spr_goma","spr_ikaku","spr_zudo"},{3,5,7},{1,2,4}},
  {"Patamon",  {"spr_pata","spr_pata_sleep","spr_pata_step","spr_pata_defeat","spr_pata_happy","spr_pata_attack"},{"spr_pata","spr_ange","spr_magnaange"},{3,5,7},{1,2,4}},
  {"Gatomon",  {"spr_gato","spr_gato_sleep","spr_gato_step","spr_gato_defeat","spr_gato_happy","spr_gato_attack"},{"spr_gato","spr_angewo_d","spr_magnadra"},{3,5,7},{1,2,4}},
};
const char* const dv1Enemies[19] = {"spr_scumon","spr_numemon","spr_shellmon","spr_bakemon","spr_picodevimon","spr_gazimon","spr_hangyomon","spr_anomalocarimon","spr_tyranomon","spr_phantomon","spr_megadramon_s","spr_warumonzaemon","spr_devimon_digivice","spr_etemon","spr_myotismon","spr_metalseadramon","spr_puppetmon","spr_mugendramon","spr_piedmon"};
const uint8_t dv1EnemyHpTable[19]  = {3,2,2,4,4,4,4,4,5,5,5,6,4,5,6,6,7,7,8};
const uint8_t dv1EnemyAtkTable[19] = {1,1,1,1,2,1,2,2,2,3,2,3,2,2,3,3,3,4,5};
const uint8_t dv1MapPos[7][2] = {{22,4},{22,9},{14,9},{7,9},{7,4},{13,4},{17,4}};
const uint16_t dv1MapDistance[7] = {10000,12000,14000,16000,18000,20000,22000};
const uint8_t dv1MapEncounter[7][3] = {{0,1,2},{3,0,1},{4,5,3},{6,7,5},{8,6,4},{9,10,8},{11,9,10}};
// minigame rosters (obj_game / obj_game_2 Create_0)
const char* const dv1G1Sprites[16] = {"spr_agu","spr_tyranomon","spr_picodevimon","spr_biyo","spr_gato","spr_scumon","spr_pal","spr_pata","spr_shellmon","spr_gabu","spr_bakemon","spr_numemon","spr_hangyomon","spr_tento","spr_gazimon","spr_goma"};
const int8_t dv1G1Points[16] = {1,-1,-1,1,1,-1,1,1,-1,1,-1,-1,-1,1,-1,1};
const char* const dv1G2Sprites[16] = {"spr_agu","spr_gabu","spr_biyo","spr_pal","spr_tento","spr_goma","spr_pata","spr_gato","spr_tyranomon","spr_picodevimon","spr_scumon","spr_shellmon","spr_bakemon","spr_numemon","spr_hangyomon","spr_gazimon"};
// ids 0..7 are partners, -1 enemies (frame index doubles as partner id)
bool dv1AreaBonus(int8_t ch,int8_t area){return ((ch==3||ch==5)&&area==2)||((ch==1||ch==4)&&area==3)||((ch==6||ch==7)&&area==4)||((ch==0||ch==2)&&area==5);}

// ---- persistent state (spec section 2) ----
struct Dv1Save {
  uint8_t version; int32_t distance, steps, dpower, battle, wins;
  int8_t cur; bool defeat, battleStart; bool chars[8]; int8_t area; int8_t areas[7]; bool start;
};
Dv1Save dv1;
Dv1Save dv1LastSave; bool dv1HaveSave = false;
void dv1Defaults() {
  dv1 = Dv1Save{}; dv1.version = 1; dv1.distance = 10000; dv1.start = true;
  for (int i = 0; i < 7; i++) dv1.areas[i] = 1;
}
bool dv1SaveValid(const Dv1Save& v) {
  if (v.version != 1 || v.cur < 0 || v.cur > 7 || v.area < 0 || v.area > 6) return false;
  if (v.distance < 0 || v.distance > 9999999 || v.steps < 0 || v.steps > 999999 || v.dpower < 0 || v.dpower > 99) return false;
  for (int i = 0; i < 7; i++) if (v.areas[i] < 1 || v.areas[i] > 2) return false;
  return true;
}
void dv1Load() {
  dv1Defaults();
  Preferences p;
  if (p.begin("dv1-save", true)) {
    Dv1Save v{};
    size_t n = p.getBytesLength("v1");
    if (n == sizeof(v)) { p.getBytes("v1", &v, sizeof(v)); if (dv1SaveValid(v)) dv1 = v; }
    p.end();
  }
  dv1LastSave = dv1; dv1HaveSave = true;
}
void dv1SaveNow() {
  if (!dv1HaveSave || !memcmp(&dv1, &dv1LastSave, sizeof(dv1))) return;
  Preferences p;
  if (p.begin("dv1-save", false)) { p.putBytes("v1", &dv1, sizeof(dv1)); p.end(); }
  dv1LastSave = dv1;
}

// ---- runtime ----
enum Dv1State { DV1_BOOT, DV1_WALK, DV1_MENU, DV1_STATS, DV1_GALLERY, DV1_SELSTATS, DV1_SELDIGI, DV1_MAP, DV1_CHANGEMAP, DV1_SWAPMAP, DV1_SOON, DV1_ALERT, DV1_BSTART, DV1_BMENU, DV1_PUSH, DV1_MATK, DV1_EATK, DV1_READYGO, DV1_EVO, DV1_SWAP, DV1_DEVOLVE, DV1_FINISH, DV1_RESCUE, DV1_GAME1, DV1_G1DIST, DV1_GAME2, DV1_G2DIST, DV1_ENDING };
Dv1State dv1St = DV1_BOOT;
const char* const dv1StateNames[28] = {"BOOT","WALK","MENU","STATS","GALLERY","SELSTATS","SELDIGI","MAP","CHANGEMAP","SWAPMAP","SOON","ALERT","BSTART","BMENU","PUSH","MATK","EATK","READYGO","EVO","SWAP","DEVOLVE","FINISH","RESCUE","GAME1","G1DIST","GAME2","G2DIST","ENDING"};
int dv1StFrame = 0;          // frames since state entry (60 Hz)
uint32_t dv1Frames = 0;      // total logic frames (animation clock)
// boot sub-state (obj_start): phase 0..7, timer countdown, mostrar blink
int dv1BootPhase = 0, dv1BootTimer = 30, dv1BootAnim = 0, dv1BootSel = 0, dv1BootPosX = 32;
bool dv1BootShow = false;
// walk
int dv1StepAnim = 0;         // alarm[0] countdown: step pose window
int dv1StepSnd = -1;         // alarm[1]: -1 idle, else countdown to one dv1_shake
bool dv1Autorun = false;     // obj_char Alarm_3 (serial/debug)
uint32_t dv1AutoT = 0;       // autorun next-step frame
uint32_t dv1NextSave = 0;    // autosave frame (every 600f in WALK)
// menus
int dv1MenuIdx = 0, dv1StatsPage = 0, dv1GalCur = 0, dv1SelStatsPage = 0, dv1SelDigiPage = 0;
int dv1MapCur = 0, dv1ChgArea = 0; int32_t dv1ChgDist = 0;
bool dv1MapBlink = false;
// swap_map animation stage 0..3
int dv1SwapAnim = 0;
// shake detection (obj_digivice_v1/Step_0 parity): per-frame accel delta
// (GML watches delta Y only; we take the max axis delta so any hold direction
// works on the CoreS3) with a 5-frame cooldown, then one step per detection.
float dv1Sens = 0.5f;            // G-delta threshold, serial-tunable
int dv1IdleDiv = 30, dv1StepDiv = 30;  // frames per pose flip (2 Hz idle, 2 Hz step - 4 Hz read as scurrying)
float dv1PrevAcc[3] = {0, 0, 0};
int dv1ShakeCd = 0;
bool dv1ImuOk = false;
// battle chain runtime (not saved; battleStart flag in the save resumes it)
int8_t dv1EnemyId = 0; bool dv1Boss = false;
int dv1MineHp = 3, dv1EnemyHp = 3, dv1MineAtk = 1, dv1EnemyAtk = 1;
int dv1CurEvo = 0, dv1CurTurn = 0;
bool dv1IsHappy = false, dv1Medical = false;
bool dv1Party[8] = {};
int dv1AlertCancels = 0;          // obj_battle: keypress count, >2 (4th press) flees
bool dv1AlertAnim = true, dv1AlertAnim2 = true;  // obj_battle alarm[0]/alarm[1] blink
bool dv1BsAnim = true;            // obj_battle_start animation flag (5-frame blink)
int dv1BsX = 0, dv1BsY = 0, dv1BsImg = 0, dv1BsStage = 0, dv1BsTimer = 0;
int dv1BMenuIdx = 0;              // battle menu entry 0..3
int dv1PushPresses = 0;
int dv1AtkTurno = 0, dv1AtkPosX = 0;  // obj_mine/enemy_attack turno + pos_x
int dv1AtkAlarm = 30;                 // alarm[0] countdown (frames)
bool dv1AtkAnim = false;              // animation flag (sprite frame index)
int dv1FinX = 32;
bool dv1WalkHappy = false, dv1WalkSad = false, dv1WalkMedical = false;
int dv1QaEnemy = -1;              // serial `dv1 battle N` override for the next fight
bool dv1Pause = false;            // serial QA: freeze the frame clock for screenshots
// READY_GO (obj_ready_go): 2 x 180f windows, energy gates the EVO roll
int dv1Energy = 0, dv1ReadyImg = 0, dv1ReadyAlarm = 180;
// EVO cutscene (obj_evo): current_menu 0..29 driven by alarm[0]
int dv1EvoMenu = 0, dv1EvoAlarm = 12, dv1EvoPosY = 0;
bool dv1EvoAnim = false, dv1EvoOk = false;
// battle swap (obj_battle_swap): menu index + blink animation after A
int dv1SwapIdx = 0, dv1SwapTimer = 0, dv1SwapAnimTime = 30, dv1SwapAlarm = 30, dv1SwapTimeout = 0;
bool dv1SwapBlink = true, dv1SwapLocked = false;
int dv1SwapSprite = 0;
// de-evolution cutscene after a battle that evolved (obj_finish_devolve)
int dv1DevAnim = 0, dv1DevAlarm = 30, dv1DevSel = 0;
bool dv1DevFilter = false;
// rescue event (obj_save_char)
int dv1ResCtr = 0, dv1ResAlarm = 60, dv1ResAlarm1 = -1, dv1ResPress = 0, dv1ResFilter = 0;
bool dv1ResShow = true;
int8_t dv1ResChar = -1;
// slot minigame (obj_game) + its distance screen (obj_game_distance)
int dv1G1Roll[2] = {0, 0}, dv1G1Cont[2] = {0, 0}, dv1G1Alarm[2] = {-1, -1};
bool dv1G1Started = false, dv1G1Stopped[2] = {false, false}, dv1G1Done = false;
int dv1G1Result = 0, dv1G1A2 = -1, dv1G1A3 = -1, dv1G1A4 = -1;
bool dv1G1Anim = false;
int dv1GdAlarm = -1; bool dv1GdClosed = false; int dv1GdValue = 0;  // shared by G1/G2 distance
// card minigame (obj_game_2 + obj_control_game_2)
int dv1G2Ctr = 0, dv1G2A0 = 20, dv1G2A1 = -1, dv1G2A2 = -1, dv1G2A3 = -1;
int dv1G2Roll[2] = {0, 0}; bool dv1G2Press[2] = {false, false}, dv1G2Anim = false;
float dv1G2Pts = 0, dv1G2Total = 0; int dv1G2Turn = 0;
// ending parade (obj_finish_digivice_v1)
int dv1EndPos = 32, dv1EndA0 = 20, dv1EndA1 = 6;
bool dv1EndAnim = true, dv1FinMedical = false;
int dv1AfterT = 0;                // happy/sad aftermath frames (GML alarm[2])
int dv1WalkAnimT = 30;            // obj_char alarm[1]: 30f blink clock
bool dv1WalkAnim = false;         // true = normal pose, false = celebration/defeat pose

// ---- LCD drawing helpers (32x16 virtual LCD shared with the vpet) ----
void dv1Bit(const Dv1Sprite* s, int x, int y, int frame = 0, bool flip = false) {
  if (!s) return;
  int f = frame % s->frames, stride = (s->w + 7) / 8;
  for (int yy = 0; yy < s->h; yy++) for (int xx = 0; xx < s->w; xx++) {
    int sx = flip ? s->w - 1 - xx : xx;
    if (s->bits[f * stride * s->h + yy * stride + sx / 8] & (0x80 >> (sx % 8))) pixel(x + xx, y + yy, ink);
  }
}
void dv1Spr(const char* name, int x, int y, int frame = 0, bool flip = false) { dv1Bit(dv1Find(name), x, y, frame, flip); }
int dv1Anim2() { return (dv1Frames / dv1StepDiv) % 2; }  // walk pose flip (GML: 10 Hz)
int dv1Idle() { return (dv1Frames / dv1IdleDiv) % 2; }  // idle breathing flip
// draw_number_with_sprite parity: digits right-aligned at rightX, 5 px per digit
void dv1Num(int32_t v, int rightX, int y) {
  const Dv1Sprite* n = dv1Find("spr_numbers");
  if (v < 0) v = 0;
  char buf[11]; snprintf(buf, sizeof(buf), "%ld", (long)v);
  int len = strlen(buf);
  for (int i = 0; i < len; i++) dv1Bit(n, rightX - (len - 1 - i) * 5, y, buf[i] - '0');
}
void dv1Pose(int charIdx, int pose, int x, int y, int frame, bool flip = false) { dv1Spr(dv1Partners[charIdx].pose[pose], x, y, frame, flip); }

// ---- transitions ----
void dv1Go(Dv1State s);
void dv1GoWalkAfter(bool happy, bool medical = false) {  // obj_char aftermath entry
  dv1Go(DV1_WALK);
  dv1WalkHappy = happy; dv1WalkSad = !happy; dv1WalkMedical = medical;
  dv1AfterT = happy ? 240 : 270;
  playSound(happy ? "dv1happy" : "dv1sad");
}
void dv1Go(Dv1State s) {
  bool fromMenu = (dv1St == DV1_MENU);  // obj_control_game_2 resets totals via the menu
  dv1St = s; dv1StFrame = 0;
  if (s == DV1_WALK) { dv1NextSave = dv1Frames + 600; dv1WalkHappy = dv1WalkSad = false; dv1WalkAnim = false; dv1WalkAnimT = 30; }
  if (s == DV1_MAP) { dv1MapCur = dv1.area; dv1MapBlink = false; }
  if (s == DV1_SWAPMAP) dv1SwapAnim = 0;
  if (s == DV1_ALERT) {  // obj_battle Create
    dv1Autorun = false;
    playSound("dv1enc");
    dv1AlertCancels = 0;
    dv1AlertAnim = true; dv1AlertAnim2 = true;
  }
  if (s == DV1_BSTART) {  // obj_battle_start Create
    const uint8_t* list = dv1MapEncounter[dv1.area];
    dv1EnemyId = list[random(3)];
    dv1Boss = dv1.distance == 0;
    if (dv1Boss) dv1EnemyId = 12 + dv1.area;
    if (dv1QaEnemy >= 0) { dv1EnemyId = dv1QaEnemy; dv1QaEnemy = -1; dv1Boss = dv1EnemyId >= 12; }
    const Dv1Partner& p = dv1Partners[dv1.cur];
    dv1CurEvo = 0; dv1CurTurn = 0;
    dv1MineHp = p.hp[0];
    dv1EnemyHp = dv1EnemyHpTable[dv1EnemyId];
    memcpy(dv1Party, dv1.chars, sizeof(dv1Party));
    dv1IsHappy = false;
    dv1BsStage = 0; dv1BsImg = 0; dv1BsTimer = 0; dv1BsAnim = true;
    if (dv1Boss) { dv1BsX = -16; dv1BsY = -8; } else { dv1BsX = 8; dv1BsY = 0; playSound("dv1alert"); }
  }
  if (s == DV1_BMENU) dv1BMenuIdx = 0;
  if (s == DV1_PUSH) dv1PushPresses = 0;
  if (s == DV1_MATK || s == DV1_EATK) {  // obj_mine_attack / obj_enemy_attack Create
    const Dv1Partner& p = dv1Partners[dv1.cur];
    dv1EnemyAtk = dv1EnemyAtkTable[dv1EnemyId];
    if (s == DV1_MATK) {  // terrain bonus, boss penalty are mine-only in GML
      dv1MineAtk = p.atk[dv1CurEvo] + (dv1AreaBonus(dv1.cur, dv1.area) ? 1 : 0);
      if (dv1Boss) dv1MineAtk -= 1;
    }
    dv1AtkAnim = false; dv1AtkTurno = 0; dv1AtkPosX = 0; dv1AtkAlarm = 30;
  }
  if (s == DV1_FINISH) { dv1FinX = 32; dv1CurEvo = 0; }
  if (s == DV1_READYGO) {  // obj_ready_go Create
    dv1Energy = 0; dv1ReadyImg = 0; dv1ReadyAlarm = 180;
    playSound("dv1ready");
  }
  if (s == DV1_EVO) {  // obj_evo Create (dv1EvoOk set by READY_GO)
    dv1EvoAnim = false; dv1EvoMenu = 0; dv1EvoAlarm = 12; dv1EvoPosY = 0;
    playSound("dv1evo");
  }
  if (s == DV1_DEVOLVE) {  // obj_finish_devolve Create
    dv1DevAnim = 0; dv1DevFilter = false; dv1DevSel = dv1CurEvo; dv1DevAlarm = 30;
    if (dv1CurEvo == 0) { dv1Go(DV1_FINISH); return; }  // never evolved: straight out
  }
  if (s == DV1_RESCUE) {  // obj_save_char Create
    dv1ResCtr = 0; dv1ResAlarm = 60; dv1ResAlarm1 = -1;
    dv1ResShow = true; dv1ResPress = 0; dv1ResFilter = 0;
    bool all = true;
    for (int i = 0; i < 8; i++) if (!dv1.chars[i]) all = false;
    if (all) { dv1Go(DV1_WALK); return; }  // GML: nothing left to rescue
    int8_t locked[8]; int n = 0;
    for (int i = 0; i < 8; i++) if (!dv1.chars[i]) locked[n++] = i;
    dv1ResChar = locked[random(n)];
  }
  if (s == DV1_GAME1) {  // obj_game Create
    dv1G1Roll[0] = random(16); dv1G1Roll[1] = random(16);
    dv1G1Cont[0] = dv1G1Cont[1] = 0;
    dv1G1Alarm[0] = dv1G1Alarm[1] = -1;
    dv1G1Started = false; dv1G1Stopped[0] = dv1G1Stopped[1] = false; dv1G1Done = false;
    dv1G1Result = 0; dv1G1A2 = dv1G1A3 = dv1G1A4 = -1; dv1G1Anim = false;
  }
  if (s == DV1_G1DIST || s == DV1_G2DIST) {  // obj_game[_2]_distance Create
    dv1GdAlarm = 120; dv1GdClosed = false;
    dv1GdValue = s == DV1_G1DIST ? dv1G1Result : (int)(dv1G2Total * 50);
    playSound("dv1sel");
  }
  if (s == DV1_GAME2) {  // obj_game_2 Create (obj_control_game_2 resets totals)
    if (fromMenu) { dv1G2Total = 0; dv1G2Turn = 0; }
    dv1G2Ctr = 0; dv1G2A0 = 20; dv1G2A1 = dv1G2A2 = dv1G2A3 = -1;
    dv1G2Roll[0] = random(16); dv1G2Roll[1] = random(16);
    dv1G2Press[0] = dv1G2Press[1] = false; dv1G2Anim = false; dv1G2Pts = 0;
  }
  if (s == DV1_ENDING) {  // obj_finish Create
    dv1EndPos = 32; dv1EndA0 = 20; dv1EndA1 = 6; dv1EndAnim = true;
  }
  if (s == DV1_FINISH) dv1FinMedical = false;
  if (s == DV1_SWAP) {  // obj_battle_swap Create: spend current partner, jump to next
    dv1SwapBlink = true; dv1SwapLocked = false; dv1SwapAnimTime = 30;
    dv1SwapTimer = 0; dv1SwapSprite = 0; dv1SwapAlarm = 30; dv1SwapTimeout = 0;
    dv1Party[dv1.cur] = false;
    dv1SwapIdx = dv1.cur;
    for (int i = 0; i < 8 && !dv1Party[dv1SwapIdx]; i++) dv1SwapIdx = (dv1SwapIdx + 1) % 8;
    dv1.cur = dv1SwapIdx;
  }
}

// ---- step logic (obj_main Keyboard_32 / obj_char Alarm_3 parity) ----
void dv1StepAdd() {
  if (dv1.defeat || dv1.battleStart) return;
  dv1.steps++; if (dv1.steps > 999999) dv1.steps = 0;
  if (dv1.distance > 0) dv1.distance--;
  if (dv1.steps % 100 == 0 && dv1.dpower < 99) dv1.dpower++;
  if (dv1StepSnd < 0) dv1StepSnd = 10;  // one dv1_shake after 10 frames
  dv1StepAnim = 180;                    // walk pose window
  if (dv1.distance == 0) dv1.battleStart = true;          // boss at area end
  else if (dv1.steps % 500 == 0) dv1.battleStart = true;  // random encounter
}

// ---- attack turn (obj_mine_attack / obj_enemy_attack Alarm_0 chain) ----
int dv1AtkTick(bool mine) {
  // GML asymmetry (verbatim): windup speed = evo for both objects; shot speed
  // = evo on my turn but boss on the enemy turn... except the enemy's second
  // phase, which goes back to evo. Copied as-is.
  int t = dv1AtkTurno;
  int evoAlarm = dv1CurEvo ? 12 : 6, bossAlarm = dv1Boss ? 12 : 6;
  if (t == 0) { dv1AtkAnim = true; dv1AtkTurno++; return evoAlarm; }
  if (t >= 1 && t <= 16) {
    if (t == 3) playSound("dv1hit");
    dv1AtkPosX--;
    dv1AtkTurno += mine ? (dv1CurEvo ? 2 : 1) : (dv1Boss ? 2 : 1);
    if (dv1AtkTurno >= 8) dv1AtkAnim = false;
    return mine ? evoAlarm : bossAlarm;
  }
  if (t == 17) { dv1AtkTurno++; dv1AtkPosX = 0; return 6; }
  if (t >= 18 && t <= 36) {
    if (mine) { dv1AtkPosX--; dv1AtkTurno += dv1Boss ? 2 : 1; return bossAlarm; }
    dv1AtkPosX++; dv1AtkTurno += dv1CurEvo ? 2 : 1; return evoAlarm;
  }
  if (t > 36 && t <= 45) { dv1AtkAnim = !dv1AtkAnim; dv1AtkTurno++; return 12; }
  if (t == 46) { dv1AtkTurno++; return 90; }
  if (t == 47) {  // GML: damage lands here
    if (mine) dv1EnemyHp = std::max(0, dv1EnemyHp - dv1MineAtk);
    else dv1MineHp = std::max(0, dv1MineHp - dv1EnemyAtk);
    playSound("dv1sel");
    dv1AtkTurno++; return 90;
  }
  // turno 48: turn bookkeeping + end check
  dv1CurTurn++;
  bool end = (dv1CurTurn == 3 && !dv1Boss) || (dv1CurTurn == 5 && dv1Boss) || dv1MineHp == 0 || dv1EnemyHp == 0;
  if (end) { dv1IsHappy = dv1MineHp >= dv1EnemyHp; dv1Go(DV1_DEVOLVE); }
  else dv1Go(DV1_BMENU);
  return 90;
}

void dv1EnergyAdd() {  // obj_ready_go KeyPress_32
  if (dv1St != DV1_READYGO || dv1ReadyImg >= 2) return;
  dv1Energy += random(3);             // irandom(2) = 0..2 inclusive
  if (dv1Energy > 10) dv1Energy = 3;  // over-charging resets the meter
}
// ---- per-frame state logic (60 Hz) ----
void dv1SampleImu() {
  if (!dv1ImuOk) return;
  M5.Imu.update();
  float ax, ay, az;
  M5.Imu.getAccelData(&ax, &ay, &az);
  float d = fabsf(ax - dv1PrevAcc[0]);
  if (fabsf(ay - dv1PrevAcc[1]) > d) d = fabsf(ay - dv1PrevAcc[1]);
  if (fabsf(az - dv1PrevAcc[2]) > d) d = fabsf(az - dv1PrevAcc[2]);
  dv1PrevAcc[0] = ax; dv1PrevAcc[1] = ay; dv1PrevAcc[2] = az;
  if (dv1ShakeCd > 0) dv1ShakeCd--;
  if (d > dv1Sens && dv1ShakeCd == 0) {
    dv1ShakeCd = 5;
    if (dv1St == DV1_WALK) {
      dv1StepAdd();
      Serial.printf("DV1 SHAKE delta=%.2f steps=%ld\n", d, (long)dv1.steps);
    } else if (dv1St == DV1_READYGO) {
      dv1EnergyAdd();
      Serial.printf("DV1 SHAKE delta=%.2f energy=%d\n", d, dv1Energy);
    }
  }
}
void dv1Frame() {
  dv1SampleImu();
  dv1Frames++;
  int f = ++dv1StFrame;
  // GML: menu screens bounce back to the walk object the moment a battle starts
  if (dv1.battleStart && !dv1WalkHappy && !dv1WalkSad &&
      (dv1St == DV1_MENU || dv1St == DV1_STATS || dv1St == DV1_GALLERY || dv1St == DV1_SELSTATS || dv1St == DV1_SELDIGI)) {
    dv1Go(DV1_ALERT);
    return;
  }
  switch (dv1St) {
    case DV1_BOOT: {
      if (dv1BootTimer > 0 && --dv1BootTimer == 0) {
        switch (dv1BootPhase) {
          case 0: case 1: case 2: case 4:  // 10-frame animation ticks
            dv1BootTimer = 10; dv1BootAnim++;
            if (dv1BootPhase == 0 && dv1BootAnim > 8) dv1BootAnim = 0;
            if (dv1BootPhase == 1 && dv1BootAnim >= 2) { dv1BootPhase = 2; dv1BootAnim = 0; }
            if (dv1BootPhase == 2) { dv1BootShow = !dv1BootShow; if (dv1BootAnim > 8) { dv1BootPhase = 3; dv1BootAnim = 0; } }
            if (dv1BootPhase == 4) { dv1BootShow = !dv1BootShow; if (dv1BootAnim > 9) { dv1BootPhase = 5; dv1BootAnim = 0; } }
            break;
          case 5:  // walk-in: 6 frames per pixel until x==8
            if (dv1BootPosX > 8) { dv1BootPosX--; dv1BootTimer = (dv1BootPosX == 8) ? 0 : 6; }
            if (dv1BootPosX == 8 && dv1BootTimer == 0) { playSound("dv1happy"); dv1BootTimer = 60; dv1BootPhase = 6; dv1BootAnim = 0; }
            break;
          case 6:  // blink happy 5 ticks
            dv1BootTimer = 60; dv1BootShow = !dv1BootShow; dv1BootAnim++;
            if (dv1BootAnim == 5) dv1BootPhase = 7;
            break;
          case 7:
            dv1.start = false; dv1SaveNow(); dv1Go(DV1_WALK);
            break;
        }
      }
      break;
    }
    case DV1_WALK: {
      if (--dv1WalkAnimT <= 0) { dv1WalkAnimT = 30; dv1WalkAnim = !dv1WalkAnim; }  // obj_char alarm[1]
      if (dv1.battleStart && !dv1WalkHappy && !dv1WalkSad) { dv1Go(DV1_ALERT); break; }
      if (dv1StepSnd > 0 && --dv1StepSnd == 0) { playSound("dv1shake"); dv1StepSnd = -1; }
      if (dv1StepAnim > 0) dv1StepAnim--;
      if (dv1Autorun && dv1Frames >= dv1AutoT) { dv1AutoT = dv1Frames + 10; dv1StepAdd(); }
      if ((dv1WalkHappy || dv1WalkSad) && dv1AfterT > 0 && --dv1AfterT == 0) {
        // obj_char Alarm_2: clear defeat; sad -> 50% defeat; happy -> map advance
        dv1.defeat = false;
        if (dv1WalkSad && random(100) < 50) dv1.defeat = true;
        bool toMap = dv1WalkHappy && dv1.distance == 0;
        bool rescue = false;
        if (dv1WalkHappy && dv1.distance != 0 && !dv1WalkMedical && random(101) < 10) {
          for (int i = 0; i < 8; i++) if (!dv1.chars[i]) rescue = true;  // skip when complete
        }
        dv1WalkHappy = dv1WalkSad = false;
        dv1SaveNow();
        if (toMap) { dv1Go(DV1_SWAPMAP); break; }
        if (rescue) { dv1Go(DV1_RESCUE); break; }  // obj_char Alarm_2: 10% chance
      }
      if (dv1Frames >= dv1NextSave) { dv1SaveNow(); dv1NextSave = dv1Frames + 600; }
      break;
    }
    case DV1_ALERT:  // obj_battle: two independent blink clocks
      if (f % 30 == 0) dv1AlertAnim = !dv1AlertAnim;
      if (f % 10 == 0) dv1AlertAnim2 = !dv1AlertAnim2;
      break;
    case DV1_BSTART: {
      if (!dv1Boss) {
        // alarm2 @60/90/120: frame flips, then menu (counter==2)
        if (f % 5 == 0) dv1BsAnim = !dv1BsAnim;  // alarm[0] = 5
        if (f == 60 || f == 90) dv1BsImg ^= 1;
        if (f == 120) dv1Go(DV1_BMENU);
      } else {
        // GML only starts alarm[0] after the slide lands: solid while moving
        if (dv1BsStage >= 2 && f % 5 == 0) dv1BsAnim = !dv1BsAnim;
        // slide x -16..0 @3f, y -8..0 @30f, blink 30f, menu at +90f
        if (dv1BsStage == 0) {
          if (f % 3 == 0 && dv1BsX < 0 && ++dv1BsX == 0) { dv1BsStage = 1; playSound("dv1alert"); }
        } else if (dv1BsStage == 1) {
          if (f % 30 == 0) { dv1BsY += 4; if (dv1BsY >= 0) { dv1BsY = 0; dv1BsStage = 2; dv1BsTimer = f; } }
        } else {
          int g = f - dv1BsTimer;  // Alarm_4: 60 -> 30 -> 30, menu at +120
          if (g == 60) dv1BsImg = 0;
          if (g == 120) dv1Go(DV1_BMENU);
        }
      }
      break;
    }
    case DV1_PUSH: {
      if (f >= 300) {  // obj_battle_push Alarm_0: press*3 > irandom(100)
        bool mine = (long)dv1PushPresses * 3 > random(101);
        dv1Go(mine ? DV1_MATK : DV1_EATK);
      }
      break;
    }
    case DV1_MATK:
    case DV1_EATK:
      if (--dv1AtkAlarm <= 0) dv1AtkAlarm = dv1AtkTick(dv1St == DV1_MATK);
      break;
    case DV1_READYGO:  // obj_ready_go Alarm_0: 180f show, 180f window, then roll
      if (--dv1ReadyAlarm == 0) {
        if (dv1ReadyImg < 1) { dv1ReadyImg++; dv1ReadyAlarm = 180; }
        else {
          dv1EvoOk = dv1Energy * 10 > (int)random(101);
          Serial.printf("DV1 evo roll energy=%d chance=%d ok=%d\n", dv1Energy, dv1Energy * 10, dv1EvoOk ? 1 : 0);
          dv1Go(DV1_EVO);
        }
      }
      break;
    case DV1_EVO:  // obj_evo Alarm_0: 30 step menu
      if (--dv1EvoAlarm == 0) {
        int t = dv1EvoMenu;
        if (t < 11) { dv1EvoAlarm = 12; dv1EvoMenu++; }
        else if (t < 16) { dv1EvoAlarm = 30; dv1EvoAnim = !dv1EvoAnim; dv1EvoMenu++; }
        else if (t <= 18) { dv1EvoAlarm = 60; dv1EvoMenu++; }
        else if (t < 25) { dv1EvoAlarm = 12; dv1EvoAnim = !dv1EvoAnim; dv1EvoMenu++; }
        else if (t == 25) { dv1EvoAlarm = 60; dv1EvoMenu++; }
        else if (t <= 27) { dv1EvoAlarm = 60; dv1EvoPosY += 4; dv1EvoMenu++; }
        else if (t == 28) { dv1EvoAlarm = 60; dv1EvoMenu++; }
        else {  // t == 29: land the evolution, back to the push window
          if (dv1EvoOk && dv1CurEvo < 2) {
            dv1CurEvo++;
            dv1MineHp = dv1Partners[dv1.cur].hp[dv1CurEvo];  // evolution heals to full
          }
          dv1SaveNow();
          dv1Go(DV1_PUSH);
        }
      }
      break;
    case DV1_SWAP:  // obj_battle_swap Alarm_0 (blink) + Alarm_1 (330f -> push)
      if (dv1SwapLocked) {
        dv1SwapTimer++;
        if (--dv1SwapAlarm <= 0) {
          if (dv1SwapTimer <= 3) dv1SwapBlink = !dv1SwapBlink;
          else if (dv1SwapTimer < 14) { dv1SwapAnimTime = 6; dv1SwapBlink = !dv1SwapBlink; }
          else { dv1SwapBlink = true; dv1SwapAnimTime = 30; dv1SwapSprite ^= 1; }
          dv1SwapAlarm = dv1SwapAnimTime;
        }
        if (--dv1SwapTimeout <= 0) {
          dv1.cur = dv1SwapIdx; dv1CurEvo = 0;
          dv1MineHp = dv1Partners[dv1.cur].hp[0];
          dv1Party[dv1.cur] = false;
          dv1SaveNow();
          dv1Go(DV1_PUSH);
        }
      }
      break;
    case DV1_DEVOLVE:  // obj_finish_devolve Alarm_0: blink back down to L0
      if (--dv1DevAlarm == 0) {
        int a = dv1DevAnim++;
        if (a == 0) { dv1DevSel = dv1CurEvo; dv1DevFilter = false; dv1DevAlarm = 30; }
        else if (a == 1) { dv1DevSel = dv1CurEvo; dv1DevFilter = true; dv1DevAlarm = 30; }
        else if (a == 2) { dv1DevSel = dv1CurEvo; dv1DevFilter = false; dv1DevAlarm = 30; }
        else if (a == 3) { dv1DevSel = dv1CurEvo; dv1DevFilter = true; dv1DevAlarm = 120; }
        else if (a == 4) { dv1DevSel = 0; dv1DevFilter = true; dv1DevAlarm = 15; }
        else if (a == 5) { dv1DevSel = dv1CurEvo; dv1DevFilter = true; dv1DevAlarm = 15; }
        else if (a == 6) { dv1DevSel = 0; dv1DevFilter = true; dv1DevAlarm = 15; }
        else if (a == 7) { dv1DevSel = dv1CurEvo; dv1DevFilter = true; dv1DevAlarm = 15; }
        else if (a < 15) { dv1DevSel = 0; dv1DevFilter = (a % 2 == 1); dv1DevAlarm = 15; }
        else dv1Go(DV1_FINISH);
      }
      break;
    case DV1_RESCUE: {  // obj_save_char Alarm_0/Alarm_1
      if (dv1ResAlarm > 0 && --dv1ResAlarm == 0) {
        int c = dv1ResCtr;
        if (c <= 1) { dv1ResCtr++; dv1ResAlarm = 60; }
        else if (c <= 7) { dv1ResCtr++; dv1ResShow = !dv1ResShow; dv1ResAlarm = 30; }
        else if (c == 8) { dv1ResAlarm1 = 180; }  // press window opens
        else if (c < 17) { dv1ResShow = !dv1ResShow; dv1ResAlarm = 12; dv1ResCtr++; }
        else if (c < 20) { if (dv1ResPress > 12) dv1ResShow = !dv1ResShow; dv1ResAlarm = 30; dv1ResCtr++; }
        else if (c == 20) { dv1ResAlarm = 60; dv1ResCtr++; }
        else {  // 21: unlock and back to the walk screen
          if (dv1ResPress > 12) { dv1.chars[dv1ResChar] = true; }
          dv1SaveNow();
          dv1Go(DV1_WALK);
        }
      }
      if (dv1ResAlarm1 > 0 && --dv1ResAlarm1 == 0) {  // Alarm_1: window over, judge
        playSound(dv1ResPress > 12 ? "dv1start" : "dv1sadsm");
        dv1ResCtr++;
        dv1ResAlarm = 10;
      }
      break;
    }
    case DV1_GAME1: {  // obj_game alarms
      for (int r = 0; r < 2; r++) {  // two reels (Alarm_0 / Alarm_1)
        if (dv1G1Alarm[r] > 0 && --dv1G1Alarm[r] == 0) {
          if (!dv1G1Stopped[r]) dv1G1Alarm[r] = 6;
          else { dv1G1Alarm[r] = 24; dv1G1Cont[r]++; }
          dv1G1Roll[r] = (dv1G1Roll[r] + 1) % 16;
          if (dv1G1Cont[r] == 3) dv1G1Alarm[r] = -1;
          if (r == 1) playSound("dv1sel");  // Alarm_1 ticks double as the spin sound
        }
      }
      if (dv1G1Cont[0] == 3 && dv1G1Cont[1] == 3 && !dv1G1Done) {  // obj_game Step_0
        dv1G1Done = true;
        int a = dv1G1Points[dv1G1Roll[0]], b = dv1G1Points[dv1G1Roll[1]], pts = 0;
        if (a == 1 && b == 1) pts = dv1G1Roll[0] == dv1G1Roll[1] ? 4 : 2;
        else if (a == -1 && b == -1) pts = dv1G1Roll[0] == dv1G1Roll[1] ? -4 : -2;
        dv1G1Result = pts * 50;
        dv1G1A2 = 240; dv1G1A3 = 30; dv1G1A4 = 30;
      }
      if (dv1G1A2 > 0 && --dv1G1A2 == 0) { dv1Go(DV1_G1DIST); break; }
      if (dv1G1A3 > 0 && --dv1G1A3 == 0) {  // Alarm_3: score jingle
        if (dv1G1Result > 0) playSound("dv1start");
        else if (dv1G1Result < 0) playSound("dv1sadsm");
        else playSound("dv1sadhp");
      }
      if (dv1G1A4 > 0 && --dv1G1A4 == 0) { dv1G1Anim = !dv1G1Anim; dv1G1A4 = 30; }
      break;
    }
    case DV1_GAME2: {  // obj_game_2 alarms
      if (dv1G2A0 > 0 && --dv1G2A0 == 0) {
        if (dv1G2Ctr < 16) { dv1G2A0 = 20; dv1G2Ctr++; }
        else dv1G2A1 = 120;
      }
      if (dv1G2A1 > 0 && --dv1G2A1 == 0) {  // judge the round (Alarm_1)
        dv1G2Ctr++;
        dv1G2A2 = 240; dv1G2A3 = 30;
        for (int r = 0; r < 2; r++) {
          bool enemy = dv1G2Roll[r] >= 8;  // ids 8..15 are the -1 entries
          if (enemy && dv1G2Press[r]) dv1G2Pts += 0.5f;
          else if (!enemy && dv1G2Press[r]) dv1G2Pts -= 0.5f;
          else if (enemy && !dv1G2Press[r]) dv1G2Pts -= 0.5f;
          else dv1G2Pts += 0.5f;
        }
        if (dv1G2Pts > 0) playSound("dv1start");
        else if (dv1G2Pts < 0) playSound("dv1sadsm");
        else playSound("dv1sadhp");
      }
      if (dv1G2A2 > 0 && --dv1G2A2 == 0) {  // Alarm_2: bank points, next round
        dv1G2Total += dv1G2Pts; dv1G2Turn++;
        if (dv1G2Turn == 4) { dv1Go(DV1_G2DIST); break; }
        dv1Go(DV1_GAME2);
        break;
      }
      if (dv1G2A3 > 0 && --dv1G2A3 == 0) { dv1G2Anim = !dv1G2Anim; dv1G2A3 = 30; }
      break;
    }
    case DV1_G1DIST:
    case DV1_G2DIST:  // obj_game[_2]_distance Alarm_0
      if (dv1GdAlarm > 0 && --dv1GdAlarm == 0) {
        dv1.distance -= dv1GdValue;
        if (dv1.distance <= 0) dv1.distance = 0;
        dv1GdClosed = true;
        playSound("dv1sel");
        dv1SaveNow();
      }
      break;
    case DV1_ENDING: {  // obj_finish_digivice_v1
      if (dv1EndA0 > 0 && --dv1EndA0 == 0) {
        if (dv1EndPos >= -140) { dv1EndAnim = !dv1EndAnim; dv1EndA0 = 12; dv1EndPos--; }
        else if (dv1EndPos == -141) { dv1EndA0 = 120; dv1EndPos--; }
        else if (dv1EndPos == -142) { dv1EndA0 = 360; dv1EndAnim = !dv1EndAnim; dv1EndPos--; }
        else {  // -143: post-game begins
          dv1.distance = 22000;
          dv1IsHappy = true;
          dv1SaveNow();
          dv1Go(DV1_FINISH);  // resets dv1FinMedical
          dv1FinMedical = true;  // finish_battle(medical): no rescue after the ending
        }
      }
      if (dv1EndA1 > 0 && --dv1EndA1 == 0) { playSound("dv1end"); dv1EndA1 = 120; }
      break;
    }
    case DV1_FINISH: {
      if (f % 3 == 0 && dv1FinX > 8) dv1FinX--;
      if (dv1FinX <= 8) {
        dv1.battleStart = false;
        dv1.battle++; if (dv1IsHappy) dv1.wins++;  // GML never counts: spec deviation 1
        if (!dv1IsHappy) { dv1.distance += 500; dv1.dpower = std::max(0, dv1.dpower - 2); }
        bool happy = dv1IsHappy;
        dv1SaveNow();
        dv1GoWalkAfter(happy, dv1FinMedical);
      }
      break;
    }
    case DV1_MAP:
      if (f % 30 == 0) dv1MapBlink = !dv1MapBlink;
      break;
    case DV1_SWAPMAP:  // obj_swap_map: blink 240f -> sound_change -> 240f -> apply
      if (dv1SwapAnim == 0 && f >= 240) { dv1SwapAnim = 1; playSound("dv1change"); }
      else if (dv1SwapAnim == 1 && f >= 480) {
        dv1SwapAnim = 2;
        dv1.areas[dv1.area] = 2;
        int next = dv1.area + 1; if (next > 6) next = 0;
        dv1.distance += dv1MapDistance[next];
        dv1.area = next;
        dv1SaveNow();
        if (next == 0) { dv1Go(DV1_ENDING); break; }  // wrapped to area 0: the parade
        dv1Go(DV1_WALK);
      }
      break;
    case DV1_SOON:
      if (f >= 90) dv1Go(DV1_MENU);
      break;
    default: break;
  }
}
void dv1Tick() {  // 60 Hz scheduler driven from appTick
  static uint32_t last = 0;
  if (dv1Pause) { last = millis(); return; }  // serial QA freeze (`dv1 pause`)
  uint32_t now = millis();
  if (!last) last = now;
  while (now - last >= 16) { last += 16; dv1Frame(); if (dv1StFrame > 120000) dv1StFrame = 100000; }
}

// ---- input (A=accept, B=select, C=cancel) ----
void dv1KeyA() {
  switch (dv1St) {
    case DV1_WALK:  // obj_char KeyPress_37/38: stats / menu (blocked during aftermath)
      if (!dv1WalkHappy && !dv1WalkSad) { playSound("dv1sel"); dv1StatsPage = 0; dv1Go(DV1_STATS); }
      break;
    case DV1_BOOT:
      if (dv1BootPhase == 0) { playSound("dv1start"); dv1BootPhase = 1; dv1BootAnim = 0; dv1BootTimer = 10; }
      else if (dv1BootPhase == 3) {  // confirm partner (silent in GML)
        dv1.cur = dv1BootSel; dv1.chars[dv1BootSel] = true;
        dv1BootPhase = 4; dv1BootAnim = 0; dv1BootTimer = 10; dv1SaveNow();
      }
      break;
    case DV1_MENU:
      switch (dv1MenuIdx) {
        case 0: playSound("dv1sel"); dv1GalCur = dv1.cur; dv1Go(DV1_GALLERY); break;
        case 1: playSound("dv1sel"); dv1Go(DV1_MAP); break;
        case 2: playSound("dv1sel"); dv1Go(DV1_GAME1); break;
        case 3: playSound("dv1sel"); dv1Go(DV1_GAME2); break;
        case 4:
          if (dv1.defeat) { dv1.defeat = false; dv1Go(DV1_WALK); }  // medical revive
          else playSound("dv1cancel");
          break;
        case 5: playSound("dv1cancel"); break;               // connect: not ported
      }
      break;
    case DV1_STATS: playSound("dv1sel"); dv1StatsPage = (dv1StatsPage + 1) % 4; break;
    case DV1_GALLERY: playSound("dv1sel"); dv1SelStatsPage = 0; dv1Go(DV1_SELSTATS); break;
    case DV1_SELSTATS: playSound("dv1sel"); dv1SelDigiPage = 0; dv1Go(DV1_SELDIGI); break;
    case DV1_MAP: {
      bool complete = true;
      for (int i = 0; i < 7; i++) if (dv1.areas[i] != 2) complete = false;
      if (complete) {
        playSound("dv1sel");
        dv1ChgArea = dv1MapCur;
        dv1ChgDist = (dv1MapCur == dv1.area) ? dv1.distance : (int32_t)dv1MapDistance[dv1MapCur];
        dv1Go(DV1_CHANGEMAP);
      } else playSound("dv1cancel");
      break;
    }
    case DV1_CHANGEMAP:
      playSound("dv1sel");
      dv1.area = dv1ChgArea; dv1.distance = dv1ChgDist; dv1SaveNow();
      dv1Go(DV1_WALK);
      break;
    case DV1_ALERT: dv1Go(DV1_BSTART); break;  // obj_battle KeyPress_37/38 (silent)
    case DV1_BMENU:
      if (dv1BMenuIdx == 0) { playSound("dv1sel"); dv1Go(DV1_PUSH); }
      else if (dv1BMenuIdx == 1) {  // evolve: L0->1 costs 3 D-Power, L1->2 costs 6
        int need = dv1CurEvo == 0 ? 3 : 6;
        if (dv1CurEvo < 2 && dv1.dpower >= need) {
          dv1.dpower -= need; dv1SaveNow(); playSound("dv1sel"); dv1Go(DV1_READYGO);
        } else playSound("dv1cancel");
      }
      else if (dv1BMenuIdx == 2) {  // swap: needs another unlocked partner left
        bool other = false;
        for (int i = 0; i < 8; i++) if (dv1Party[i] && i != dv1.cur) other = true;
        if (other) { playSound("dv1sel"); dv1Go(DV1_SWAP); } else playSound("dv1cancel");
      }
      else {  // flee: random(100) < 20, boss always fails
        playSound("dv1sel");
        dv1.battleStart = false;
        int chance = random(100);
        if (dv1.distance == 0) chance = 100;
        if (20 > chance) dv1IsHappy = true;
        else { dv1IsHappy = false; dv1.distance += 500; dv1.dpower = std::max(0, dv1.dpower - 2); }
        dv1SaveNow();
        dv1Go(DV1_DEVOLVE);  // current_evo == 0 -> straight to finish
      }
      break;
    case DV1_PUSH: dv1PushPresses++; break;  // mash: A or B both count (UX deviation)
    case DV1_GAME1:  // obj_game KeyPress_37/38 are identical
    case DV1_G1DIST:
      if (dv1St == DV1_G1DIST) { if (dv1GdClosed) dv1Go(DV1_GAME1); }
      else if (!(dv1G1Cont[0] == 3 && dv1G1Cont[1] == 3)) {
        if (!dv1G1Started) { playSound("dv1sel"); dv1G1Alarm[0] = dv1G1Alarm[1] = 6; dv1G1Started = true; }
        else if (!dv1G1Stopped[0]) { dv1G1Stopped[0] = true; dv1G1Alarm[0] = 12; }
        else if (!dv1G1Stopped[1]) { dv1G1Stopped[1] = true; dv1G1Alarm[1] = 12; }
      }
      break;
    case DV1_GAME2: if (dv1G2Ctr == 16) dv1G2Press[0] = true; break;  // A = attack left
    case DV1_G2DIST: if (dv1GdClosed) { dv1G2Total = 0; dv1G2Turn = 0; dv1Go(DV1_GAME2); } break;
    case DV1_SWAP:  // obj_battle_swap KeyPress_37: lock in, 330f blink, then push
      if (!dv1SwapLocked) {
        playSound("dv1sel");
        dv1SwapLocked = true; dv1SwapTimeout = 330; dv1SwapAlarm = dv1SwapAnimTime;
      }
      break;
    default: break;
  }
}
void dv1KeyB() {
  switch (dv1St) {
    case DV1_BOOT:
      if (dv1BootPhase == 3) { playSound("dv1sel"); dv1BootSel = (dv1BootSel + 1) % 8; }
      break;
    case DV1_WALK:
      if (!dv1WalkHappy && !dv1WalkSad) { playSound("dv1sel"); dv1MenuIdx = 0; dv1Go(DV1_MENU); }
      break;
    case DV1_MENU: playSound("dv1sel"); dv1MenuIdx = (dv1MenuIdx + 1) % 6; break;
    case DV1_STATS: playSound("dv1sel"); dv1Go(DV1_MENU); break;
    case DV1_GALLERY: {  // cycle unlocked partners; browsing switches partner (GML parity)
      playSound("dv1sel");
      int c = dv1GalCur;
      do { c = (c + 1) % 8; } while (!dv1.chars[c]);
      dv1GalCur = c; dv1.cur = c;
      break;
    }
    case DV1_SELSTATS: playSound("dv1sel"); dv1SelStatsPage = (dv1SelStatsPage + 1) % 2; break;
    case DV1_SELDIGI: playSound("dv1sel"); dv1SelDigiPage = (dv1SelDigiPage + 1) % 3; break;
    case DV1_MAP: {
      bool complete = true;
      for (int i = 0; i < 7; i++) if (dv1.areas[i] != 2) complete = false;
      if (complete) { playSound("dv1sel"); dv1MapCur = (dv1MapCur + 1) % 7; }
      break;
    }
    case DV1_ALERT: dv1Go(DV1_BSTART); break;
    case DV1_BMENU: playSound("dv1sel"); dv1BMenuIdx = (dv1BMenuIdx + 1) % 4; break;
    case DV1_PUSH: dv1PushPresses++; break;
    case DV1_RESCUE:  // obj_save_char KeyPress_38: mash B during the window
      if (dv1ResCtr == 8) {
        dv1ResPress++;
        if (dv1ResPress > 6) dv1ResFilter = 1;
        if (dv1ResPress > 12) dv1ResFilter = 2;
      }
      break;
    case DV1_GAME1:  // same as A (KeyPress_38 == KeyPress_37)
    case DV1_G1DIST:
      if (dv1St == DV1_G1DIST) { if (dv1GdClosed) dv1Go(DV1_GAME1); }
      else if (!(dv1G1Cont[0] == 3 && dv1G1Cont[1] == 3)) {
        if (!dv1G1Started) { playSound("dv1sel"); dv1G1Alarm[0] = dv1G1Alarm[1] = 6; dv1G1Started = true; }
        else if (!dv1G1Stopped[0]) { dv1G1Stopped[0] = true; dv1G1Alarm[0] = 12; }
        else if (!dv1G1Stopped[1]) { dv1G1Stopped[1] = true; dv1G1Alarm[1] = 12; }
      }
      break;
    case DV1_GAME2: if (dv1G2Ctr == 16) dv1G2Press[1] = true; break;  // B = attack right
    case DV1_G2DIST: if (dv1GdClosed) { dv1G2Total = 0; dv1G2Turn = 0; dv1Go(DV1_GAME2); } break;
    case DV1_SWAP:  // obj_battle_swap KeyPress_38: cycle, skipping spent members
      if (!dv1SwapLocked) {
        playSound("dv1sel");
        for (int i = 0; i < 8; i++) {
          dv1SwapIdx = (dv1SwapIdx + 1) % 8;
          if (dv1Party[dv1SwapIdx]) break;
        }
        dv1.cur = dv1SwapIdx;
      }
      break;
    default: break;
  }
}
void dv1KeyC() {
  switch (dv1St) {
    case DV1_BOOT:
      if (dv1BootPhase == 3) {  // restart boot selection
        dv1BootPhase = 0; dv1BootAnim = 0; dv1BootTimer = 30; dv1BootShow = false;
      }
      break;
    case DV1_MENU: playSound("dv1sel"); dv1Go(DV1_WALK); break;
    case DV1_STATS: playSound("dv1sel"); dv1Go(DV1_WALK); break;
    case DV1_WALK:  // firmware extra: C blanks the LCD (touch or A/B wakes it)
      screenOff = true;
      M5.Display.setBrightness(0);
      Serial.println("DV1 screen off");
      break;
    case DV1_GALLERY: case DV1_SELSTATS: case DV1_SELDIGI: playSound("dv1sel"); dv1Go(DV1_WALK); break;
    case DV1_MAP: playSound("dv1sel"); dv1MenuIdx = 1; dv1Go(DV1_MENU); break;
    case DV1_CHANGEMAP: playSound("dv1sel"); dv1MapCur = dv1ChgArea; dv1Go(DV1_MAP); break;
    case DV1_GAME1: case DV1_G1DIST: playSound("dv1sel"); dv1MenuIdx = 2; dv1Go(DV1_MENU); break;
    case DV1_GAME2: case DV1_G2DIST: playSound("dv1sel"); dv1MenuIdx = 3; dv1Go(DV1_MENU); break;
    case DV1_ALERT:  // obj_battle KeyPress_40: 4th press flees (current_presses > 2)
      playSound("dv1enc");
      if (dv1AlertCancels > 2) {
        dv1IsHappy = false;
        dv1.distance += 500;  // GML doubles this: finish_battle sad adds 500 again
        dv1Go(DV1_DEVOLVE);
      }
      dv1AlertCancels++;
      break;
    default: break;
  }
}
void dv1Key(char key, bool hold = false) {
  if (hold) return;
  if (key != 'A' && key != 'B' && key != 'C') return;
  Serial.printf("DV1 key %c in=%s\n", key, dv1StateNames[(int)dv1St]);  // input trace
  if (key == 'A') dv1KeyA();
  else if (key == 'B') dv1KeyB();
  else dv1KeyC();
}
void dv1TapStep() {  // centre LCD tap: one step, or one push in the mash window
  lastInput = millis();
  if (dv1St == DV1_WALK) dv1StepAdd();
  else if (dv1St == DV1_PUSH) dv1PushPresses++;
  else if (dv1St == DV1_READYGO) dv1EnergyAdd();
}

// ---- rendering ----
void dv1FrameBG(const char* hint) {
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
void dv1DrawMapCovers() {
  for (int i = 0; i < 7; i++) {
    bool current = (i == (dv1St == DV1_MAP ? dv1MapCur : dv1.area));
    if (current && dv1MapBlink) dv1Spr("spr_map_cover", dv1MapPos[i][0], dv1MapPos[i][1], 1);
    else if (dv1.areas[i] == 2) dv1Spr("spr_map_cover", dv1MapPos[i][0], dv1MapPos[i][1], 1);
  }
}
void dv1Render() {
  static char hintBuf[48];
  const char* hint = "A:OK B:NEXT C:BACK";
  if (dv1St == DV1_WALK) hint = "TAP: STEP  B: MENU  C: SLEEP";
  else if (dv1St == DV1_ALERT) hint = "A/B: FIGHT   C x4: RUN";
  else if (dv1St == DV1_BMENU) hint = "B: NEXT   A: SELECT";
  else if (dv1St == DV1_PUSH) { snprintf(hintBuf, sizeof(hintBuf), "B/TAP: PUSH x%d", dv1PushPresses); hint = hintBuf; }
  else if (dv1St == DV1_READYGO) { snprintf(hintBuf, sizeof(hintBuf), "SHAKE / TAP: ENERGY %d", dv1Energy); hint = hintBuf; }
  else if (dv1St == DV1_SWAP) hint = dv1SwapLocked ? "SWAPPING..." : "B: NEXT   A: CONFIRM";
  else if (dv1St == DV1_RESCUE) { snprintf(hintBuf, sizeof(hintBuf), "MASH B! %d", dv1ResPress); hint = hintBuf; }
  else if (dv1St == DV1_GAME1) hint = dv1G1Started ? "A/B: STOP REEL" : "A/B: START";
  else if (dv1St == DV1_GAME2) hint = dv1G2Ctr == 16 ? "A: LEFT  B: RIGHT" : "WATCH THE CARDS";
  else if (dv1St == DV1_G1DIST || dv1St == DV1_G2DIST) hint = "A/B: AGAIN   C: MENU";
  else if (dv1St == DV1_STATS && dv1StatsPage == 3) {
    snprintf(hintBuf, sizeof(hintBuf), "WIN %ld  BATTLES %ld  RATE %ld%%",
      (long)dv1.wins, (long)dv1.battle, (long)(dv1.battle > 0 ? dv1.wins * 100 / dv1.battle : 0));
    hint = hintBuf;
  }
  else if (dv1St == DV1_STATS) hint = "A: NEXT PAGE   B: MENU   C: BACK";
  dv1FrameBG(hint);
  switch (dv1St) {
    case DV1_BOOT: {
      const Dv1Partner& p = dv1Partners[dv1.cur];
      if (dv1BootPhase == 0) dv1Spr("spr_start", 0, 0, dv1BootAnim);
      else if (dv1BootPhase == 1) dv1Spr("spr_start_pop", 0, 0, dv1BootAnim);
      else if (dv1BootPhase == 2) { if (dv1BootShow) dv1Pose(dv1.cur, 0, 8, 1, false); }
      else if (dv1BootPhase == 3) { dv1Spr("spr_status_digivice_v1", 0, 0, 0); dv1Pose(dv1BootSel, 0, 8, 0, 0); }
      else if (dv1BootPhase == 4) { if (dv1BootShow) dv1Pose(dv1.cur, 0, 8, 0, 0); }
      else if (dv1BootPhase == 5) dv1Pose(dv1.cur, 0, dv1BootPosX, 0, 0);
      else if (dv1BootPhase >= 6) {
        if (dv1BootShow) dv1Pose(dv1.cur, 0, 8, 0, 0);
        else { dv1Pose(dv1.cur, 4, 8, 0, 0); dv1Spr("spr_happy", 24, 0, 0); }
      }
      break;
    }
    case DV1_WALK:  // obj_char Draw: happy/sad/defeat poses blink against the normal pose
      if (dv1WalkHappy) {
        if (dv1WalkAnim) dv1Pose(dv1.cur, 0, 8, 0, dv1Idle());
        else { dv1Pose(dv1.cur, 4, 8, 0, 0); dv1Spr("spr_happy", 24, 0, 0); }
      } else if (dv1WalkSad) {
        if (dv1WalkAnim) dv1Pose(dv1.cur, 0, 8, 0, dv1Idle());
        else dv1Pose(dv1.cur, 3, 8, 0, 0);
      } else if (dv1.defeat) {
        dv1Pose(dv1.cur, 3, 8, 0, dv1Idle());
        if (dv1WalkAnim) dv1Spr("spr_defeat", 24, 0, 0);
      } else if (dv1StepAnim > 0) {
        dv1Pose(dv1.cur, 2, 8, 0, dv1Anim2());
      } else {
        dv1Pose(dv1.cur, 0, 8, 0, dv1Idle());
      }
      break;
    case DV1_MENU: dv1Spr("spr_menu_digivice_v1", 0, 0, dv1MenuIdx); break;
    case DV1_STATS:
      // spr_status_menu_digivice_v1 only has DISTANCE / STEPS / D-POWER labels
      // (GML page 3 wrapped back onto DISTANCE). Page 3 uses the firmware-authored
      // spr_stats_win label instead: WIN / BTL / RAT rows over the 4x5 digits.
      if (dv1StatsPage < 3) dv1Spr("spr_status_menu_digivice_v1", 0, 0, dv1StatsPage);
      if (dv1StatsPage == 0) dv1Num(dv1.distance, 25, 8);
      else if (dv1StatsPage == 1) dv1Num(dv1.steps, 25, 8);
      else if (dv1StatsPage == 2) dv1Num(dv1.dpower, 21, 8);
      else {
        dv1Spr("spr_stats_win", 0, 0, 0);
        dv1Num(dv1.wins, 27, 0);
        dv1Num(dv1.battle, 27, 8);
      }
      break;
    case DV1_GALLERY: dv1Spr("spr_status_digivice_v1", 0, 0, 0); dv1Pose(dv1GalCur, 0, 8, 0, dv1Idle()); break;
    case DV1_SELSTATS: dv1Spr("spr_menu_stats_digivice_v1", 0, 0, dv1SelStatsPage); break;  // no partner sprite here
    case DV1_SELDIGI: {
      const Dv1Partner& p = dv1Partners[dv1.cur];
      int lvl = dv1SelDigiPage;
      uint8_t val = dv1SelStatsPage == 0 ? p.hp[lvl] : (uint8_t)(p.atk[lvl] + (dv1AreaBonus(dv1.cur, dv1.area) ? 1 : 0));
      dv1Spr("spr_hp_bar_digivice_v1", 0, 0, val);
      dv1Spr(p.evo[lvl], 8, 0, 0);  // GML: always x + 8, even for the 24-wide forms
      break;
    }
    case DV1_MAP:
      dv1Spr("spr_map__digivice_v1", 0, 0, 0);
      dv1DrawMapCovers();
      break;
    case DV1_CHANGEMAP:
      dv1Spr("spr_menu_stats", 0, 0, 0);
      dv1Num(dv1ChgDist, 25, 8);
      break;
    case DV1_SWAPMAP:
      dv1Spr("spr_map__digivice_v1", 0, 0, 0);
      if (dv1SwapAnim == 0) { if ((dv1StFrame / 30) % 2 == 0) dv1MapBlink = true; else dv1MapBlink = false; }
      else dv1MapBlink = false;
      dv1DrawMapCovers();
      break;
    case DV1_SOON: centerText("STAGE 4", 5); centerText("COMING", 10); break;
    case DV1_RESCUE: {  // obj_save_char Draw
      if (dv1ResCtr == 1) dv1Spr("spr_evo_filter", 0, 0, 0);
      else if (dv1ResCtr >= 1) {
        if (dv1ResShow) dv1Pose(dv1ResChar, 0, 8, 0, 0);
        if (dv1ResCtr >= 17 && dv1ResCtr < 20 && !dv1ResShow) dv1Pose(dv1ResChar, 4, 8, 0, 0);
        dv1Spr("spr_evo_filter_digivice_v1", 0, 0, dv1ResFilter);
      }
      break;
    }
    case DV1_GAME1: {  // obj_game Draw: two reels
      dv1Spr(dv1G1Sprites[dv1G1Roll[0]], 0, 0, dv1G1Anim ? 1 : 0);
      dv1Spr(dv1G1Sprites[dv1G1Roll[1]], 16, 0, dv1G1Anim ? 1 : 0);
      break;
    }
    case DV1_G1DIST:
    case DV1_G2DIST:  // obj_game[_2]_distance Draw
      dv1Spr("spr_menu_stats_d3_v1", 0, 0, 0);
      dv1Num(dv1.distance, 25, 8);
      break;
    case DV1_GAME2: {  // obj_game_2 Draw
      if (dv1G2Ctr < 16) {
        dv1Spr("spr_card_digivice_v1", 0, 0, dv1G2Ctr);
        dv1Spr("spr_card_digivice_v1", 16, 0, dv1G2Ctr);
      } else if (dv1G2Ctr == 16) {
        dv1Spr(dv1G2Sprites[dv1G2Roll[0]], 0, 0, dv1G2Anim ? 1 : 0);
        dv1Spr(dv1G2Sprites[dv1G2Roll[1]], 16, 0, dv1G2Anim ? 1 : 0);
      } else {
        for (int r = 0; r < 2; r++) {
          int x = r * 16, idx = dv1G2Roll[r];
          bool enemy = idx >= 8;
          if (enemy && dv1G2Press[r]) dv1Spr("spr_attack_d3_v1_small", x, 0, dv1G2Anim ? 1 : 0);
          else if (!enemy && dv1G2Press[r]) dv1Pose(idx, 3, x, 0, 0);              // hit a friend
          else if (enemy) dv1Spr(dv1G2Sprites[idx], x, 0, dv1G2Anim ? 1 : 0);      // missed
          else dv1Pose(idx, dv1G2Anim ? 0 : 4, x, 0, 0);                           // spared a friend
        }
      }
      break;
    }
    case DV1_ENDING:  // obj_finish Draw: partner parade, then the end card
      if (dv1EndPos > -141) {
        for (int i = 0; i < 8; i++) {
          int id = (i == 0) ? dv1.cur : (i <= dv1.cur ? i - 1 : i);  // leader first, then the rest
          dv1Pose(id, 2, dv1EndPos + i * 16, 0, dv1EndAnim ? 1 : 0);
        }
      } else dv1Spr("spr_end_digivice_v1", 0, 0, dv1EndAnim ? 1 : 0);
      break;
    case DV1_ALERT:  // obj_battle Draw: alert blink + partner attack pose
      if (dv1AlertAnim2) dv1Spr("spr_battle_alert_digivice_v1", 0, 0, 0);
      dv1Pose(dv1.cur, 5, 8, 0, dv1AlertAnim ? 1 : 0);
      break;
    case DV1_BSTART: {  // obj_battle_start Draw: enemy blink / boss slide-in
      const char* en = dv1Enemies[dv1EnemyId];
      if (dv1BsAnim) { if (dv1Boss) dv1Spr(en, dv1BsX, dv1BsY, dv1BsImg); else dv1Spr(en, 8, 0, dv1BsImg); }
      break;
    }
    case DV1_BMENU: dv1Spr("spr_battle_menu_digivice_v1", 0, 0, dv1BMenuIdx); break;
    case DV1_PUSH:  // obj_battle_push draws its own 2-frame sprite at image_speed 1
      dv1Spr("spr_battle_push_digivice_v1", 0, 0, dv1Frames & 1);
      break;
    case DV1_MATK:
    case DV1_EATK: {  // obj_mine_attack / obj_enemy_attack Draw, x,y = (0,0), turno pages
      bool mine = dv1St == DV1_MATK;
      const char* en = dv1Enemies[dv1EnemyId];
      const char* evo = dv1Partners[dv1.cur].evo[dv1CurEvo];
      int meX = dv1CurEvo ? 8 : 16;  // 16-wide pose at 16, 24-wide evo at 8
      int t = dv1AtkTurno, px = dv1AtkPosX, fr = dv1AtkAnim ? 1 : 0;
      if (t == 0) {  // attacker only
        if (mine) { if (dv1CurEvo) dv1Spr(evo, 8, 0, 0); else dv1Pose(dv1.cur, 5, 16, 0, fr); }
        else dv1Spr(en, 0, 0, fr);
      } else if (t <= 17) {  // first volley leaves the attacker
        if (mine) {
          // GML uses the animated frame here for evolved forms (2-frame flip)
          if (dv1CurEvo) { dv1Spr(evo, 8, 0, fr); dv1Spr("spr_attack_digivice_v1", px, 0); dv1Spr("spr_attack_digivice_v1", px, 8); }
          else { dv1Pose(dv1.cur, 5, 16, 0, fr); dv1Spr("spr_attack_digivice_v1", 8 + px, 0); }
        } else {
          dv1Spr(en, 0, 0, fr);
          if (dv1Boss) { dv1Spr("spr_attack_digivice_v1", 32 - px, 0, 0, true); dv1Spr("spr_attack_digivice_v1", 32 - px, 8, 0, true); }
          else dv1Spr("spr_attack_digivice_v1", 24 - px, 0, 0, true);
        }
      } else if (t <= 34) {  // defender appears, second volley crosses the screen
        if (mine) {
          dv1Spr(en, 0, 0, 0);
          dv1Spr("spr_attack_digivice_v1", 32 + px, 0);
          if (dv1CurEvo) dv1Spr("spr_attack_digivice_v1", 32 + px, 8);
        } else {
          if (dv1CurEvo) dv1Spr(evo, 8, 0, 0); else dv1Pose(dv1.cur, 0, 16, 0, 0);
          dv1Spr("spr_attack_digivice_v1", px, 0, 0, true);
          if (dv1Boss) dv1Spr("spr_attack_digivice_v1", px, 8, 0, true);
        }
      } else if (t <= 45) {  // impact flash
        if (mine) dv1Spr(dv1Boss ? "spr_attack_d3_v1" : "spr_attack_d3_v1_small", 0, 0, fr);
        else if (dv1CurEvo) dv1Spr("spr_attack_d3_v1", 8, 0, fr);
        else dv1Spr("spr_attack_d3_v1_small", 16, 0, fr);
      } else {  // hp bar page
        if (mine) { dv1Spr("spr_hp_bar_digivice_v1", 0, 0, dv1EnemyHp); dv1Spr(en, 4, 0, 0); }
        else {
          dv1Spr("spr_hp_bar_digivice_v1", 0, 0, dv1MineHp);
          if (dv1CurEvo) dv1Spr(evo, 8, 0, 0); else dv1Pose(dv1.cur, 0, 16, 0, 0);
        }
      }
      break;
    }
    case DV1_DEVOLVE: {  // obj_finish_devolve Draw
      const Dv1Partner& p = dv1Partners[dv1.cur];
      dv1Spr(p.evo[dv1DevSel], dv1DevSel == 0 ? 8 : 4, 0, 0);
      if (dv1DevFilter) dv1Spr("spr_evo_filter", 0, 0, 0);
      break;
    }
    case DV1_READYGO: {  // obj_ready_go draw_self (image_index 0 -> 1) + energy meter
      dv1Spr("spr_ready_go_d3_v1", 0, 0, dv1ReadyImg);
      int cells = (dv1Energy * 8 + 9) / 10;  // 8-cell charge meter in the sprite's free rows
      for (int i = 0; i < cells && i < 8; i++) {
        pixel(4 + i * 3, 10, ink); pixel(5 + i * 3, 10, ink);
        pixel(4 + i * 3, 11, ink); pixel(5 + i * 3, 11, ink);
      }
      break;
    }
    case DV1_EVO: {  // obj_evo Draw: current_menu pages
      const Dv1Partner& p = dv1Partners[dv1.cur];
      const Dv1Sprite* cs = dv1Find(p.evo[dv1CurEvo]);
      int w = (cs && cs->w > 16) ? 4 : 8;  // 24-wide forms sit at x+4
      int t = dv1EvoMenu;
      const char* nxt = p.evo[dv1CurEvo < 2 ? dv1CurEvo + 1 : 2];
      if (t < 11) dv1Spr("spr_evo_digivice_v1", 0, 0, t);
      else if (t < 16) { if (!dv1EvoAnim) dv1Spr(p.evo[dv1CurEvo], w, 0, 0); }
      else if (t < 18) { dv1Spr(p.evo[dv1CurEvo], w, 0, 0); dv1Spr("spr_evo_filter", 0, 0, 0); }
      else if (t == 19 || t == 21 || t == 23) { dv1Spr(p.evo[dv1CurEvo], w, 0, 0); dv1Spr("spr_evo_filter", 0, 0, 0); }
      else if (t == 18 || t == 20 || t == 22 || t == 24) {
        if (dv1EvoOk) dv1Spr(nxt, 4, -8, 0); else dv1Spr(p.evo[dv1CurEvo], w, 0, 0);
        dv1Spr("spr_evo_filter", 0, 0, 0);
      } else {  // >= 25: new form slides down
        if (dv1EvoOk) dv1Spr(nxt, 4, -8 + dv1EvoPosY, 0); else dv1Spr(p.evo[dv1CurEvo], w, 0, 0);
      }
      break;
    }
    case DV1_SWAP:  // obj_battle_swap Draw: menu bg until A, then only the blinking pose
      if (!dv1SwapLocked) dv1Spr("spr_status_attack_defense_v1", 0, 0, 0);
      if (dv1SwapBlink && dv1Party[dv1SwapIdx]) dv1Pose(dv1SwapIdx, 5, 8, 0, dv1SwapSprite);
      break;
    case DV1_FINISH:  // obj_finish_battle Draw: walk-off at y=0 from pos_x
      dv1Pose(dv1.cur, 0, dv1FinX, 0, 0);
      break;
  }
  canvas.pushSprite(0, 0);
}

// ---- serial commands: dv1 step N|state|reset|cheat|autorun|sens|battle|save ----
void dv1Command(String s) {
  s.trim();
  if (s == "state") {
    Serial.printf("DV1 {\"char\":%d,\"distance\":%ld,\"steps\":%ld,\"dpower\":%ld,\"wins\":%ld,\"battles\":%ld,\"area\":%d,\"areas\":[%d,%d,%d,%d,%d,%d,%d],\"start\":%s,\"state\":%d,\"st\":\"%s\",\"enemy\":%d,\"boss\":%s,\"mineHp\":%d,\"enemyHp\":%d,\"turn\":%d,\"pushes\":%d,\"frames\":%lu,\"happy\":%d,\"sad\":%d,\"defeat\":%d,\"afterT\":%d,\"evo\":%d,\"turno\":%d,\"atkAlarm\":%d,\"screenOff\":%d,\"timeout\":%d}\n",
      dv1.cur, (long)dv1.distance, (long)dv1.steps, (long)dv1.dpower, (long)dv1.wins, (long)dv1.battle,
      dv1.area, dv1.areas[0], dv1.areas[1], dv1.areas[2], dv1.areas[3], dv1.areas[4], dv1.areas[5], dv1.areas[6],
      dv1.start ? "true" : "false", (int)dv1St, dv1StateNames[(int)dv1St], (int)dv1EnemyId, dv1Boss ? "true" : "false",
      dv1MineHp, dv1EnemyHp, dv1CurTurn, dv1PushPresses, (unsigned long)dv1Frames,
      dv1WalkHappy ? 1 : 0, dv1WalkSad ? 1 : 0, dv1.defeat ? 1 : 0, dv1AfterT,
      dv1CurEvo, dv1AtkTurno, dv1AtkAlarm, screenOff ? 1 : 0, screenTimeout);
  } else if (s == "battle" || s.startsWith("battle ")) {  // jump straight into a fight (qa)
    int id = s.length() > 7 ? s.substring(7).toInt() : -1;
    dv1QaEnemy = (id >= 0 && id < 19) ? id : -1;
    dv1.battleStart = true;
    dv1Go(DV1_ALERT);
    Serial.printf("DV1 battle qa=%d (A -> start)\n", dv1QaEnemy);
  } else if (s.startsWith("adv ")) {  // advance N frames while paused (QA screenshots)
    long n = s.substring(4).toInt();
    if (n < 0) n = 0; if (n > 100000) n = 100000;
    for (long i = 0; i < n; i++) dv1Frame();
    Serial.printf("DV1 adv=%ld frame=%lu state=%s\n", n, (unsigned long)dv1Frames, dv1StateNames[(int)dv1St]);
  } else if (s.startsWith("timeout")) {  // shared AUTO OFF setting: 0 never / 1 30s / 2 1m / 3 5m
    int v = s.length() > 8 ? s.substring(8).toInt() : screenTimeout;
    screenTimeout = std::max(0, std::min(3, v));
    Preferences p; p.begin("digipocket", false); p.putInt("timeout", screenTimeout); p.end();
    const char* names[] = {"NEVER", "30SEC", "1MIN", "5MIN"};
    Serial.printf("DV1 auto off=%s\n", names[screenTimeout]);
  } else if (s == "sleep" || s == "wake") {  // QA: screen power
    screenOff = (s == "sleep");
    M5.Display.setBrightness(screenOff ? 0 : (brightness + 1) * 63);
    lastInput = millis();
    Serial.printf("DV1 screen %s\n", screenOff ? "off" : "on");
  } else if (s == "pause") {
    dv1Pause = true;
    Serial.printf("DV1 pause=1 state=%s\n", dv1StateNames[(int)dv1St]);
  } else if (s == "run") {
    dv1Pause = false;
    Serial.printf("DV1 pause=0 state=%s\n", dv1StateNames[(int)dv1St]);
  } else if (s.startsWith("tap")) {  // serial equivalent of a centre-LCD tap
    long n = s.length() > 4 ? s.substring(4).toInt() : 1;
    if (n < 1) n = 1; if (n > 500) n = 500;
    for (long i = 0; i < n; i++) dv1TapStep();
    Serial.printf("DV1 tap=%ld steps=%ld energy=%d pushes=%d\n", n, (long)dv1.steps, dv1Energy, dv1PushPresses);
  } else if (s.startsWith("energy")) {  // QA: force the READY_GO energy meter
    dv1Energy = s.length() > 7 ? s.substring(7).toInt() : 10;
    Serial.printf("DV1 energy=%d\n", dv1Energy);
  } else if (s.startsWith("step")) {
    long n = s.length() > 4 ? s.substring(5).toInt() : 1;
    if (n < 1) n = 1; if (n > 100000) n = 100000;
    for (long i = 0; i < n; i++) dv1StepAdd();
    dv1SaveNow();
    Serial.printf("DV1 steps=%ld distance=%ld dpower=%ld\n", (long)dv1.steps, (long)dv1.distance, (long)dv1.dpower);
  } else if (s == "reset") {
    Preferences p; p.begin("dv1-save", false); p.clear(); p.end();
    dv1Defaults(); dv1LastSave = dv1;
    dv1Pause = false; dv1.battleStart = false;
    dv1St = DV1_BOOT; dv1BootPhase = 0; dv1BootAnim = 0; dv1BootTimer = 30; dv1BootShow = false;
    Serial.println("DV1 reset");
  } else if (s == "cheat") {  // GML debug key Q parity
    dv1.distance = 0; dv1.dpower = 99;
    for (int i = 0; i < 8; i++) dv1.chars[i] = true;
    Serial.println("DV1 cheat applied");
  } else if (s == "autorun") { dv1Autorun = !dv1Autorun; dv1AutoT = dv1Frames; Serial.printf("DV1 autorun=%s\n", dv1Autorun ? "on" : "off"); }
  else if (s.startsWith("sens")) {  // shake threshold in G (default 0.5, GML parity)
    float v = s.length() > 4 ? s.substring(5).toFloat() : 0.5f;
    if (v < 0.1f) v = 0.1f; if (v > 2.0f) v = 2.0f;
    dv1Sens = v;
    Preferences p; p.begin("digipocket", false); p.putFloat("dv1sens", v); p.end();
    Serial.printf("DV1 sens=%.2f\n", v);
  }
  else if (s.startsWith("anim")) {  // pose flip rate: dv1 anim <idleFrames> [stepFrames]
    String rest = s.length() > 5 ? s.substring(5) : String("");
    rest.trim();
    if (rest.length()) {
      int sp = rest.indexOf(' ');
      int a = rest.toInt();
      int b = sp > 0 ? rest.substring(sp + 1).toInt() : 0;
      if (a >= 1 && a <= 240) dv1IdleDiv = a;
      if (b >= 1 && b <= 240) dv1StepDiv = b;
      Preferences p; p.begin("digipocket", false);
      p.putInt("dv1idle", dv1IdleDiv); p.putInt("dv1step", dv1StepDiv); p.end();
    }
    Serial.printf("DV1 anim idle=%df (%.1fHz) step=%df (%.1fHz)\n",
      dv1IdleDiv, 60.0f / dv1IdleDiv, dv1StepDiv, 60.0f / dv1StepDiv);
  }
  else if (s == "restore") {  // QA: recover a save polluted by testing
    dv1.battleStart = false; dv1.defeat = false;
    if (dv1.dpower > 2) dv1.dpower = 2;
    dv1.distance = 500;  // short runway back to the boss
    for (int i = 0; i < 8; i++) dv1.chars[i] = (i == dv1.cur);
    dv1SaveNow();
    Serial.println("DV1 restored: boss runway 500, dpower<=2, party = current only");
  } else if (s == "save") { dv1SaveNow(); Serial.println("DV1 saved"); }
  else Serial.println("DV1 usage: step N|state|reset|cheat|autorun|sens X|anim I [S]|battle [id]|pause|run|adv N|tap N|energy N|sleep|wake|save");
}
void dv1Init() {
  dv1Load();
  Preferences p;
  if (p.begin("digipocket", true)) {
    dv1Sens = p.getFloat("dv1sens", 0.5f);
    dv1IdleDiv = p.getInt("dv1idle", dv1IdleDiv);
    dv1StepDiv = p.getInt("dv1step", dv1StepDiv);
    p.end();
  }
  dv1ImuOk = M5.Imu.begin();
  dv1St = dv1.start ? DV1_BOOT : DV1_WALK;
  if (dv1St == DV1_BOOT) { dv1BootPhase = 0; dv1BootTimer = 30; } else dv1Go(DV1_WALK);
  Serial.printf("DV1 init imu=%s sens=%.2f anim=%d/%d\n", dv1ImuOk ? "ok" : "missing", dv1Sens, dv1IdleDiv, dv1StepDiv);
}
bool dv1IdleOk() {   // walk/menus only: battle, evo, games and cutscenes veto the blank
  switch (dv1St) {
    case DV1_WALK: case DV1_MENU: case DV1_STATS: case DV1_GALLERY:
    case DV1_SELSTATS: case DV1_SELDIGI: case DV1_MAP: case DV1_CHANGEMAP:
      return true;
    default:
      return false;
  }
}
const bool dv1Registered = (appInitHook = dv1Init, appSaveHook = dv1SaveNow, appIdleOk = dv1IdleOk, true);
