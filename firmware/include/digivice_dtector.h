// Digivice D-Tector v2 (EU) for CoreS3.
// Stage 1: app slot 4, static tables (141-entry digimon_database extracted
// mechanically from GML, char stats, area distances, spirit-stat overlay),
// NVS save, 30x32 PORTRAIT LCD stage (unlike the 32x16 landscape of the
// other three devices), shell renderer and the boot menu0 scan scroll.
// Boot chain / walk / menus arrive in Stage 2; battle chain Stage 3;
// events, minigames and endings Stage 4. Logic runs at 60 Hz.
#pragma once
#include "dt_sprites.h"
#include "dt_database.h"

// ---- runtime stat mirror (obj_main Create applies fun_calculate_spirit_stats) ----
// db entries 100..111 + 131..138 are spirit forms whose stats are
// char_stats[c] + X (absolute overwrite, never the shipped db values).
struct DtSpiritOv { uint8_t db, ch, hp, en, cr, ab; };
const DtSpiritOv dtSpiritOv[20] = {
  {100,0,75,40,25,30},{101,0,120,35,50,40},   // takuya H/B
  {102,1,75,25,30,45},{103,1,120,50,50,25},   // koji
  {104,2,80,25,50,20},{105,2,120,40,60,25},   // jp
  {131,2,100,25,20,50},{132,2,150,25,60,50},  // jp boss copies
  {106,3,70,25,20,50},{107,3,110,40,35,60},   // zoe
  {137,3,90,60,20,25},{138,3,120,25,80,30},   // zoe boss copies
  {108,4,70,30,30,30},{109,4,130,40,50,35},   // tommy
  {133,4,80,35,35,35},{134,4,120,55,20,55},   // tommy boss copies
  {110,5,75,45,30,25},{111,5,120,25,50,50},   // koichi
  {135,5,50,50,20,40},{136,5,70,25,70,60},    // koichi boss copies
};
// ids the max(.,1) floor applies to (GML spirits list; note 112..119 get the
// floor too even though the overlay above never writes them)
const uint8_t dtFloorIds[20] = {100,101,102,103,104,105,112,113,106,107,118,119,108,109,114,115,116,117,110,111};
uint16_t dtHp[141]; uint8_t dtEn[141], dtCr[141], dtAb[141];
void dtBuildStats();   // defined after DtSave dt (overlay reads live char_stats)
// NOTE: returns a shared static buffer — copy the result when holding two at once.
const char* dtDbSpr(int i) { static char buf[40]; DtDb e; memcpy_P(&e, &dtDb[i], sizeof(e)); strncpy(buf, e.spr, sizeof(buf) - 1); buf[sizeof(buf) - 1] = 0; return buf; }
DtType dtDbType(int i) { DtType t; memcpy_P(&t, &dtDb[i].type, sizeof(t)); return t; }
int8_t dtDbEvo(int i) { int8_t v; memcpy_P(&v, &dtDb[i].evo, sizeof(v)); return v; }

// char poses (char_database): base/walk/defeat/happy/attack/spirit 24x24 at (3,4)
const char* const dtCharPose[6][6] = {
  {"spr_takuya","spr_takuya_step","spr_takuya_defeat","spr_takuya_happy","spr_takuya_attack","spr_takuya_spirit"},
  {"spr_koji","spr_koji_step","spr_koji_defeat","spr_koji_happy","spr_koji_attack","spr_koji_spirit"},
  {"spr_jp","spr_jp_step","spr_jp_defeat","spr_jp_happy","spr_jp_attack","spr_jp_spirit"},
  {"spr_zoe","spr_zoe_step","spr_zoe_defeat","spr_zoe_happy","spr_zoe_attack","spr_zoe_spirit"},
  {"spr_tommy","spr_tommy_step","spr_tommy_defeat","spr_tommy_happy","spr_tommy_attack","spr_tommy_spirit"},
  {"spr_koichi","spr_koichi_step","spr_koichi_defeat","spr_koichi_happy","spr_koichi_attack","spr_koichi_spirit"},
};
// char -> human spirit db id / spirit slot (start_animation mapping)
const uint8_t dtCharSpirit[6] = {0, 2, 4, 6, 8, 10};
const uint8_t dtCharSpiritDb[6] = {100, 102, 104, 106, 108, 110};

// ---- persistent state ----
struct DtSave {
  uint8_t version;
  int32_t distance, steps, dpower, battles, wins;
  uint8_t cur;            // current_char 0..5
  uint8_t level;
  uint8_t nextUp, nextDown;
  int16_t docks[4];       // dock digimon db ids (-1 empty); dock0 default 32 (ids run to 140 > int8_t)
  bool newGame;
  uint8_t area;           // current_area 0..12
  bool areaStatus[13];    // area_status (true = cleared per GML naming)
  bool defeat, battleStart, eventStart, lastWasBattle, finishBattleEvent, lastBossUnlocked;
  bool spiritsObtained[12], spiritsUnlocked[12];
  bool charUnlocked[6], charParty[6];
  bool dbUnlocked[141];
  char name[6][6];        // char_stats[c].name (player-entered, 5 chars + NUL)
  uint16_t cs[6][4];      // char_stats hp/spirit/stamina/skill (level up/down)
  bool start;             // config.start_game (true until first boot completes)
};
DtSave dt;
DtSave dtLastSave; bool dtHaveSave = false;
bool dtPaused = false;
uint32_t dtFrames = 0;

void dtDefaults() {
  dt = DtSave{};
  dt.version = 2;              // v2: docks widened to int16_t
  dt.start = true;
  dt.distance = 6000;           // spec 1: game_progress.distance (area0)
  dt.dpower = 99;
  dt.cur = 0; dt.level = 1; dt.nextUp = 5; dt.nextDown = 5;
  dt.docks[0] = 32; dt.docks[1] = dt.docks[2] = dt.docks[3] = -1;  // numemon
  for (int i = 0; i < 5; i++) { dt.charUnlocked[i] = true; dt.charParty[i] = true; }
  for (int c = 0; c < 6; c++)
    for (int s = 0; s < 4; s++) dt.cs[c][s] = dtCharStats[c][s];
}
bool dtSaveValid(const DtSave& v) {
  if (v.version != 2 || v.cur > 5 || v.area > 12 || v.level < 1 || v.level > 99) return false;
  if (v.distance < 0 || v.distance > 9999999 || v.steps < 0 || v.steps > 9999999) return false;
  if (v.dpower < 0 || v.dpower > 99) return false;
  for (int i = 0; i < 4; i++) if (v.docks[i] < -1 || v.docks[i] > 140) return false;
  return true;
}
void dtLoad() {
  dtDefaults();
  Preferences p;
  if (p.begin("dt-save", true)) {
    DtSave v{};
    size_t n = p.getBytesLength("v2");
    if (n == sizeof(v)) {
      p.getBytes("v2", &v, sizeof(v));
      bool statsOk = true;
      for (int c = 0; c < 6; c++)
        for (int s = 0; s < 4; s++) if (v.cs[c][s] < 1 || v.cs[c][s] > 240) statsOk = false;
      if (dtSaveValid(v) && statsOk) dt = v;
    }
    p.end();
  }
  dtLastSave = dt; dtHaveSave = true;
  dtBuildStats();
}
void dtSaveNow() {
  if (!dtHaveSave || !memcmp(&dt, &dtLastSave, sizeof(dt))) return;
  Preferences p;
  if (p.begin("dt-save", false)) { p.putBytes("v2", &dt, sizeof(dt)); p.end(); }
  dtLastSave = dt;
}
void dtBuildStats() {   // spirit forms take their stats from live char_stats
  for (int i = 0; i < 141; i++) {
    DtDb e; memcpy_P(&e, &dtDb[i], sizeof(e));
    dtHp[i] = e.hp; dtEn[i] = e.en; dtCr[i] = e.cr; dtAb[i] = e.ab;
  }
  for (const auto& o : dtSpiritOv) {
    dtHp[o.db] = dt.cs[o.ch][0] + o.hp;
    dtEn[o.db] = dt.cs[o.ch][1] + o.en;
    dtCr[o.db] = dt.cs[o.ch][2] + o.cr;
    dtAb[o.db] = dt.cs[o.ch][3] + o.ab;
  }
  for (uint8_t id : dtFloorIds) {
    if (dtHp[id] < 1) dtHp[id] = 1;
    if (dtEn[id] < 1) dtEn[id] = 1;
    if (dtCr[id] < 1) dtCr[id] = 1;
    if (dtAb[id] < 1) dtAb[id] = 1;
  }
}

// ---- runtime state machine ----
enum DtState {
  DT_BOOT,      // obj_start_dtector current_menu 0..7 (sub-states below)
  DT_TEXT, DT_TEXTOK, DT_STARTANIM,
  DT_WALK,      // obj_char_dtector
  DT_MENU,      // obj_main_menu (3 items: status / database+extra / connect cut)
  DT_STATS, DT_DBVIEW, DT_DBSTATS, DT_DOCKS,
  DT_STATUS, DT_STATUSV, DT_SPIRITS, DT_MAP, DT_CHANGEMAP, DT_MAP5,
  DT_MENUEXTRA, DT_MENUINFO, DT_DELETE, DT_DEPORT, DT_POSITION,
  DT_EVENT, DT_DIGISTORM, DT_DSTORMREC, DT_TV, DT_TVCATCH,
  DT_MENUGAME, DT_START1, DT_USE1, DT_ATTACK1, DT_HIT1, DT_MISS1, DT_FAIL1,
  DT_GAME2, DT_GAME2PTS, DT_CAMP, DT_BONUS, DT_ENDEKO, DT_ENDELUC, DT_ENDTRAIN,
  DT_SHOWSPIRITS, DT_DB, DT_CHANGE,
  // stage 3 battle chain
  DT_BATTLE, DT_BSTART, DT_MBATTLE, DT_SCAN, DT_CCALL, DT_CDIGI, DT_MCALL,
  DT_MATTACK, DT_ATTACK, DT_COLLISION, DT_HIT, DT_SREADY, DT_CHECKD, DT_CLVL,
  DT_EVO, DT_EVOEN, DT_SPCHECK, DT_SPSEL, DT_SPIRITX, DT_MSPIRIT, DT_SPOFF,
  DT_POWCUT, DT_AEVO, DT_DPOWER, DT_CATCH, DT_BCATCH, DT_RSPIRIT, DT_LSPIRIT,
  DT_SOON,      // placeholder for stage 4 chains
};
DtState dtSt = DT_BOOT;
const char* const dtStateNames[] = {"BOOT","TEXT","TEXTOK","STARTANIM","WALK","MENU",
  "STATS","DBVIEW","DBSTATS","DOCKS","STATUS","STATUSV","SPIRITS","MAP","CHANGEMAP","MAP5",
  "MENUEXTRA","MENUINFO","DELETE","DEPORT","POSITION",
  "EVENT","DIGISTORM","DSTORMREC","TV","TVCATCH",
  "MENUGAME","START1","USE1","ATTACK1","HIT1","MISS1","FAIL1",
  "GAME2","GAME2PTS","CAMP","BONUS","ENDEKO","ENDELUC","ENDTRAIN",
  "SHOWSPIRITS","DB","CHANGE",
  "BATTLE","BSTART","MBATTLE","SCAN","CCALL","CDIGI","MCALL","MATTACK","ATTACK","COLLISION",
  "HIT","SREADY","CHECKD","CLVL","EVO","EVOEN","SPCHECK","SPSEL","SPIRITX","MSPIRIT",
  "SPOFF","POWCUT","AEVO","DPOWER","CATCH","BCATCH","RSPIRIT","LSPIRIT","SOON"};
int dtStFrame = 0;
int dtBootMenu = 0;      // obj_start current_menu 0..7
int dtBootCounter = 0;   // per-menu tick counter
bool dtMuted = false;

void dtGo(DtState s) { dtSt = s; dtStFrame = 0; }

// ---- LCD: 30x32 portrait stage at 6px cells, origin (38,24) ----
void dtPixel(int x, int y, uint16_t c) {
  if (x >= 0 && x < 30 && y >= 0 && y < 32) canvas.fillRect(38 + x * 6, 24 + y * 6, 6, 6, c);
}
void dtBit(const DTSprite* s, int x, int y, int frame = 0, bool flip = false, bool punch = false) {
  if (!s) return;
  int f = frame % s->frames, stride = (s->w + 7) / 8;
  for (int yy = 0; yy < s->h; yy++) for (int xx = 0; xx < s->w; xx++) {
    int sx = flip ? s->w - 1 - xx : xx;
    if (s->bits[f * stride * s->h + yy * stride + sx / 8] & (0x80 >> (sx % 8))) dtPixel(x + xx, y + yy, ink);
    else if (punch) dtPixel(x + xx, y + yy, bg);   // white glyphs: lit block, punched strokes
  }
}
void dtSpr(const char* name, int x, int y, int frame = 0, bool flip = false) { dtBit(dtFind(name), x, y, frame, flip); }
void dtNum(int32_t v, int rightX, int y, const char* spr = "spr_numbers") {
  const DTSprite* n = dtFind(spr);
  if (v < 0) v = 0;
  char buf[11]; snprintf(buf, sizeof(buf), "%ld", (long)v);
  int len = strlen(buf);
  // white digits are "lit block + dark strokes": on the monochrome canvas the
  // strokes must punch out whatever was drawn underneath, or they stay invisible
  bool punch = strcmp(spr, "spr_numbers_white") == 0;
  for (int i = 0; i < len; i++) dtBit(n, rightX - (len - 1 - i) * 5, y, buf[i] - '0', false, punch);
}
void dtPose(int ch, int pose, int x, int y, int frame = 0, bool flip = false) {
  if (ch < 0 || ch > 5) return;
  dtSpr(dtCharPose[ch][pose], x, y, frame, flip);
}
void dtSound(const char* clip) { if (!dtMuted) playSound(clip); }

// ---- boot chain, menu0 only for now (spec 6) ----
// ---- forward decls (instance chains call into later sections) ----
void dtTextEnter(int lastMenu);
void dtMenuExtraEnter();
void dtSaveNow();
void dtOkEnter();
void dtSaEnter();
void dtWalkEnter(bool happy, bool sad = false);
void dtPoseF(int ch, int pose, int rightX, int y, int frame = 0);
char dtNumToChar(int n);
void dtWalkEnter2(bool happy, bool sad);
void dtWalkAlarm2Fire();
// stage 4 states (events / minigames / endings)
void dtEvEnter(); void dtDsEnter(); void dtDrEnter();
void dtTvEnter(); void dtTcEnter(int last);          // tv_catch last: 0=TV 1=GAME1
void dtMgEnter(); void dtS1Enter(); void dtU1Enter();
void dtA1Enter(); void dtH1Enter(bool brk); void dtM1Enter(); void dtF1Enter();
extern int dtA1Scan;
void dtG2Enter(); void dtGpEnter(int total);
void dtCampEnter(); void dtBnEnter(int last);        // bonus last: 0=TV 1=GAME1
void dtEekEnter(); void dtEelEnter(); void dtEtEnter();
void dtPosEnter(bool happy, bool sad);
void dtBsEnter();
void dtCaEnter(int last = 0);                        // catch last: 0=battle 1=TV 2=GAME1
void dtDelEnter(int last = 0);
void dtBtEnter();
void dtPcEnter(int); void dtPcSetCompose(const char*);
extern int dtMsIdx, dtPcSel, dtPcCost, dtPcStart;
int dtTxtAlarmV = 6;   // obj_text alarm[0]

// ---- boot chain (obj_start_dtector): menu 0..7 via alarm countdown ----
int dtBootAlarm = 3;      // frames until the current menu's alarm fires
int dtBootMenu6Waited = 0;
void dtBootAlarmFire() {
  switch (dtBootMenu) {
    case 0: dtBootAlarm = 3; dtBootCounter++; break;      // scan scroll
    case 1: case 2:                                      // summon/catch flashes
      dtBootAlarm = 15;
      if (++dtBootCounter == 5) { dtBootCounter = 0; dtBootMenu++; }
      break;
    case 3:                                              // catch frame rises
      dtBootAlarm = 3;
      if (++dtBootCounter == 33) { dtBootCounter = 0; dtBootMenu = 4; }
      break;
    case 5:                                              // walk in
      dtBootAlarm = 6;
      if (++dtBootCounter == 28) {
        M5.Speaker.stop(); dtSound("d3happyl");
        dtBootAlarm = 60; dtBootCounter = 0; dtBootMenu = 6;
      }
      break;
    case 6:                                              // happy x4
      dtBootAlarm = 60;
      if (++dtBootCounter == 4) { dtBootCounter = 0; dtBootMenu = 7; }
      break;
    case 7: dtGo(DT_TEXT); dtTextEnter(0); return;       // -> name entry
  }
}
void dtBootTick(int) {
  if (--dtBootAlarm <= 0) dtBootAlarmFire();
}
// firmware keys -> GML vks: A=->39 confirm, B=down40 select (cycle), C=up38 back
void dtBootKeyGml(int vk) {
  if (dtBootMenu == 0) { dtBootMenu = 1; dtBootCounter = 0; dtBootAlarm = 15; return; }
  if (dtBootMenu != 4) return;
  if (vk == 38) {                       // up: redo from scan
    dt.cur = 0; dtBootCounter = 0; dtBootMenu = 0; dtBootAlarm = 3;
  } else if (vk == 39) {                // accept: walk in
    dtBootMenu = 5; dtBootCounter = 0; dtBootAlarm = 6;
  } else if (vk == 40) {                // select: next char
    dtSound("dv1sel");
    int maxChar = dt.newGame ? 5 : 4;
    if (++dt.cur > maxChar) dt.cur = 0;
  }
}
void dtBootRender(int) {
  switch (dtBootMenu) {
    case 0: {
      int scroll = dtBootCounter % 64;
      dtSpr("spr_scan_dtector", 0, 0, 4);
      dtSpr("spr_scan_dtector", 0, scroll - 32, 3);
      break;
    }
    case 1: if (dtBootCounter % 2) dtSpr("spr_summon_dtector", 0, 0, 0); break;
    case 2: if (dtBootCounter % 2) dtSpr("spr_catch_dtector", 0, 0, 0); break;
    case 3:
      dtPose(dt.cur, 0, 3, 4);
      dtSpr("spr_catch_dtector", 0, -dtBootCounter, 3);
      break;
    case 4:
      dtSpr("spr_sel_dtector", 0, 0, 1);
      dtPose(dt.cur, 0, 3, 4);
      break;
    case 5: dtPose(dt.cur, 1, 30 - dtBootCounter, 4, dtBootCounter % 2); break;
    default:
      if (dtBootCounter % 2) dtPose(dt.cur, 0, 3, 4);
      else { dtPose(dt.cur, 3, 3, 4); dtSpr("spr_happy", 23, 0, 0); dtSpr("spr_happy", 0, 0, 0); }
      break;
  }
}

// ---- name entry (obj_text_dtector) ----
int dtTxtLetter, dtTxtSel, dtTxtText[5], dtTxtCounter, dtTxtPosX, dtTxtKeyTimer;
bool dtTxtFirst, dtTxtPosLeft, dtTxtHeld = false;
int dtTxtLastMenu = 0;
void dtTextEnter(int lastMenu) {
  dtTxtLastMenu = lastMenu;
  dtTxtAlarmV = 6;
  dtTxtLetter = 0; dtTxtSel = 0;
  for (int i = 0; i < 5; i++) dtTxtText[i] = -4;
  dtTxtCounter = 0; dtTxtPosX = 0; dtTxtKeyTimer = 0;
  dtTxtFirst = true; dtTxtPosLeft = false; dtTxtHeld = false;
}
void dtTextTick() {
  if (--dtTxtAlarmV <= 0) { dtTxtAlarmV = 6; dtTxtPosX++; dtTxtCounter++; }
  if (dtTxtHeld) {   // Step_0 keyboard_check(vk_down) auto-repeat
    if (!dtTxtFirst) {
      if (++dtTxtKeyTimer >= 15) {
        dtTxtSel = dtTxtPosLeft ? (dtTxtSel ? dtTxtSel - 1 : 37) : (dtTxtSel + 1) % 38;
        dtSound("dv1sel");
        dtTxtKeyTimer = 0;
      }
    }
  } else { dtTxtFirst = true; dtTxtKeyTimer = 0; }
}
void dtTextCycle() {  // one press of down (first press immediate, KeyPress_40)
  dtTxtSel = dtTxtPosLeft ? (dtTxtSel ? dtTxtSel - 1 : 37) : (dtTxtSel + 1) % 38;
  dtSound("dv1sel");
  dtTxtFirst = false; dtTxtKeyTimer = 0;
}
void dtTextAdvance() {  // -> (KeyPress_39): back / forward / write
  if (dtTxtSel == 36) {
    if (dtTxtLetter > 0) { dtTxtLetter--; dtSound("dv1sel"); }
    else dtSound("dv1cancel");
  } else if (dtTxtSel == 37) {
    dtTxtLetter++; dtSound("dv1sel");
  } else {
    dtTxtText[dtTxtLetter] = dtTxtSel;
    dtTxtLetter++; dtSound("dv1sel");
  }
  if (dtTxtLetter == 5) { dtGo(DT_TEXTOK); dtOkEnter(); }
}
void dtTextRender() {
  dtSpr("spr_text_sel_dtector", 0, 0, dtTxtPosLeft ? 1 : 0);
  dtSpr("spr_font_dtector", 12, 8, dtTxtSel);
  for (int i = 0; i < 5; i++) {
    bool blink = (dtTxtCounter % 4) < 2;
    if (i == dtTxtLetter ? blink : true) dtSpr("spr_sel_letter_dtector", i * 6, 25, 0);
  }
  for (int i = 0; i < 5; i++)
    if (dtTxtText[i] != -4) dtSpr("spr_font_dtector", i * 6, 17, dtTxtText[i]);
  if (dtTxtLastMenu == 0) {  // "NAME ENTRY" marquee (10 chars incl. space)
    static const int8_t name[10] = {13,0,12,4,-4,4,13,19,17,24};
    int reset = dtTxtPosX % 90;  // 10*6+30
    for (int i = 0; i < 10; i++)
      if (name[i] != -4) dtSpr("spr_font_dtector", 30 - reset + i * 6, 0, name[i]);
  }
}

// ---- name confirm (obj_text_ok_dtector) ----
bool dtOkNoErr = true;
int dtOkCounter, dtOkAlarm0, dtOkAlarm1, dtOkSel;
int dtOkKeep[5];
void dtOkEnter() {
  dtOkNoErr = true; dtOkCounter = 0; dtOkAlarm0 = 20; dtOkAlarm1 = 0; dtOkSel = dtTxtSel;
  for (int i = 0; i < 5; i++) dtOkKeep[i] = dtTxtText[i];
}
void dtOkTick() {
  if (dtOkAlarm0 > 0 && --dtOkAlarm0 == 0) { dtOkAlarm0 = 20; dtOkCounter++; }
  if (dtOkAlarm1 > 0 && --dtOkAlarm1 == 0) {  // error flash done: back to editor
    dtGo(DT_TEXT); dtTextEnter(dtTxtLastMenu);
    dtTxtLetter = 4;
    dtTxtSel = dtOkSel;
    for (int i = 0; i < 5; i++) dtTxtText[i] = dtOkKeep[i];
  }
}
void dtOkConfirm() {  // -> (KeyPress_39)
  if (dtTxtLastMenu == 0) {
    for (int i = 0; i < 5; i++) dt.name[dt.cur][i] = dtNumToChar(dtTxtText[i]);
    dt.start = false;
    if (dt.newGame) { dtGo(DT_WALK); dtWalkEnter(true); }
    else {
      int sp = dtCharSpirit[dt.cur] ;  // unlock the chosen char's H spirit
      dt.spiritsObtained[sp] = dt.spiritsUnlocked[sp] = true;
      int pool[16], n = 0;             // random lv4 digimon -> docks[0]
      for (int i = 0; i < 141; i++) { int8_t lv; memcpy_P(&lv, &dtDb[i].lv, 1); if (lv == 4) pool[n++] = i; }
      dt.docks[0] = n ? pool[random(n)] : 32;
      if (dt.docks[0] >= 0 && dt.docks[0] < 141) dt.dbUnlocked[dt.docks[0]] = true;
      dtGo(DT_STARTANIM); dtSaEnter();
    }
    dtSaveNow();
  } else if (dtTxtLastMenu == 1) {  // DigiDigit code capture
    char code[6];
    for (int i = 0; i < 5; i++) {
      char c = dtNumToChar(dtOkKeep[i]);
      code[i] = (c >= 'a' && c <= 'z') ? c - 'a' + 'A' : c;   // string_upper
    }
    code[5] = 0;
    int found = -1;
    for (int i = 0; i < 141; i++) {
      char dbc[6]; strncpy_P(dbc, dtDb[i].code, 5); dbc[5] = 0;
      if (!strcmp(code, dbc)) { found = i; break; }
    }
    if (found < 0) { dtOkNoErr = false; dtOkAlarm1 = 120; }  // error flash -> editor
    else {
      Serial.printf("DT digidigit pending (stage 4): db %d\n", found);
      dtGo(DT_MENUEXTRA); dtMenuExtraEnter();
    }
  } else if (dtTxtLastMenu == 2) {  // battle code capture -> spirit_power_reduce
    char code[6];
    for (int i = 0; i < 5; i++) {
      char c = dtNumToChar(dtOkKeep[i]);
      code[i] = (c >= 'a' && c <= 'z') ? c - 'a' + 'A' : c;
    }
    code[5] = 0;
    dtPcEnter(2);
    dtPcSetCompose(code);
  }
}
void dtOkRender() {
  if (dtOkNoErr) dtSpr("spr_ok_dtector", 0, 8, 0);
  else if (dtOkCounter % 2) dtSpr("spr_ok_dtector", 0, 8, 1);
  for (int i = 0; i < 5; i++) dtSpr("spr_sel_letter_dtector", i * 6, 25, 0);
  for (int i = 0; i < 5; i++)
    if (dtTxtText[i] != -4) dtSpr("spr_font_dtector", i * 6, 17, dtTxtText[i]);
}
char dtNumToChar(int n) {
  if (n >= 0 && n <= 25) return 'a' + n;
  if (n >= 26 && n <= 35) return '0' + n - 26;
  return ' ';
}

// ---- capture opener (obj_start_animation_dtector, 549 ticks) ----
int dtSaCounter, dtSaAlarm;
void dtSaEnter() {
  dtSaCounter = 0; dtSaAlarm = 3;
  M5.Speaker.stop(); dtSound("dtgstart");
}
int dtSaInterval(int c) {  // Alarm_0 first-match timing table (verbatim)
  if (c >= 0 && c <= 64) return 3;
  if (c <= 95) return 6;
  if (c <= 118) return 10;
  if (c <= 121) return 30;
  if (c == 122) return 3;
  if (c <= 148) return 6;
  if (c == 149) return 30;
  if (c <= 154) return 15;
  if (c == 155) return 3;
  if (c <= 272) return 3;
  if (c <= 274) return 15;
  if (c <= 302) return 3;
  if (c <= 331) return 6;
  if (c == 332) return 15;
  if (c <= 340) return 15;
  if (c == 341) return 3;
  if (c <= 431) return 3;
  if (c <= 440) return 30;
  if (c <= 471) return 6;
  if (c == 472) return 30;
  if (c == 473) return 3;
  if (c <= 539) return 3;
  return 20;
}
int dtEnergyIndex(int e) {  // fun_calculate_energy_dtector
  if (e < 20) return 0; if (e < 30) return 1; if (e < 45) return 2; if (e < 60) return 3;
  if (e < 75) return 4; if (e < 90) return 5; if (e < 105) return 6; if (e < 120) return 7;
  if (e < 135) return 8; if (e < 160) return 9; if (e <= 220) return 10; return 11;
}
void dtSaTick() {
  if (--dtSaAlarm > 0) return;
  dtSaAlarm = dtSaInterval(dtSaCounter);
  if (++dtSaCounter > 549) {
    dt.finishBattleEvent = false;
    dtGo(DT_WALK); dtWalkEnter(true);
  }
}
void dtSprF(const char* name, int rightX, int y, int frame) {  // xscale -1: right edge anchored
  const DTSprite* s = dtFind(name);
  if (s) dtBit(s, rightX - s->w + 1, y, frame, true);
}
void dtSpr180(const char* name, int rightX, int bottomY, int frame = 0) {  // xscale+yscale -1
  const DTSprite* s = dtFind(name);
  if (!s) return;
  int f = frame % s->frames, stride = (s->w + 7) / 8;
  for (int yy = 0; yy < s->h; yy++) for (int xx = 0; xx < s->w; xx++)
    if (s->bits[f * stride * s->h + yy * stride + xx / 8] & (0x80 >> (xx % 8)))
      dtPixel(rightX - 1 - xx, bottomY - 1 - yy, ink);
}
void dtDbSprF(int idx, int rightX, int y, int frame) { dtSprF(dtDbSpr(idx), rightX, y, frame); }
void dtSaRender() {
  int c = dtSaCounter;
  int dock0 = dt.docks[0] < 0 ? 32 : dt.docks[0];
  int spirit = dtCharSpirit[dt.cur], evo = dtCharSpiritDb[dt.cur];
  int energyIdx = dtEnergyIndex(dtEn[dock0]);
  int energySpirit = dtEnergyIndex(dtEn[evo]);
  char dbSprBuf[40], evoSprBuf[40];
  strcpy(dbSprBuf, dtDbSpr(dock0)); strcpy(evoSprBuf, dtDbSpr(evo));
  const char* dbSpr = dbSprBuf, *evoSpr = evoSprBuf;
  if (c >= 0 && c <= 60) {
    dtSpr("spr_train_trail_dtector", -60 + c, 0, 1);
    dtSpr("spr_train_trail_dtector", -30 + c, 0, 2);
    dtSpr("spr_train_trail_dtector", c, 0, 3);
    dtSpr("spr_train_dtector", 30 - c, 0, 0);
    dtSpr("spr_train_dtector", 60 - c, 0, 1);
    dtSpr("spr_train_dtector", 90 - c, 0, 1);
    dtSpr("spr_train_dtector", 120 - c, 0, 1);
  } else if (c > 60 && c <= 119) {
    dtSpr("spr_train_trail_dtector", 0, 0, 1);
    dtSpr("spr_train_dtector", 30 - c, 0, 0);
    dtSpr("spr_train_dtector", 60 - c, 0, 1);
    dtSpr("spr_train_dtector", 90 - c, 0, 1);
    dtSpr("spr_train_dtector", 120 - c, 0, 1);
  } else if (c == 120) { dtSpr("spr_train_trail_dtector", 0, 0, 1); dtSpr("spr_train_dtector", 0, 0, 1); }
  else if (c == 121) { dtSpr("spr_train_trail_dtector", 0, 0, 1); dtSpr("spr_train_dtector", 0, 0, 2); }
  else if (c == 122) { dtSpr("spr_train_trail_dtector", 0, 0, 1); dtSpr("spr_train_dtector", 0, 0, 3); }
  else if (c > 122 && c <= 149) dtPose(dt.cur, 1, (30 - c) + 122, 4, c % 2);
  else if (c == 150) { dtPose(dt.cur, 0, 3, 4); dtSpr("spr_question_dtector", 0, 0, 0); }
  else if (c > 150 && c <= 156) { if (c % 2 == 0) dtDbSprF(dock0, 3 + 24, 4, 0); }
  else if (c > 156 && c <= 186) {
    dtSprF("spr_energy_dtector", 24 + (c - 156), 4, energyIdx);
    dtDbSprF(dock0, 24, 4, 1);
  } else if (c > 186 && c <= 242) dtSprF("spr_energy_dtector", -24 + (c - 186), 4, energyIdx);
  else if (c > 242 && c <= 266) {
    dtSpr("spr_spirits_dtector", 8, (4 + 24) - (c - 242), spirit);
    dtSpr("spr_spirits_stand2_dtector", 8, 8, 0);
  } else if (c > 266 && c <= 273) {
    dtSprF("spr_energy_dtector", c - 266, 4, energyIdx);
    dtSpr("spr_spirits_dtector", 8, 4, spirit);
  } else if (c == 274) {
    dtSpr("spr_happy", 1, 8, 0); dtSpr("spr_happy", 1, 16, 0);
    dtSpr("spr_spirits_dtector", 8, 4, spirit);
  } else if (c == 275) dtSpr("spr_spirits_dtector", 3, 4, spirit);
  else if (c > 275 && c <= 303) dtSpr("spr_spirits_dtector", 3, 4 - (c - 274), spirit);
  else if (c > 303 && c <= 333) {  // shader sh_white_to_alpha skipped (1bpp)
    dtSpr("spr_spirits_dtector", -24 - 3 + (c - 303), 4, spirit);
    dtPose(dt.cur, 0, (30 + 3) - (c - 303), 4);
  } else if (c > 333 && c <= 338) {
    if (c % 2) dtSpr("spr_spirits_dtector", 3, 4, spirit);
    else dtPose(dt.cur, 0, 3, 4);
  } else if (c > 338 && c <= 341) dtSpr(evoSpr, 3, 4, c % 2);
  else if (c > 341 && c <= 342) dtSpr(evoSpr, 8, 4, c % 2);
  else if (c > 342 && c <= 373) {
    dtSpr("spr_energy_dtector", 8 - (c - 342), 4, energySpirit);
    dtSpr(evoSpr, 8, 4, 1);
  } else if (c > 373 && c <= 431) dtSpr("spr_energy_dtector", 30 - (c - 373), 4, energySpirit);
  else if (c == 432) dtDbSprF(dock0, 24 + 3, 4, 0);
  else if (c > 432 && c <= 437) dtSpr("spr_hit_dtector", 3, 4, c % 2);
  else if (c == 438 || c == 440) dtPose(dt.cur, 0, 3, 4);
  else if (c == 439) dtSpr(evoSpr, 3, 4, 0);
  else if (c == 441) dtPose(dt.cur, 5, 3, 4);
  else if (c > 441 && c <= 473) {
    dtDbSprF(dock0, -6 + (c - 441), 4, 0);
    dtPose(dt.cur, 5, 3 + (c - 441), 4);
  } else if (c >= 474 && c <= 506) {
    dtSpr(dbSpr, 3, 4, 0);
    dtSpr("spr_catch_dtector", 0, 32 - (c - 474), 0);
  } else if (c >= 507 && c <= 539) {
    dtSpr(dbSpr, 3, 4 - (c - 507), 0);
    dtSpr("spr_catch_dtector", 0, -(c - 507), 0);
  } else if (c >= 540) {
    if (c % 2) dtSpr("spr_dtector_catch_dtector", 0, 0, 0);
    dtSpr("spr_dtector_catch_dtector", 0, 0, 1);
  }
}

// ---- walk (obj_char_dtector) ----
bool dtWalkStep = false, dtWalkAnim = false, dtWalkHappy = false, dtWalkSad = false;
int8_t dtWalkSwap = -4;               // obj_char swap_menu (-4 none, 1 "GAME1")
int dtWalkAnimBase = 0, dtWalkAlarm0 = 0, dtWalkAlarm1 = 30, dtWalkAlarm2 = 0;
void dtWalkEnter(bool happy, bool sad) {
  dtWalkStep = false; dtWalkAnim = false; dtWalkHappy = happy; dtWalkSad = sad;
  dtWalkAlarm1 = 30; dtWalkAlarm2 = -1;   // alarm[2] unset (-1); Step sets it while happy/sad
}
void dtWalkEnter2(bool happy, bool sad) { dtWalkEnter(happy, sad); }
void dtWalkTick() {
  if (dtWalkAlarm2 > 0 && --dtWalkAlarm2 == 0)  // Alarm_2: post-battle resolution
    dtWalkAlarm2Fire();
  if (dtWalkHappy && dtWalkAlarm2 < 0) { M5.Speaker.stop(); dtSound("d3happyl"); dtWalkAlarm2 = 240; }
  else if (dtWalkSad && dtWalkAlarm2 < 0) { M5.Speaker.stop(); dtSound("dv1sad"); dtWalkAlarm2 = 270; }
  if (dtWalkAlarm0 > 0 && --dtWalkAlarm0 == 0) {  // Alarm_0: step ends
    dtWalkStep = false; dtWalkAlarm1 = 30;
    dtWalkAnim = !dtWalkAnim; dtWalkAnimBase = random(4);
  }
  if (dtWalkAlarm1 > 0 && --dtWalkAlarm1 == 0) {  // Alarm_1: idle flip
    dtWalkAlarm1 = 30; dtWalkAnim = !dtWalkAnim; dtWalkAnimBase = random(4);
  }
  if (!dtWalkHappy && !dtWalkSad && !dt.defeat) {  // Step_0: encounter dispatch
    if (dt.battleStart) { dt.battleStart = false; dt.eventStart = false; dtBtEnter(); }
    else if (dt.eventStart) { dtEvEnter(); }
  }
}
void dtWalkStepAdd() {  // increment_steps (spec 3)
  if (dtWalkHappy || dtWalkSad || dt.defeat) return;
  dtWalkStep = true; dtWalkAlarm0 = 120;
  dt.steps++; if (dt.steps > 999999) dt.steps = 0;
  if (dt.distance > 0) dt.distance--;
  if (dt.steps % 100 == 0 && dt.dpower < 99) dt.dpower++;
  if (dt.distance == 0) dt.battleStart = true;   // area boss
  else if (dt.steps % 500 == 0) {
    bool battle = random(3) < 2;                  // choose(true,true,false)
    if (!dt.lastWasBattle) battle = true;         // last wasn't a battle -> force one
    dt.battleStart = battle; dt.eventStart = !battle;
    dt.lastWasBattle = battle;
  }
}
void dtWalkRender() {
  if (dtWalkHappy) {
    if (dtWalkAnim) dtPose(dt.cur, 0, 3, 4);
    else { dtPose(dt.cur, 3, 3, 4); dtSpr("spr_happy", 23, 0, 0); dtSpr("spr_happy", 0, 0, 0); }
  } else if (dtWalkSad) {
    if (dtWalkAnim) dtPose(dt.cur, 0, 3, 4);
    else dtPose(dt.cur, 2, 3, 4);
  } else if (dt.defeat) {
    dtPose(dt.cur, 2, 3, 4);
    if (dtWalkAnim) dtSpr("spr_defeat_dtector", 0, 0, 0);
  } else if (dtWalkStep) {
    if (dt.lastBossUnlocked) dtSpr("spr_last_boss_char_dtector", 0, 0, dtWalkAnim ? 0 : 1);
    dtPose(dt.cur, 1, 3, 4, dtWalkAnim ? 0 : 1);   // GML: animation ? walk[0] : walk[1]
  } else {
    if (dt.lastBossUnlocked) dtSpr("spr_last_boss_char_dtector", 0, 0, dtWalkAnim ? 0 : 1);
    if (dtWalkAnimBase == 0) dtPose(dt.cur, 0, 3, 4);
    else if (dtWalkAnimBase == 1) dtPose(dt.cur, 0, 3, 4, 1);
    else if (dtWalkAnimBase == 2) dtPoseF(dt.cur, 0, 3 + 24, 4);
    else dtPoseF(dt.cur, 0, 3 + 24, 4, 1);
  }
}
void dtPoseF(int ch, int pose, int rightX, int y, int frame) {
  const DTSprite* s = dtFind(dtCharPose[ch][pose]);
  if (s) dtBit(s, rightX - s->w + 1, y, frame, true);
}

// ---- menu system (obj_stats / obj_main_menu / status / spirits / database /
//      docks / change / map family — spec §7/§8) ----
int dtPgPos = 0, dtPgAlarm = 0;            // shared 6f marquee clock (per-object alarm[0])
int dtStatsPage = 0;                        // obj_stats image_index 0..6
int dtMmIdx = 0;                            // obj_main_menu image_index 0..4
int dtStCur = 0;                            // obj_status current_menu (char)
int dtSvChar = 0, dtSvPage = 0;             // obj_status_view
int dtSpCur = 0;                            // obj_spirits current_menu 0..11
int dtSsId = 100, dtSsPage = 0;             // obj_show_spirits
int dtMeIdx = 0;                            // obj_menu_extra image_index 0..3
int dtDbCat = 0;                            // obj_database current_menu 0..5
int dtDvIds[141], dtDvN = 0, dtDvCur = 0;   // obj_dabase_view list
int dtDsId = 0, dtDsPage = 0, dtDsLast = 0; // obj_database_stats
int dtDkPage = 0, dtDkDock = 0;             // obj_docks
int dtChCur = -1, dtChNew = 0, dtChDock = 0, dtChCounter = 0, dtChAlarm = 0;  // obj_change
int dtMapMap = 0, dtMapChange = 0, dtMapAux = 0, dtMapPosX = 0, dtMapPosY = 0,
    dtMapScroll = 0, dtMapDisplay = 0, dtMapAl0 = -1, dtMapAl1 = 12;         // obj_map
int dtCmAux = 0, dtCmMap = 0;               // obj_change_map
int dtM5Cur = 0, dtM5Display = 0, dtM5Alarm = 15;                            // obj_map5
bool dtMapIsSwap = false;              // obj_map is_map_swap (post-boss travel)

void dtMarquee(const char* text, int y) {   // fun_text_to_sprites + pos_x scroll
  int n = strlen(text), size = n * 6 + 30, reset = dtPgPos % size;
  for (int i = 0; i < n; i++) {
    char c = text[i];
    int f = c == ' ' ? -4 : (c >= 'a' && c <= 'z') ? c - 'a' : (c >= '0' && c <= '9') ? c - '0' + 26 : -4;
    if (f != -4) dtSpr("spr_font_dtector", 30 - reset + i * 6, y, f);
  }
}
void dtMarqueeNum(uint16_t num, const char* name, int y) {  // "NNN name" padded dex
  char buf[24]; snprintf(buf, sizeof(buf), "%03u %s", num, name);
  dtMarquee(buf, y);
}
void dtPageEnter() { dtPgPos = 0; dtPgAlarm = 6; }  // alarm[0] = 6 on page objects

// obj_stats: 7-page overview (distance/steps, win%/wins, dpower, docks 1-4)
void dtStatsEnter() { dtStatsPage = 0; }
void dtStatsRender() {
  dtSpr("spr_stats_menu_dtector", 0, 0, dtStatsPage);
  if (dtStatsPage == 0) { dtNum(dt.distance, 25, 8); dtNum(dt.steps, 25, 24); }
  else if (dtStatsPage == 1) {
    int pct = dt.battles > 0 ? (dt.wins * 100 + dt.battles / 2) / dt.battles : 0;
    dtNum(pct, 18, 8); dtNum(dt.wins, 18, 24);
  } else if (dtStatsPage == 2) dtNum(dt.dpower, 24, 24);
  else if (dtStatsPage >= 3) {
    int d = dt.docks[dtStatsPage - 3];
    dtSpr(d >= 0 && d < 141 ? dtDbSpr(d) : "spr_empty_dtector", 3, 8, 0);
  }
}

// obj_main_menu: 5 items (map/status/spirits/camp/connect-cut)
bool dtAnySpiritUnlocked() {
  for (int i = 0; i < 12; i++) if (dt.spiritsUnlocked[i]) return true;
  return false;
}
void dtMenuEnter() { dtMmIdx = 0; }

// obj_status: char select over unlocked party
void dtStatusEnter() { dtStCur = dt.cur; }
void dtStatusRender() {
  dtSpr("spr_sel_dtector", 0, 0, 1);
  dtPose(dtStCur, 0, 3, 4);
}

// obj_status_view: 4 stat pages + name marquee
void dtStatusvEnter(int ch) { dtSvChar = ch; dtSvPage = 0; dtPageEnter(); }
void dtStatusvRender() {
  dtSpr("spr_status_detail_dtector", 0, 0, dtSvPage);
  int v = dtSvPage == 0 ? dt.cs[dtSvChar][0] : dt.cs[dtSvChar][dtSvPage - 1];
  if (dtSvPage == 0) dtNum(dt.level, 24, 10);
  dtNum(v, 24, 23);
  dtMarquee(dt.name[dtSvChar], 0);
}

// obj_spirits: obtained spirit browser
void dtSpiritsEnter() {
  dtSpCur = dt.cur * 2;
  for (int i = 0; i < 12 && !dt.spiritsObtained[dtSpCur]; i++) {
    dtSpCur = (dtSpCur + 1) % 12;   // GML while-loop with wrap (first match wins)
  }
}
void dtSpiritsRender() {
  dtSpr("spr_sel_dtector", 0, 0, 0);
  dtSpr("spr_spirits_dtector", 3, 0, dtSpCur);
  dtSpr("spr_type_dtector", 0, 25, dtSpCur / 2);
}

// obj_show_spirits: 3 pages of spirit detail (base db stats)
void dtShowSpiritsEnter(int id) { dtSsId = id; dtSsPage = 0; dtPageEnter(); }
bool dtSsSwappable() { return dt.charParty[(dtSsId - 100) / 2]; }
void dtShowSpiritsRender() {
  if (dtSsPage == 0) dtSpr(dtDbSpr(dtSsId), 3, 8, 0);
  else {
    uint16_t hp, en, cr, ab; uint8_t el; int8_t lv;
    memcpy_P(&hp, &dtDb[dtSsId].hp, 2); memcpy_P(&en, &dtDb[dtSsId].en, 1);
    memcpy_P(&cr, &dtDb[dtSsId].cr, 1); memcpy_P(&ab, &dtDb[dtSsId].ab, 1);
    memcpy_P(&el, &dtDb[dtSsId].el, 1); memcpy_P(&lv, &dtDb[dtSsId].lv, 1);
    if (dtSsPage == 1) {
      dtSpr("spr_database_stats_dtector", 0, 0, 0);
      dtNum(dt.level, 24, 9); dtNum(hp, 24, 17);
      dtSpr("spr_type_dtector", 0, 25, el);
    } else {
      dtSpr("spr_database_stats_dtector", 0, 0, 1);
      dtNum(en, 24, 9); dtNum(cr, 24, 17); dtNum(ab, 24, 25);
    }
  }
  uint16_t num; char name[16];
  memcpy_P(&num, &dtDb[dtSsId].dex, 2);
  strncpy_P(name, dtDb[dtSsId].name, 15); name[15] = 0;
  dtMarqueeNum(num, name, 0);
}

// obj_menu_extra: database / code entry / games / tv
void dtMenuExtraEnter() { dtMeIdx = 0; }

// obj_database: category select 0..5
const uint8_t dtDbCatType[6] = {DT_ROOKIE, DT_CHAMPION, DT_ULTIMATE, DT_MEGA, DT_BOSS, DT_ANCIENT};

// obj_dabase_view: browse unlocked ids of one category
void dtDbViewBuild(int cat) {
  dtDvN = 0; dtDvCur = 0;
  for (int i = 0; i < 141; i++) if (dtDbType(i) == dtDbCatType[cat] && dt.dbUnlocked[i]) dtDvIds[dtDvN++] = i;
}
bool dtInDocks(int id) {
  for (int i = 0; i < 4; i++) if (dt.docks[i] == id) return true;
  return false;
}
void dtDbViewRender() {   // docked digimon shown inverted (sh_invert_color)
  if (!dtInDocks(dtDvIds[dtDvCur])) {
    dtSpr("spr_sel_dtector", 0, 0, 2);
    dtSpr(dtDbSpr(dtDvIds[dtDvCur]), 3, 4, 0);
  } else {
    // shader inverts the drawn area (sel covers the full LCD) -> complement
    const DTSprite* sel = dtFind("spr_sel_dtector");
    const DTSprite* spr = dtFind(dtDbSpr(dtDvIds[dtDvCur]));
    bool lit[32][30] = {};
    auto mark = [&](const DTSprite* s, int x, int y) {
      if (!s) return;
      int stride = (s->w + 7) / 8;
      for (int yy = 0; yy < s->h; yy++) for (int xx = 0; xx < s->w; xx++)
        if (s->bits[yy * stride + xx / 8] & (0x80 >> (xx % 8)))
          if (0 <= y + yy && y + yy < 32 && 0 <= x + xx && x + xx < 30) lit[y + yy][x + xx] = true;
    };
    mark(sel, 0, 0); mark(spr, 3, 4);
    for (int y = 0; y < 32; y++) for (int x = 0; x < 30; x++) if (!lit[y][x]) dtPixel(x, y, ink);
  }
}

// obj_database_stats: 2 stat pages + marquee
void dtDbStatsEnter(int id, int last) { dtDsId = id; dtDsLast = last; dtDsPage = 0; dtPageEnter(); }
void dtDbStatsRender() {
  dtSpr("spr_database_stats_dtector", 0, 0, dtDsPage);
  uint16_t hp; uint8_t en, cr, ab, el; int8_t lv;
  memcpy_P(&hp, &dtDb[dtDsId].hp, 2); memcpy_P(&en, &dtDb[dtDsId].en, 1);
  memcpy_P(&cr, &dtDb[dtDsId].cr, 1); memcpy_P(&ab, &dtDb[dtDsId].ab, 1);
  memcpy_P(&el, &dtDb[dtDsId].el, 1); memcpy_P(&lv, &dtDb[dtDsId].lv, 1);
  if (dtDsPage == 0) {
    if (lv != -4) dtNum(lv, 24, 9); else dtSpr("spr_noone_level_dtector", 19, 9, 0);
    dtNum(hp, 24, 17);
    dtSpr("spr_type_dtector", 0, 25, el);
  } else { dtNum(en, 24, 9); dtNum(cr, 24, 17); dtNum(ab, 24, 25); }
  uint16_t num; char name[16];
  memcpy_P(&num, &dtDb[dtDsId].dex, 2);
  strncpy_P(name, dtDb[dtDsId].name, 15); name[15] = 0;
  dtMarqueeNum(num, name, 0);
}

// obj_docks: pick dock slot for the pending swap
void dtDocksEnter() { dtDkPage = 0; dtDkDock = 0; dtPageEnter(); }
void dtDocksRender() {
  if (dtDkPage == 0) dtSpr("spr_docks_dtector", 0, 0, dtDkDock);
  else {
    dtMarquee("digimon replacement", 0);
    int d = dt.docks[dtDkDock];
    dtSpr(d >= 0 && d < 141 ? dtDbSpr(d) : "spr_empty_dtector", 3, 8, 0);
  }
}

// obj_change: dock swap animation (75 counters, verbatim Alarm_0 timing)
void dtChangeEnter(int curId, int newId, int dockId) {
  dtChCur = curId; dtChNew = newId; dtChDock = dockId; dtChCounter = 0; dtChAlarm = 30;
  M5.Speaker.stop(); dtSound("dtdockchg");
}
void dtChangeTick() {
  if (dtChAlarm > 0 && --dtChAlarm == 0) {
    int c = dtChCounter;
    if (c >= 0 && c <= 30) { dtChCounter++; dtChAlarm = 3; }
    else if (c == 31) { dtChCounter++; dtChAlarm = 30; }
    else if (c >= 32 && c <= 63) { dtChCounter++; dtChAlarm = 3; }
    else if (c == 64) { dtChCounter++; dtChAlarm = 15; }
    else if (c >= 65 && c <= 73) {
      if (c == 68) { M5.Speaker.stop(); dtSound("d3happy"); }
      dtChCounter++; dtChAlarm = 15;
    } else if (c == 74) { dtChCounter++; dtChAlarm = 30; }
    else if (c == 75) {
      dt.docks[dtChDock] = dtChNew;
      dtSaveNow();
      dtGo(DT_MENUEXTRA); dtMenuExtraEnter();
    }
  }
}
void dtChangeRender() {  // NOTE: dtDbSpr returns a shared static buffer — copy before taking a second one.
  char oldBuf[40];
  const char* oldSpr = (dtChCur >= 0 && dtChCur < 141) ? strcpy(oldBuf, dtDbSpr(dtChCur)) : "spr_empty_dtector";
  const char* newSpr = dtDbSpr(dtChNew);
  int c = dtChCounter;
  if (c >= 0 && c <= 32) {
    dtSpr("spr_stats_menu_dtector", 0, -c, dtChDock + 3);
    dtSpr(oldSpr, 3, 8 - c, 0);
    dtSpr("spr_scan_dtector", 0, 32 - c, 3);
  } else if (c >= 33 && c <= 63) {
    dtSpr("spr_stats_menu_dtector", 0, c - 64, dtChDock + 3);
    dtSpr(newSpr, 3, c - 56, 0);
    dtSpr("spr_scan_dtector", 0, c - 32, 3);
  } else if (c >= 64 && c <= 67) {
    dtSpr("spr_stats_menu_dtector", 0, 0, dtChDock + 3);
    if ((c % 2) == 0) dtSpr(newSpr, 3, 8, 0);
    dtSpr("spr_scan_dtector", 0, 32, 3);
  } else if (c >= 68) {
    dtSpr("spr_stats_menu_dtector", 0, 0, dtChDock + 3);
    if (c % 2) dtSpr(newSpr, 3, 8, 2);
    dtSpr("spr_scan_dtector", 0, 32, 3);
  }
}

// obj_map: 4 scrolling strips + covers + area change mode
const uint8_t dtMapCoverPos[4][3][2] = {
  {{15,20},{3,26},{23,26}}, {{11,6},{25,8},{23,18}},
  {{2,12},{8,2},{20,9}}, {{24,26},{5,23},{12,17}},
};
int dtAreaToMap(int area) { return area >= 9 ? 3 : area / 3; }
void dtMapEnter() {
  dtMapAux = dt.area;
  dtMapMap = dtAreaToMap(dt.area);
  dtMapChange = 0; dtMapPosX = 0; dtMapPosY = 0; dtMapScroll = 0;
  dtMapDisplay = 0; dtMapAl0 = -1; dtMapAl1 = 12;
}
void dtMapTick() {
  if (dtMapAl0 > 0 && --dtMapAl0 == 0) {   // scroll clock (runs while browsing)
    dtMapAl0 = 6;
    if (dtMapMap == 0 || dtMapMap == 2) dtMapPosY++;
    else dtMapPosX++;
    int hit = -1;
    if (dtMapMap == 0 && dtMapPosY == 33) hit = 1;
    else if (dtMapMap == 1 && dtMapPosX == 31) hit = 2;
    else if (dtMapMap == 2 && dtMapPosY == 33) hit = 3;
    else if (dtMapMap == 3 && dtMapPosX == 31) hit = 0;
    if (hit >= 0) {
      dtMapAl0 = -1; dtMapPosX = 0; dtMapPosY = 0;
      dtMapMap = hit; dtMapScroll = 0;
      if (dtMapIsSwap) {                  // obj_map Alarm_2: land in change-area mode
        dtMapIsSwap = false;
        dtMapChange = 1;
        dtMapAux = (dtMapMap == dtAreaToMap(dt.area)) ? dt.area : dtMapMap * 3;
      }
    }
  }
  if (dtMapAl1 > 0 && --dtMapAl1 == 0) { dtMapAl1 = 12; dtMapDisplay = !dtMapDisplay; }
}
void dtMapCoverDraw(int area, int cx, int cy) {
  // GML per-area rule: current (blink, status frame) / else cleared->frame0 / else none
  bool isCur = dt.area == area || (area == 11 && dt.area == 12);  // map3 quirk
  if (isCur && dtMapDisplay && dtMapChange != 1)
    dtSpr("spr_map_cover_dtector", cx, cy, dt.areaStatus[area] ? 1 : 0);
  else if (dt.areaStatus[area])
    dtSpr("spr_map_cover_dtector", cx, cy, 0);
}
void dtMapRender() {
  if (dtMapMap == 0) {
    dtSpr("spr_map_dtector", 0, -dtMapPosY, 0);
    dtSpr("spr_map_dtector", 0, 32 - dtMapPosY, 1);
  } else if (dtMapMap == 1) {
    dtSpr("spr_map_dtector", -dtMapPosX, 0, 1);
    dtSpr("spr_map_dtector", 30 - dtMapPosX, 0, 2);
  } else if (dtMapMap == 2) {
    dtSpr("spr_map_dtector", 0, dtMapPosY, 2);
    dtSpr("spr_map_dtector", 0, -32 + dtMapPosY, 3);
  } else {
    dtSpr("spr_map_dtector", dtMapPosX, 0, 3);
    dtSpr("spr_map_dtector", -30 + dtMapPosX, 0, 0);
  }
  if (!dtMapScroll) {
    for (int i = 0; i < 3; i++)
      dtMapCoverDraw(dtMapMap * 3 + i, dtMapCoverPos[dtMapMap][i][0], dtMapCoverPos[dtMapMap][i][1]);
    if (dtMapChange == 1 && dtMapDisplay) {
      int a = dtMapAux;
      if (a >= dtMapMap * 3 && a < dtMapMap * 3 + 3)
        dtSpr("spr_map_cover_dtector", dtMapCoverPos[dtMapMap][a - dtMapMap * 3][0],
              dtMapCoverPos[dtMapMap][a - dtMapMap * 3][1], dt.areaStatus[a] ? 1 : 0);
    }
  }
  if (dtMapChange == 1)
    dtSpr("spr_area_dtector", 0, (dtMapMap == 1 || dtMapMap == 2) ? 24 : 0, dtMapAux);
}

// obj_change_map: distance preview + commit
void dtChangeMapEnter(int aux, int map) { dtCmAux = aux; dtCmMap = map; }
int dtChangeMapDistance() {
  uint16_t d = pgm_read_word(&dtAreaDistance[dtCmAux]);
  if (dt.areaStatus[dtCmAux]) d /= 2;
  if (dt.area == dtCmAux) d = dt.distance;
  return d;
}
void dtChangeMapRender() {
  dtSpr("spr_change_map_dtector", 0, 0, 0);
  dtNum(dtChangeMapDistance(), 26, 24);
}

// obj_map5: area 12 finale map
void dtMap5Enter() { dtM5Cur = 0; dtM5Display = 0; dtM5Alarm = 15; }
void dtMap5Tick() {
  if (dtM5Alarm > 0 && --dtM5Alarm == 0) { dtM5Alarm = 15; dtM5Display = !dtM5Display; }
}
void dtMap5Render() {
  dtSpr("spr_map_5_dtector", 0, 0, dtM5Cur + 1);
  if (dtM5Display) dtSpr("spr_map_cover_dtector", 11, 17, 0);
}

// ===================== Stage 3: scan + battle chain =====================
// obj_char -> obj_battle -> obj_battle_start -> obj_menu_battle -> scan ->
// call_cost -> call_digimon -> menu_call -> menu_attack -> attack ->
// collision -> hit -> spirit_ready -> (menu_call / menu_spirit / deport /
// powercut) -> position / change_level / catch / spirit / evo chains.
void dtBsEnter(); void dtMbEnter(); void dtScEnter(int); void dtSpcEnter(int);
void dtCcEnter(int); void dtCdEnter(); void dtMcEnter(); void dtMaEnter();
void dtAkEnter(bool); void dtCoEnter(); void dtHiEnter(bool); void dtSrEnter();
void dtChkEnter(int, int); void dtPosEnter(bool, bool); void dtClvlEnter();
void dtDp2Enter(); void dtEvoEnter(); void dtEeEnter(); void dtSsEnter();
void dtSpEnter(int); void dtMsEnter(); void dtSpoffEnter(bool); void dtPcEnter(int);
void dtAeEnter(); void dtDpwEnter(bool, int); void dtBcEnter();
void dtRsEnter(int); void dtMapSwapEnter(); void dtLsEnter(); void dtDelEnter(int);

// ---- battle runtime globals (obj_battle_start Create) ----
int16_t dtBDock[4];            // global.copy_dock (ids to 140 > int8_t)
bool    dtBSpirits[12];        // global.copy_spirits
int     dtBCallPower = 8;      // global.call_power
bool    dtBEvoTurn = false;    // global.evo_this_turn
int16_t dtBMine = -1;          // global.mine_digimon (ids to 140 > int8_t)
int16_t dtBEnemy = 32;         // global.enemy_digimon
int     dtBMineHp = 0, dtBEnemyHp = 0;
int8_t  dtBMineMove = 0, dtBEnemyMove = 2;
int8_t  dtBCtrlLevel = 0;      // global.control_level
int     dtBIncEn = 0, dtBIncCr = 0, dtBIncAb = 0;
bool    dtBIsBoss = false, dtBIsLastBoss = false;

int dtIrandOv = -1;                          // QA: one-shot irandom override (clamped to n)
int dtIrand(int n) {                         // GML irandom(n): 0..n
  if (dtIrandOv >= 0) { int v = dtIrandOv > n ? n : dtIrandOv; dtIrandOv = -1; return v; }
  return random(n + 1);
}
int dtChoose3(int a, int b, int c) { int r = random(3); return r == 0 ? a : r == 1 ? b : c; }
int dtDpowerCost() { int c = 20 - dt.level / 5; return c < 3 ? 3 : c; }   // dpower_cost
int dtFilterEnemyAttack(int prev) {                        // fun_filter_enemy_attack_dtector
  int f[3], n = 0;
  const int opt[3] = {0, 2, 1};
  for (int i = 0; i < 3; i++)
    if (opt[i] != prev || dtIrand(100) > 50) f[n++] = opt[i];
  return f[dtIrand(n - 1)];
}
// draw_sprite_part: horizontal band of a sprite (ability-vs-energy tearing)
void dtSprBand(const char* name, int x, int y, int frame, int sy, int h, bool flip) {
  const DTSprite* s = dtFind(name);
  if (!s) return;
  int f = frame % s->frames, stride = (s->w + 7) / 8;
  for (int yy = 0; yy < h; yy++) for (int xx = 0; xx < s->w; xx++) {
    int sx = flip ? s->w - 1 - xx : xx, py = sy + yy;
    if (py < 0 || py >= s->h) continue;
    if (s->bits[f * stride * s->h + py * stride + sx / 8] & (0x80 >> (sx % 8))) dtPixel(x + xx, y + yy, ink);
  }
}
int dtMineEn() { return dtEn[dtBMine] + dtBIncEn; }
int dtMineCr() { return dtCr[dtBMine] + dtBIncCr; }
int dtMineAb() { return dtAb[dtBMine] + dtBIncAb; }

// ---- obj_battle: alert + char attack pose, C x4 escapes ----
int dtBtAl0 = 30, dtBtAl1 = 10, dtBtPresses = 0;
bool dtBtAnim = true, dtBtAnim2 = true;
void dtEscapeFromBattle() {   // shared escape (battle C / menu_battle idx3 / spirit_off)
  dt.finishBattleEvent = false;
  int r = dt.distance == 0 ? 100 : dtIrand(100);
  if (30 > r) { dtGo(DT_POSITION); dtPosEnter(true, false); }
  else { dtGo(DT_POSITION); dtPosEnter(false, true); dt.distance += 500; }
  dtSaveNow();
}
void dtBtEnter() {
  M5.Speaker.stop(); dtSound("dtevent2");
  dt.battleStart = false; dt.eventStart = false;
  dtBtAnim = dtBtAnim2 = true; dtBtAl0 = 30; dtBtAl1 = 10; dtBtPresses = 0;
  dtGo(DT_BATTLE);
}
void dtBtTick() {
  if (--dtBtAl0 <= 0) { dtBtAl0 = 30; dtBtAnim = !dtBtAnim; }
  if (--dtBtAl1 <= 0) { dtBtAl1 = 10; dtBtAnim2 = !dtBtAnim2; }
}
void dtBtRender() {
  if (dtBtAnim2) dtSpr("spr_alert_dtector", 0, 0, 0);
  dtPose(dt.cur, 4, 3, 4, dtBtAnim ? 0 : 1);
}
void dtBtKey(int vk) {
  if (vk == 38) {                       // escape needs 4 presses (current_presses)
    dtSound("dtevent2");
    if (dtBtPresses > 2) { dtEscapeFromBattle(); return; }
    dtBtPresses++;
  } else if (vk == 39 || vk == 40) { dtBsEnter(); }
}

// ---- obj_battle_start: enemy reveal (normal / boss / last boss) ----
int dtBsCounter = 0, dtBsAlarm = 10;
void dtBsEnter() {
  for (int i = 0; i < 4; i++) dtBDock[i] = dt.docks[i];
  for (int i = 0; i < 12; i++) dtBSpirits[i] = dt.spiritsObtained[i];
  dtBCallPower = 8; dtBEvoTurn = false;
  dtBMine = -1; dtBCtrlLevel = 0;
  dt.finishBattleEvent = true;
  dtBIsBoss = dtBIsLastBoss = false;
  dtBEnemyMove = dtChoose3(2, 0, 1);
  dtBIncEn = dtBIncCr = dtBIncAb = 0;
  dtBsCounter = 0; dtBsAlarm = 10;
  int pool[141], n = 0;                 // level-window enemy pool
  int auxLv = dt.level > 70 ? 70 : dt.level;
  for (int i = 0; i < 141; i++) {
    DtType t = dtDbType(i);
    if (t == DT_SPIRIT || t == DT_BOSS || t == DT_ANCIENT || t == DT_FINALBOSS) continue;
    if (i == 96 || i == 97 || i == 98 || i == 99) continue;
    int8_t lv; memcpy_P(&lv, &dtDb[i].lv, 1);
    if (lv - auxLv >= 5 && lv - auxLv <= 10) pool[n++] = i;
  }
  if (!n) pool[n++] = 32;
  dtBEnemy = pool[dtIrand(n - 1)];
  if (dt.distance == 0 && dt.area != 12) {   // area boss
    dtBIsBoss = true;
    static const int16_t cfg[12][3] = {{131,9,132},{96,-1,-1},{133,6,134},{135,10,136},
      {137,7,119},{98,-1,-1},{133,2,134},{137,4,138},{97,-1,-1},{131,0,132},{135,3,136},{99,-1,-1}};
    dtBEnemy = cfg[dt.area][0];
    if (cfg[dt.area][1] != -1 && dt.areaStatus[cfg[dt.area][1]]) dtBEnemy = cfg[dt.area][2];
  }
  if (dt.distance == 0 && dt.area == 12) {   // last boss
    dtBIsLastBoss = true;
    dtBEnemy = !dt.newGame ? (!dt.lastBossUnlocked ? 120 : 127) : (!dt.lastBossUnlocked ? 128 : 130);
  }
  dtBEnemyHp = dtHp[dtBEnemy];
  dtGo(DT_BSTART);
}
void dtBsTick() {
  if (--dtBsAlarm > 0) return;
  int c = dtBsCounter;
  if (!dtBIsLastBoss) {
    if (c <= 8) {
      if (c == 4 && dtBIsBoss) { M5.Speaker.stop(); dtSound("dtbossenc"); }
      dtBsAlarm = 15;
    } else if (c <= 17) dtBsAlarm = 15;
    else if (c <= 20) {
      if (c == 19 && !dtBIsBoss) { M5.Speaker.stop(); dtSound("dtencnew"); }
      dtBsAlarm = 15;
    } else if (c <= 22) dtBsAlarm = 30;
    else if (c == 23) dtBsAlarm = 60;
    else if (c == 24) { dtMbEnter(); return; }
  } else {
    if (c <= 15) {
      if (c == 0) { M5.Speaker.stop(); dtSound("dtlastboss"); }
      dtBsAlarm = 10;
    } else if (c == 16) dtBsAlarm = 20;
    else if (c <= 33) dtBsAlarm = 20;
    else if (c <= 36) dtBsAlarm = 60;
    else if (c == 37) { dtMbEnter(); return; }
    else dtBsAlarm = 60;
  }
  dtBsCounter++;
}
void dtBsRender() {
  int c = dtBsCounter;
  char spr[40]; strcpy(spr, dtDbSpr(dtBEnemy));
  int si = dtBIsBoss ? 4 : 3;
  if (!dtBIsLastBoss) {
    if (c <= 8) { if (c % 2) dtSpr("spr_summon_dtector", 0, 0, si); }
    else if (c <= 17) {
      if (c % 2) dtDbSprF(dtBEnemy, 27, 4, 0);
      else dtSpr("spr_summon_dtector", 0, 0, si);
    } else if (c <= 20) { if (c % 2) dtDbSprF(dtBEnemy, 27, 4, 0); }
    else if (c >= 21) {
      if (c % 2) dtDbSprF(dtBEnemy, 27, 4, 0);
      else dtDbSprF(dtBEnemy, 27, 4, 1);
    }
  } else {
    if (c <= 16) dtSpr("spr_summon_dtector", 0, c % 2 ? -16 : 16, 4);
    else if (c <= 29) {
      dtDbSprF(dtBEnemy, 27, 4, 0);
      dtSpr("spr_summon_dtector", 0, c % 2 ? -16 : 16, 4);
    } else if (c <= 33) { if ((c % 2) == 0) dtDbSprF(dtBEnemy, 27, 4, 0); }
    else if (c == 35) dtDbSprF(dtBEnemy, 27, 4, 0);
    else if (c == 36) dtDbSprF(dtBEnemy, 27, 4, 1);
    else if (c == 37) dtDbSprF(dtBEnemy, 27, 4, 0);
  }
}

// ---- obj_menu_battle: SCAN / SPIRIT / CALL / ESCAPE ----
int dtMbIdx = 0;
void dtMbEnter() { dtMbIdx = 0; dtGo(DT_MBATTLE); }
bool dtMbAnySpirit() {
  for (int i = 0; i < 12; i++) if (dtBSpirits[i]) return true;
  return false;
}
void dtMbKey(int vk) {
  if (vk == 40) { dtSound("dv1sel"); dtMbIdx = (dtMbIdx + 1) % 4; }
  else if (vk == 38) { dtSound("dv1sel"); dtChkEnter(0, dtMbIdx); }
  else if (vk == 39) {
    if (dtMbIdx == 0) { dtSound("dv1sel"); dtScEnter(0); }
    else if (dtMbIdx == 1 && !dtMbAnySpirit()) dtSound("dv1cancel");
    else if (dtMbIdx == 1) { dtSound("dv1sel"); dtSpcEnter(0); }
    else if (dtMbIdx == 2) { dtSound("dv1sel"); dtSpcEnter(1); }
    else { dtSound("dv1sel"); dtEscapeFromBattle(); }
  }
}

// ---- obj_scan: 3-bit barcode sampling (Enter=A records 1, timeout 0) ----
int dtScMenu = 0, dtScBlink = 0, dtScPosX = 0, dtScLast = 0, dtScScan[3], dtScN = 0;
int dtScAl0 = 15, dtScAl1 = -1, dtScAl2 = -1, dtScAl3 = -1;
bool dtScLive = false;                  // control.config.scan
void dtScEnter(int lastMenu) {
  dtScMenu = 0; dtScBlink = 0; dtScPosX = 0; dtScLast = lastMenu;
  dtScScan[0] = dtScScan[1] = dtScScan[2] = 0; dtScN = 0;
  dtScAl0 = 15; dtScAl1 = dtScAl2 = dtScAl3 = -1;
  dtScLive = false;
  dtGo(DT_SCAN);
}
int dtScanId(const int* s) {            // [1,1,1]->0 [1,0,1]->1 [1,1,0]->2 [1,0,0]->3
  if (s[0] && s[1] && s[2]) return 0;
  if (s[0] && !s[1] && s[2]) return 1;
  if (s[0] && s[1] && !s[2]) return 2;
  return 3;
}
void dtScDispatch() {                   // Alarm_3
  if (dtScLast == 0) dtCcEnter(0);
  else if (dtScLast == 1) {
    dtBEnemyMove = dtFilterEnemyAttack(dtBEnemyMove);
    int move = dtChoose3(0, 2, 1);
    int id = dtScanId(dtScScan);
    if (id == 1 || id == 3) move = 1;
    else if (id == 2) move = 2;
    else if (id == 0) move = 0;
    if (dtBCtrlLevel - dt.level > 19) move = -1;
    dtBMineMove = move;
    dtAkEnter(true);
  } else if (dtScLast == 3) dtCcEnter(4);
  else if (dtScLast == 5) {             // GAME1: pattern -> move_scan_action
    int id = dtScanId(dtScScan);        // 0:[1,1,1] 1:[1,0,1] 2:[1,1,0] 3:[1,0,0]
    dtA1Enter();                        // GML creates the instance first, then
    if (id == 2) dtA1Scan = 2;          // assigns the global — order matters
    else if (id == 0) dtA1Scan = 0;
    else dtA1Scan = 1;                  // [1,0,1] / [1,0,0] / default
  }
}
void dtScTick() {
  if (dtScAl0 > 0 && --dtScAl0 == 0) {
    if (dtScMenu == 0) { dtScBlink = !dtScBlink; dtScAl0 = 15; }
    else if (dtScMenu == 1) { dtScMenu = 2; dtScAl0 = 30; }
    else if (dtScMenu == 2) { dtScMenu = 3; dtScAl0 = 3; }
    else {
      dtScPosX++; dtScAl0 = 2;
      if (dtScN == 3) {
        dtScAl1 = dtScAl2 = -1;
        if (dtScAl3 == -1) dtScAl3 = 30;
      }
    }
  }
  if (dtScAl1 > 0 && --dtScAl1 == 0) { dtScLive = true; dtScAl2 = 90; }
  if (dtScAl2 > 0 && --dtScAl2 == 0) {
    if (dtScLive) { dtScLive = false; dtScAl1 = 90; dtScScan[dtScN++] = 0; }
  }
  if (dtScAl3 > 0 && --dtScAl3 == 0) dtScDispatch();
}
void dtScKey(int vk) {
  if (vk == 37) {                                   // B-hold starts the scan
    if (dtScMenu == 0) { dtScLive = true; dtScMenu = 1; }
  } else if (vk == 39) {                            // Enter: record a 1-bit
    if (dtScMenu == 3 && dtScLive) {
      dtScLive = false; dtScAl1 = 90; dtScAl2 = -1;
      dtScScan[dtScN++] = 1;
    }
  } else if (vk == 38) {
    if (dtScMenu == 0) {
      dtSound("dv1cancel");
      if (dtScLast == 0) { dtMbEnter(); }
      else if (dtScLast == 1) { dtMcEnter(); }
      else if (dtScLast == 5) { dtU1Enter(); }   // GAME1: back to the move hint
      else { dtMsEnter(); dtMsIdx = 1; }
    }
  }
}
void dtScRender() {
  if (dtScMenu == 0) dtSpr("spr_scan_dtector", 0, 0, dtScBlink ? 0 : 1);
  else if (dtScMenu <= 2) dtSpr("spr_scan_dtector", 0, 0, 2);
  else {
    int scroll = dtScPosX % 64;
    dtSpr("spr_scan_dtector", 0, 0, 4);
    dtSpr("spr_scan_dtector", 0, scroll - 32, 3);
  }
}

// ---- obj_call_cost: dock summon costs call_power ----
int dtCcLast = 0, dtCcScan[3], dtCcSel = 32, dtCcAl0 = 60, dtCcAl1 = -1;
void dtCcEnter(int lastMenu) {
  dtCcLast = lastMenu;
  for (int i = 0; i < 3; i++) dtCcScan[i] = dtScScan[i];
  dtCcSel = 32; dtCcAl0 = 60; dtCcAl1 = -1;
  dtSound("dv1sel");
  dtGo(DT_CCALL);
}
void dtCcCostSpend() {                  // Alarm_0 last_menu 0/4 body
  int id = dtScanId(dtCcScan);
  int sel = dtBDock[id];
  if (sel == -1) sel = 32;
  if (sel != 32) {
    int8_t lv; memcpy_P(&lv, &dtDb[sel].lv, 1);
    int diff = lv - dt.level, cost = 4;
    if (diff <= -10) cost = 2; else if (diff <= -5) cost = 3;
    else if (diff <= 5) cost = 4; else if (diff <= 14) cost = 5; else cost = 6;
    if (cost > dtBCallPower + 2 || dtBCallPower == 0) { dtBCallPower -= 2; sel = 32; }
    else { dtBCallPower -= cost; dtBDock[id] = -1; }
  } else dtBCallPower -= 2;
  if (dtBCallPower < 0) dtBCallPower = 0;
  dtCcSel = sel;
}
void dtCcTick() {
  if (dtCcAl0 > 0 && --dtCcAl0 == 0) { dtSound("dv1sel"); dtCcAl1 = 60; }
  if (dtCcAl1 > 0 && --dtCcAl1 == 0) {   // GML Alarm_1: math + dispatch together
    if (dtCcLast == 1) dtBCallPower = dtBCallPower > 0 ? dtBCallPower - 1 : 0;
    else dtCcCostSpend();
    if (dtCcLast == 0) { dtBMine = dtCcSel; dtCdEnter(); }
    else if (dtCcLast == 1) dtEvoEnter();
    else { dtPcEnter(4); dtPcSel = dtCcSel; }
  }
}
void dtCcRender() { dtSpr("spr_battle_call_dtector", 0, 0, dtBCallPower); }

// ---- obj_call_digimon: dock summon animation ----
int dtCdCounter = 0, dtCdAlarm = 10;
void dtCdEnter() {
  dtCdCounter = 0; dtCdAlarm = 10;
  M5.Speaker.stop(); dtSound("dtsummon");
  dtGo(DT_CDIGI);
}
void dtCdTick() {
  if (--dtCdAlarm > 0) return;
  int c = dtCdCounter;
  if (c <= 15) dtCdAlarm = 15;
  else if (c == 16) dtCdAlarm = 30;
  else if (c == 17) dtCdAlarm = 60;
  else if (c == 18) dtCdAlarm = 30;
  else if (c == 19) dtCdAlarm = 30;
  else if (c == 20) dtCdAlarm = 90;
  else if (c == 21) {
    dtBMineHp = dtHp[dtBMine];
    int8_t lv; memcpy_P(&lv, &dtDb[dtBMine].lv, 1);
    dtBCtrlLevel = lv;
    dtMcEnter();
    return;
  }
  dtCdCounter++;
}
void dtCdRender() {
  int c = dtCdCounter;
  if (c <= 5) { if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 0); }
  else if (c <= 11) {
    if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 0);
    else dtSpr("spr_summon_dtector", 0, 0, 1);
  } else if (c <= 16) dtSpr("spr_summon_dtector", 0, 0, c % 3);
  else if (c == 17 || c == 19) {
    dtSpr(dtDbSpr(dtBMine), 3, 4, 0);
    dtSpr("spr_summon_dtector", 0, 0, 3);
  } else if (c == 18) dtSpr(dtDbSpr(dtBMine), 3, 4, 0);
  else if (c == 20) dtSpr(dtDbSpr(dtBMine), 3, 4, 2);
  else dtSpr(dtDbSpr(dtBMine), 3, 4, 0);
}

// ---- obj_menu_call: SCAN / EVO / DEPORT ----
int dtMcIdx = 0;
void dtMcEnter() { dtMcIdx = 0; dtGo(DT_MCALL); }
void dtMcKey(int vk) {
  if (vk == 40) {
    dtMcIdx++;
    if (dtMcIdx > 2 || dtBEvoTurn) dtMcIdx = 0;
    dtSound(dtBEvoTurn ? "dv1cancel" : "dv1sel");
  } else if (vk == 38) { dtSound("dv1sel"); dtChkEnter(1, dtMcIdx); }
  else if (vk == 39) {
    if (dtMcIdx == 0) { dtSound("dv1sel"); dtScEnter(1); }
    else if (dtMcIdx == 1 && dtBCallPower <= 0) dtSound("dv1cancel");
    else if (dtMcIdx == 1) { dtSound("dv1sel"); dtCcEnter(1); }
    else { dtSound("dv1sel"); dtDp2Enter(); }
  }
}

// ---- obj_menu_attack: ENERGY / CRUNCH / ABILITY + dpower charge ----
int dtMaMenu = 0, dtMaIdx = 0, dtMaCounter = 0, dtMaAlarm = -1;
void dtMaEnter() { dtMaMenu = 0; dtMaIdx = 0; dtMaCounter = 0; dtMaAlarm = -1; dtGo(DT_MATTACK); }
void dtMaTick() {
  if (dtMaAlarm > 0 && --dtMaAlarm == 0) {
    int c = dtMaCounter;
    if (c <= 12) { dtMaCounter++; dtMaAlarm = 15; }          // separate ifs in GML:
    if (dtMaCounter >= 13 && dtMaCounter <= 21) {            // 12->13->14 in one event
      if (dtMaCounter == 13) dtSound("dv1sel");
      else if (dtMaCounter == 17) {
        dtSound("dv1sel");
        dt.dpower -= dtDpowerCost();
        if (dt.dpower < 0) dt.dpower = 0;
      }
      dtMaCounter++; dtMaAlarm = 15;
    } else if (dtMaCounter == 22) {
      dtBEnemyMove = dtFilterEnemyAttack(dtBEnemyMove);
      dtBMineMove = dtMaIdx;             // 0=energy 1=crunch 2=ability
      dtAkEnter(true);
      return;
    }
  }
}
void dtMaKey(int vk) {
  if (vk == 39) { if (dtMaMenu == 0) { dtMaAlarm = 15; dtMaMenu = 1; } }
  else if (vk == 40) { if (dtMaMenu == 0) { dtSound("dv1sel"); dtMaIdx = (dtMaIdx + 1) % 3; } }
  else if (vk == 38) {                   // GML KeyRelease -> menu_spirit
    if (dtMaMenu == 0) { dtSound("dv1cancel"); dtMsEnter(); }
  }
}
void dtMaRender() {
  if (dtMaMenu == 0) dtSpr("spr_select_attack_dtector", 0, 0, dtMaIdx);
  else {
    int c = dtMaCounter;
    if (c <= 8) dtSpr("spr_spirit_power_dtector", 0, 0, c % 2 ? 0 : 1);
    else if (c <= 13) dtSpr("spr_spirit_power_dtector", 0, 0, c % 2 ? 2 : 3);
    else {
      dtSpr("spr_spirit_power_dtector", 0, 0, c % 2 ? 4 : 5);
      dtNum(dt.dpower, 23, 24, "spr_numbers_white");
    }
  }
}

// ---- obj_attack: launch + projectile flight ----
bool dtAkYour = true;
int dtAkAnim = 0, dtAkPos = 0, dtAkAl0 = 15, dtAkAl1 = -1;
void dtAkEnter(bool mine) {
  dtAkYour = mine; dtAkAnim = 0; dtAkPos = 0; dtAkAl0 = 15; dtAkAl1 = -1;
  dtGo(DT_ATTACK);
}
void dtAkTick() {
  if (dtAkAl0 > 0 && --dtAkAl0 == 0) {
    int move = dtAkYour ? dtBMineMove : dtBEnemyMove;
    if (dtAkAnim == 0) { dtAkAnim = 1; dtAkAl0 = 30; }
    else if (dtAkAnim == 1) {
      if (!(move == -1 && dtAkYour)) { M5.Speaker.stop(); dtSound("dtlaunch"); }
      dtAkAnim = 2; dtAkAl1 = 3;
    }
  }
  if (dtAkAl1 > 0 && --dtAkAl1 == 0) {
    dtAkAl1 = 3;
    if (dtAkYour) dtAkPos--; else dtAkPos++;
    if (abs(dtAkPos) == 32) {
      if (dtAkYour) dtAkEnter(false);    // fresh instance for the enemy shot
      else { dtCoEnter(); return; }
    }
  }
}
void dtAkRender() {
  int move = dtAkYour ? dtBMineMove : dtBEnemyMove;
  char spr[40];
  strcpy(spr, dtDbSpr(dtAkYour ? dtBMine : dtBEnemy));
  int en = dtAkYour ? dtEnergyIndex(dtMineEn()) : dtEnergyIndex(dtEn[dtBEnemy]);
  if (dtAkAnim == 0) {
    if (dtAkYour) dtSpr(spr, 3, 4, 0);
    else dtDbSprF(dtBEnemy, 27, 4, 0);
  } else if (dtAkAnim == 1) {
    if (dtAkYour) {
      if (move == -1) dtDbSprF(dtBMine, 27, 4, 0);
      else dtSpr(spr, 7, 4, 0);
    } else dtDbSprF(dtBEnemy, 23, 4, 0);
  } else {
    if (dtAkYour) {
      if (move == -1) {
        if ((abs(dtAkPos) / 11 % 2) == 0) dtDbSprF(dtBMine, 27, 4, 0);
        else dtSpr(spr, 3, 4, 0);
      } else if (move == 0) {
        dtSpr("spr_energy_dtector", 7 + dtAkPos, 4, en);
        dtSpr(spr, 7, 4, 1);
      } else if (move == 2) {
        dtSpr(spr, 7 + dtAkPos, 4, 3);
        dtSpr(spr, 7, 4, 1);
      } else {
        dtSpr(spr, 7, 4, 2);
        for (int p = 0; p >= dtAkPos * 4; p -= 4) dtSpr(spr, 7 + p, 4, 2);
      }
    } else if (move == 0) {
      dtSprF("spr_energy_dtector", 23 + dtAkPos, 4, en);
      dtDbSprF(dtBEnemy, 23, 4, 1);
    } else if (move == 2) {
      dtDbSprF(dtBEnemy, 23 + dtAkPos, 4, 3);
      dtDbSprF(dtBEnemy, 23, 4, 1);
    } else {
      dtDbSprF(dtBEnemy, 23, 4, 2);
      for (int p = 0; p <= dtAkPos * 4; p += 4) dtDbSprF(dtBEnemy, 23 + p, 4, 2);
    }
  }
}

// ---- obj_collision: judge same/triangle moves, sparks + tearing ----
int dtCoPos = 0, dtCoAl0 = 3;
void dtCoEnter() {
  dtBEvoTurn = false;
  dtCoPos = 0; dtCoAl0 = 3;
  M5.Speaker.stop(); dtSound("dtattravel");
  dtGo(DT_COLLISION);
}
void dtCoHit(bool victimMine) { dtHiEnter(victimMine); }
void dtCoTick() {
  if (--dtCoAl0 > 0) return;
  dtCoAl0 = 3;
  int mm = dtBMineMove, em = dtBEnemyMove, p = dtCoPos;
  bool same = mm != -1 && mm == em;
  if (same) {
    int mine = mm == 0 ? dtMineEn() : mm == 2 ? dtMineAb() : dtMineCr();
    int foe = em == 0 ? dtEn[dtBEnemy] : em == 2 ? dtAb[dtBEnemy] : dtCr[dtBEnemy];
    if (mine == foe && p == 30) { dtSrEnter(); return; }
    if (p == 60) { dtCoHit(mine < foe); return; }
  } else if (mm == -1) {
    if (p == 60) { dtCoHit(true); return; }
  } else if (p == 60) {                  // triangle: 2>1, 1>0, 0>2
    bool mineWins = (mm == 2 && em == 1) || (mm == 1 && em == 0) || (mm == 0 && em == 2);
    dtCoHit(!mineWins);
    return;
  }
  dtCoPos++;
}
void dtCoRender() {
  char mineSpr[40], foeSpr[40];
  strcpy(mineSpr, dtDbSpr(dtBMine)); strcpy(foeSpr, dtDbSpr(dtBEnemy));
  int p = dtCoPos;
  int mEn = dtEnergyIndex(dtMineEn()), eEn = dtEnergyIndex(dtEn[dtBEnemy]);
  if (dtBMineMove == 0) {
    bool blocked = (dtMineEn() <= dtEn[dtBEnemy] && dtBEnemyMove == 0) || dtBEnemyMove == 1;
    if (p >= 15 && p <= 16 && blocked) {
      dtSpr("spr_collision_dtector", 15, 8, 0);
      dtSpr("spr_collision_dtector", 15, 16, 0);
    } else if (!(p >= 16 && blocked)) dtSprF("spr_energy_dtector", 30 - p, 4, mEn);
  }
  if (dtBEnemyMove == 0) {
    bool blocked = (dtEn[dtBEnemy] <= dtMineEn() && dtBMineMove == 0) || dtBMineMove == 1;
    if (p >= 15 && p <= 16 && blocked) {
      dtSpr("spr_collision_dtector", 6, 8, 0);
      dtSpr("spr_collision_dtector", 6, 16, 0);
    } else if (!(p >= 16 && blocked)) dtSprF("spr_energy_dtector", p, 4, eEn);
  }
  if (dtBMineMove == 1) {
    if (p >= 14 && dtMineCr() <= dtCr[dtBEnemy] && dtBEnemyMove == 1)
      dtSpr(mineSpr, 27 - 12 + p - 15, 4, 2);
    else if (!(p >= 26 && dtBEnemyMove == 2))
      dtSpr(mineSpr, 27 - p, 4, 2);
  }
  if (dtBEnemyMove == 1) {
    if (p >= 14 && dtCr[dtBEnemy] <= dtMineCr() && dtBMineMove == 1)
      dtDbSprF(dtBEnemy, 12 - p + 15, 4, 2);
    else if (!(p >= 26 && dtBMineMove == 2))
      dtDbSprF(dtBEnemy, p, 4, 2);
  }
  if (dtBMineMove == 2) {
    if (p >= 15 && p <= 16 && dtMineAb() <= dtAb[dtBEnemy] && dtBEnemyMove == 2) {
      dtSpr("spr_collision_dtector", 15, 0, 0);
      dtSpr("spr_collision_dtector", 15, 8, 0);
      dtSpr("spr_collision_dtector", 15, 16, 0);
      dtSpr("spr_collision_dtector", 15, 24, 0);
    } else if (!(p >= 16 && dtMineAb() <= dtAb[dtBEnemy] && dtBEnemyMove == 2)) {
      if (p >= 14 && dtBEnemyMove == 0) {   // ability torn apart by energy
        dtSprBand(mineSpr, 27 - p, 4 - (p - 14) * 3, 3, 0, 12, false);
        dtSprBand(mineSpr, 27 - p, 4 + (p - 14) * 3 + 12, 3, 12, 12, false);
      } else dtSpr(mineSpr, 27 - p, 4, 3);
    }
  }
  if (dtBEnemyMove == 2) {
    if (p >= 15 && p <= 16 && dtAb[dtBEnemy] <= dtMineAb() && dtBMineMove == 2) {
      dtSpr("spr_collision_dtector", 6, 0, 0);
      dtSpr("spr_collision_dtector", 6, 8, 0);
      dtSpr("spr_collision_dtector", 6, 16, 0);
      dtSpr("spr_collision_dtector", 6, 24, 0);
    } else if (!(p >= 16 && dtAb[dtBEnemy] <= dtMineAb() && dtBMineMove == 2)) {
      if (p >= 14 && dtBMineMove == 0) {
        dtSprBand(foeSpr, p, 4 - (p - 14) * 3, 3, 0, 12, true);
        dtSprBand(foeSpr, p, 4 + (p - 14) * 3 + 12, 3, 12, 12, true);
      } else dtDbSprF(dtBEnemy, p, 4, 3);
    }
  }
}
// ---- obj_hit: victim flash + damage ----
bool dtHiYour = true, dtHiSound = true;
int dtHiAnim = 0, dtHiPos = 0, dtHiAl0 = -1, dtHiAl1 = 1;
void dtHiEnter(bool victimMine) {
  dtBEvoTurn = false;
  DtType t = dtDbType(dtBMine);
  if (t != DT_SPIRIT && t != DT_ANCIENT) { dt.dpower += 3; if (dt.dpower > 99) dt.dpower = 99; }
  dtHiYour = victimMine; dtHiAnim = 0; dtHiPos = 0; dtHiSound = true;
  dtHiAl0 = -1; dtHiAl1 = 1;
  dtGo(DT_HIT);
}
void dtHiTick() {
  if (dtHiAl1 > 0 && --dtHiAl1 == 0) {  // Alarm_1: first Alarm_0 delay
    if (dtHiYour) dtHiAl0 = dtBEnemyMove == 0 ? 30 : 3;
    else dtHiAl0 = dtBMineMove == 0 ? 30 : 3;
  }
  if (dtHiAl0 > 0 && --dtHiAl0 == 0) {
    int atk = dtHiYour ? dtBEnemyMove : dtBMineMove;      // attacker's move
    int def = dtHiYour ? dtBMineMove : dtBEnemyMove;      // victim's move
    if (dtHiAnim == 0) {
      if (atk == 1) {
        dtHiAl0 = 3;
        if (dtHiPos > 54) dtHiAnim = 1;
        dtHiPos++;
      } else if (atk == 0) { dtHiAl0 = 3; dtHiAnim = 1; dtHiPos = 56; }
      else {  // atk == 2
        if (def == 1) { dtHiAl0 = 30; dtHiAnim = 2; dtHiPos = 56; }
        else {
          dtHiAl0 = 3;
          if (dtHiPos > 54) { dtHiAnim = 2; dtHiAl0 = 30; }
          dtHiPos++;
        }
      }
    } else if (dtHiAnim == 1) {
      dtHiAl0 = 30;
      dtHiPos++;
      if (dtHiSound) { dtHiSound = false; M5.Speaker.stop(); dtSound("dtexplode"); }
      if (dtHiPos > 60) dtHiAnim = 2;
    } else {
      if (dtHiAnim == 3) dtSound("dv1sel");
      else if (dtHiAnim == 4) {
        dtSound("dv1sel");
        if (dtHiYour) {                   // mine takes the hit
          int eE = dtEn[dtBEnemy], aE = dtAb[dtBEnemy], cE = dtCr[dtBEnemy];
          if (dtDbType(dtBMine) == DT_ANCIENT) {   // ancient victim halves the shot
            eE = (eE + 1) / 2; aE = (aE + 1) / 2; cE = (cE + 1) / 2;
          }
          int dmg = dtBEnemyMove == 0 ? eE : dtBEnemyMove == 2 ? aE : cE;
          dtBMineHp -= dmg;
          if (dtBMineHp < 0) dtBMineHp = 0;
        } else {                           // enemy takes the hit
          int eM = dtMineEn(), aM = dtMineAb(), cM = dtMineCr();
          if (dtBEnemy == 130) {                    // lucemon cuts my stats
            eM = eM > 120 ? eM - 120 : 0; aM = aM > 120 ? aM - 120 : 0; cM = cM > 120 ? cM - 120 : 0;
          }
          int dmg = dtBMineMove == 0 ? eM : dtBMineMove == 2 ? aM : cM;
          dtBEnemyHp -= dmg;
          if (dtBEnemyHp < 0) dtBEnemyHp = 0;
        }
      } else if (dtHiAnim == 5) {
        dtBIncEn = dtBIncCr = dtBIncAb = 0;
        dtSrEnter();
        return;
      }
      dtHiAl0 = 60;
      dtHiAnim++;
    }
  }
}
void dtHiRender() {
  char vicSpr[40], atkSpr[40];
  strcpy(vicSpr, dtDbSpr(dtHiYour ? dtBMine : dtBEnemy));
  strcpy(atkSpr, dtDbSpr(dtHiYour ? dtBEnemy : dtBMine));
  int atk = dtHiYour ? dtBEnemyMove : dtBMineMove;
  bool vicLeft = dtHiYour;                // mine stands left, enemy right
  if (dtHiAnim == 0) {
    if (vicLeft) {                        // mine is the victim (stands left)
      if (atk == 1) dtSpr(vicSpr, dtHiPos - 24, 4, 2);
      else if (atk == 2) {
        if (dtHiPos < 28) dtSpr(vicSpr, 3, 4, 0);
        dtDbSprF(dtBEnemy, dtHiPos, 4, 3);
      } else dtSpr(vicSpr, 3, 4, 0);
    } else {                              // enemy is the victim (stands right)
      if (atk == 1) dtDbSprF(dtBEnemy, 54 - dtHiPos, 4, 2);
      else if (atk == 2) {
        dtDbSprF(dtBEnemy, 27, 4, 0);
        if (dtHiPos < 28) dtSpr(atkSpr, 30 - dtHiPos, 4, 3);
      } else dtDbSprF(dtBEnemy, 27, 4, 0);
    }
  } else if (dtHiAnim == 1) {
    dtSpr("spr_hit_dtector", 3, 4, (dtHiPos % 2) == 0);
  } else if (dtHiAnim == 2) {
    if (vicLeft) dtSpr(vicSpr, 3, 4, 0);
    else dtDbSprF(dtBEnemy, 27, 4, 0);
  } else {
    if (vicLeft) dtSpr(vicSpr, 3, 4, 0);
    else dtDbSprF(dtBEnemy, 27, 4, 0);
    if (dtHiAnim >= 3) dtBit(dtFind("spr_life_dtector"), 0, 0, 0, false, true);   // LIFE label punches through the sprite underneath
    if (dtHiAnim >= 4) dtNum(vicLeft ? dtBMineHp : dtBEnemyHp, 23, 24, "spr_numbers_white");
  }
}

// ---- obj_spirit_ready: turn hub ----
int dtSrCounter = 0, dtSrAl0 = 30, dtSrAl1 = -1, dtSrCost = 0;
bool dtSrDraw = false;
DtType dtSrType = DT_ROOKIE;
void dtSrEnter() {
  dtSrCounter = 0; dtSrAl0 = 30; dtSrAl1 = -1; dtSrDraw = false;
  dtSrType = dtDbType(dtBMine);
  dtSrCost = dtDpowerCost();
  if (dtSrType == DT_ANCIENT) dtSrCost = 20;
  if (dtBEnemyHp == 0 && dtSrType == DT_ANCIENT) dtSrCost = dtDpowerCost();
  if (dtSrCost > dt.dpower || (dtSrType == DT_ANCIENT && dtBEnemyHp > 0)) dtSrAl1 = 6;
  else dtSrDraw = true;
  dtGo(DT_SREADY);
  if (dtBEnemyHp == 0 && (dtBEnemy == 120 || dtBEnemy == 128)) dtEeEnter();
}
void dtSrTick() {
  if (dtSrAl0 > 0 && --dtSrAl0 == 0) {
    dtSrAl0 = 30;
    if (++dtSrCounter == 7) dtSrAl1 = 6;
  }
  if (dtSrAl1 > 0 && --dtSrAl1 == 0) {
    bool ended = dtBMineHp == 0 || dtBEnemyHp == 0;
    if ((dtSrType == DT_ANCIENT || dtSrType == DT_SPIRIT) && dtSrCost > dt.dpower) ended = true;
    if (dtSrType == DT_SPIRIT) { if (ended) dtSpoffEnter(false); else dtMsEnter(); }
    else if (dtSrType == DT_ANCIENT) {
      if (ended) dtDp2Enter();
      else { dtPcEnter(3); dtPcCost = dtSrCost; }
    } else { if (ended) dtDp2Enter(); else dtMcEnter(); }
  }
}
void dtSrRender() { if (dtSrDraw) dtSpr("spr_spirit_ready_dtector", 0, 0, (dtSrCounter % 2) == 0); }

// ---- obj_check: dpower display between menus ----
int dtChkLast = 0, dtChkImage = 0, dtChkCounter = 0, dtChkAl0 = 60;
void dtChkEnter(int lastMenu, int image) {
  dtChkLast = lastMenu; dtChkImage = image;
  dtChkCounter = 0; dtChkAl0 = 60;
  dtGo(DT_CHECKD);
}
void dtChkTick() {
  if (--dtChkAl0 > 0) return;
  dtChkAl0 = 120;
  dtChkCounter++;
  if (dtChkCounter == 1) dtSound("dv1sel");
  else if (dtChkCounter == 2) {
    if (dtChkLast == 0) { dtMbEnter(); dtMbIdx = dtChkImage; }
    else if (dtChkLast == 1) { dtMcEnter(); dtMcIdx = dtChkImage; }
    else { dtMsEnter(); dtMsIdx = dtChkImage; }
  }
}
void dtChkRender() {
  if (dtChkCounter == 0) dtSpr("spr_check_dtector", 0, 0, 0);
  else {
    dtSpr("spr_check_dtector", 0, 0, 1);
    dtNum(dt.dpower, 23, 24, "spr_numbers_white");
  }
}

// ---- obj_deport: battle-end dissolve ----
int dtDp2Display = 0, dtDp2Move = 0, dtDp2Al0 = 10;
void dtDp2Enter() {
  M5.Speaker.stop(); dtSound("dtdeport");
  dtDp2Display = 0; dtDp2Move = 0; dtDp2Al0 = 10;
  dtGo(DT_DEPORT);
}
void dtDp2Resolve() {                    // shared end-of-battle leveling (spirit_off too)
  if (dtBMineHp == 0) {
    dt.nextDown--;
    if (dt.nextDown == 0 && dt.level != 1) { dtClvlEnter(); }
    else { dtPosEnter(false, true); dt.distance += 500; }
  } else if (dtBEnemyHp == 0) {
    dt.nextUp--;
    if (dt.nextUp == 0 && dt.level != 99) { dtClvlEnter(); }
    else dtPosEnter(true, false);
  } else dtMbEnter();
  dtSaveNow();
}
void dtDp2Tick() {
  if (--dtDp2Al0 > 0) return;
  if (dtDp2Display < 5) { dtDp2Display++; dtDp2Al0 = 10; }
  else {
    dtDp2Move++; dtDp2Al0 = 3;
    if (dtDp2Move > 35) { dtDp2Resolve(); return; }
  }
}
void dtDp2Render() {
  if (dtDp2Display % 2) {                // sh_white_to_alpha == plain draw at 1bpp
    char spr[40]; strcpy(spr, dtDbSpr(dtBMine));
    dtSpr(spr, 3 - dtDp2Move, 4, 0);
    dtSpr(spr, 3 + dtDp2Move, 4, 0);
    dtSpr(spr, 3, 4 - dtDp2Move, 0);
    dtSpr(spr, 3, 4 + dtDp2Move, 0);
  }
}

// ---- obj_position: char walks back in (happy/sad handoff) ----
int dtPoCounter = 0, dtPoAl0 = 6;
bool dtPoHappy = false, dtPoSad = false;
void dtPosEnter(bool happy, bool sad) {
  dtPoHappy = happy; dtPoSad = sad;
  dtPoCounter = 0; dtPoAl0 = 6;
  dtGo(DT_POSITION);
}
void dtPoTick() {
  if (--dtPoAl0 > 0) return;
  dtPoAl0 = 6;
  if (dtPoCounter == 24) { dtGo(DT_WALK); dtWalkEnter2(dtPoHappy, dtPoSad); }
  else dtPoCounter++;
}
void dtPoRender() { dtPose(dt.cur, 0, 27 - dtPoCounter, 4, 0); }

// ---- obj_change_level ----
int dtClCounter = 0, dtClAl0 = 12, dtClDir = 2;
void dtLevelUp() {                       // level_up(control) + stat caps
  dt.nextUp = dt.nextDown = 5;
  dt.level++;
  static const uint8_t cap[6][4] = {{210,175,160,170},{210,160,160,185},{240,195,150,180},
                                    {185,150,190,165},{100,180,140,180},{110,185,160,160}};
  for (int i = 0; i < 6; i++)
    for (int s = 0; s < 4; s++) {
      dt.cs[i][s] += dtIrand(3) + 1;
      if (dt.cs[i][s] > cap[i][s]) dt.cs[i][s] = cap[i][s];
    }
  dtBuildStats();
}
void dtLevelDown() {                     // level_down(control)
  dt.nextUp = dt.nextDown = 5;
  dt.level--;
  for (int i = 0; i < 6; i++)
    for (int s = 0; s < 4; s++) {
      int v = (int)dt.cs[i][s] - dtIrand(3) + 1;
      dt.cs[i][s] = v > 0 ? v : 0;
    }
  dtBuildStats();
}
void dtClvlEnter() {
  dtClCounter = 0; dtClAl0 = 12; dtClDir = 2;
  if (dt.level == 99 && dt.nextUp == 0) dtClDir = 2;
  else if (dt.level == 1 && dt.nextDown == 0) dtClDir = 2;
  else if (dt.nextUp == 0) { dtLevelUp(); dtClDir = 0; M5.Speaker.stop(); dtSound("dtlvlup"); }
  else if (dt.nextDown == 0) { dtLevelDown(); dtClDir = 1; M5.Speaker.stop(); dtSound("dtlvldn"); }
  if (dtClDir == 2) { dtPosEnter(false, false); return; }
  dtGo(DT_CLVL);
}
void dtClvlTick() {
  if (--dtClAl0 > 0) return;
  dtClAl0 = 12;
  if (++dtClCounter > 14) dtPosEnter(dtClDir == 0, dtClDir == 1);
}
void dtClvlRender() {
  dtSpr("spr_object_dtector", 0, 0, dtClCounter);
  if (dtClDir == 0) dtSpr("spr_change_level_dtector", 0, 0, 0);
  else if (dtClDir == 1) dtSpr("spr_change_level_dtector", 0, 0, 1);
}

// ---- obj_evo: random in-battle evolution (menu_call EVO) ----
int dtEvoCounter = 0, dtEvoAlarm = 15;
void dtEvoEnter() {
  dtBEvoTurn = true;
  dtEvoCounter = 0; dtEvoAlarm = 15;
  M5.Speaker.stop(); dtSound("dtevo");
  dtGo(DT_EVO);
}
void dtEvoTick() {
  if (--dtEvoAlarm > 0) return;
  int c = dtEvoCounter;
  if (c <= 16) dtEvoAlarm = 15;
  else if (c == 17) dtEvoAlarm = 60;
  else if (c == 18) { dtMcEnter(); return; }
  if (c == 10) {
    int8_t evo = dtDbEvo(dtBMine);
    if (evo != -1 && dtIrand(100) > 50 && dt.dbUnlocked[evo]) {
      dtBMine = evo;
      dtBMineHp = dtHp[dtBMine];
    }
  }
  dtEvoCounter++;
}
void dtEvoRender() {
  int c = dtEvoCounter;
  char spr[40]; strcpy(spr, dtDbSpr(dtBMine));
  if (c <= 4) { dtSpr(spr, 3, 4, 0); if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 3); }
  else if (c <= 14) { if (c % 2) dtSpr(spr, 3, 4, 0); }
  else if (c == 16) { dtSpr(spr, 3, 4, 0); dtSpr("spr_summon_dtector", 0, 0, 3); }
  else dtSpr(spr, 3, 4, 0);
}

// ---- obj_evo_enemy: boss second form (120->121, 128->129) ----
int dtEeCounter = 0, dtEeAlarm = 10, dtEePosX = 0, dtEePosY = 0;
char dtEeOld[40] = "", dtEeNew[40] = "";
void dtEeEnter() {
  dtEeCounter = 0; dtEeAlarm = 10; dtEePosX = dtEePosY = 0;
  strcpy(dtEeOld, dtDbSpr(dtBEnemy));
  if (dtBEnemy == 120) dtBEnemy = 121;
  else if (dtBEnemy == 128) dtBEnemy = 129;
  strcpy(dtEeNew, dtDbSpr(dtBEnemy));
  dtBEnemyHp = dtHp[dtBEnemy];
  dtGo(DT_EVOEN);
}
void dtEeTick() {
  if (--dtEeAlarm > 0) return;
  int c = dtEeCounter;
  if (c <= 24) { if (c == 0) { M5.Speaker.stop(); dtSound("dtevoboss"); } dtEeAlarm = 6; dtEePosX++; }
  else if (c == 25) { dtEeAlarm = 6; dtEePosX = 0; }
  else if (c == 26) dtEeAlarm = 30;
  else if (c <= 30) dtEeAlarm = 12;
  else if (c == 31) dtEeAlarm = 6;
  else if (c <= 44) { dtEeAlarm = 6; dtEePosY -= 2; }
  else if (c <= 73) { dtEeAlarm = 6; dtEePosX--; }
  else if (c == 74) { dtEePosX = dtEePosY = 0; dtEeAlarm = 12; }
  else if (c == 75) dtEeAlarm = 12;
  else if (c <= 90) dtEeAlarm = 12;
  else if (c <= 102) dtEeAlarm = 6;
  else if (c == 103) dtEeAlarm = 60;
  else if (c == 104) { dtSrEnter(); return; }
  dtEeCounter++;
}
void dtEeRender() {
  int c = dtEeCounter;
  if (c <= 26) {
    dtSprF(dtEeOld, 27, 4, 0);
    dtSprF(dtEeOld, 27 - dtEePosX, 4, 0);
    dtSprF(dtEeOld, 27 + dtEePosX, 4, 0);
  } else if (c <= 31) { if (c % 2) dtSprF(dtEeOld, 27, 4, 0); }
  else if (c <= 44) dtSprF(dtEeOld, 27, 4 + dtEePosY, 0);
  else if (c <= 75) {
    dtSprF(dtEeNew, 27 - dtEePosX - 29, 4, 0);
    dtSprF(dtEeNew, 27 + dtEePosX + 29, 4, 0);
  } else if (c <= 86) { if (c % 2) dtSprF(dtEeNew, 27, 4, 0); }
  else dtSprF(dtEeNew, 27, 4, 0);
}

// ---- obj_spirit_check: dpower gate for spirit/call ----
int dtSpcLast = 0, dtSpcCounter = 0, dtSpcAl0 = 15;
bool dtSpcLow = false;
void dtSpcEnter(int lastMenu) {
  dtSpcLast = lastMenu; dtSpcCounter = 0; dtSpcAl0 = 15;
  dtSpcLow = dt.dpower < dtDpowerCost();
  dtGo(DT_SPCHECK);
}
void dtSpcTick() {
  if (--dtSpcAl0 > 0) return;
  dtSpcAl0 = 15;
  if (++dtSpcCounter > 9) {
    if (dtSpcLow) {
      if (dtSpcLast == 0) { dtMbEnter(); dtMbIdx = 1; }
      else if (dtSpcLast == 1) { dtMbEnter(); dtMbIdx = 2; }
      else { dtMsEnter(); dtMsIdx = 1; }
    } else {
      if (dtSpcLast == 0) dtSsEnter();
      else if (dtSpcLast == 1) { dtGo(DT_TEXT); dtTextEnter(2); }
      else dtMsEnter();
    }
  }
}
void dtSpcRender() {
  if (!dtSpcLow) {
    dtSpr("spr_spirit_power_dtector", 0, 0, dtSpcCounter % 2 ? 4 : 5);
    dtNum(dt.dpower, 23, 24, "spr_numbers_white");
  } else {
    if (dtSpcCounter <= 2) {
      dtSpr("spr_spirit_power_dtector", 0, 0, 4);
      dtNum(dt.dpower, 23, 24, "spr_numbers_white");
    } else dtSpr("spr_spirit_power_dtector", 0, 0, dtSpcCounter % 2 ? 2 : 6);
  }
}

// ---- obj_spirit_select: pick an obtained spirit ----
int dtSsCur = 0;
void dtSsEnter() {
  dtSsCur = dt.cur * 2;
  for (int i = 0; i < 12 && !dtBSpirits[dtSsCur]; i++) dtSsCur = (dtSsCur + 1) % 12;
  dtGo(DT_SPSEL);
}
void dtSsKey(int vk) {
  if (vk == 40) {
    dtSound("dv1sel");
    dtSsCur = (dtSsCur + 1) % 12;
    for (int i = 0; i < 12 && !dtBSpirits[dtSsCur]; i++) dtSsCur = (dtSsCur + 1) % 12;
  } else if (vk == 39) {
    if (!dt.charParty[dtSsCur / 2]) dtSound("dv1cancel");
    else if (dtBSpirits[dtSsCur]) { dtSound("dv1sel"); dtSpEnter(dtSsCur); }
    else dtSound("dv1cancel");
  } else if (vk == 38) {
    dtSound("dv1cancel");
    dtMbEnter(); dtMbIdx = 1;
  }
}
void dtSsRender() {
  dtSpr("spr_sel_dtector", 0, 0, 0);
  dtSpr("spr_spirits_dtector", 3, 0, dtSsCur);
  dtSpr("spr_type_dtector", 0, 25, dtSsCur / 2);
}

// ---- obj_spirit: spirit transform (199 counters) ----
int dtSpCounter = 0, dtSpAlarm = 30, dtSpSel = 0, dtSpMainChar = 0, dtSpNewChar = 0, dtSpEvo = 100;
void dtSpEnter(int sel) {
  dtSpSel = sel; dtSpMainChar = dt.cur; dtSpNewChar = sel / 2; dtSpEvo = 100 + sel;
  dtSpCounter = 0; dtSpAlarm = 30;
  dtGo(DT_SPIRITX);
}
void dtSpFirst() {                       // Alarm_0 counter==0 init block
  dtBSpirits[dtSpSel] = false;
  dtBMine = dtSpEvo;
  dtBMineHp = dtHp[dtBMine];
  int8_t lv; memcpy_P(&lv, &dtDb[dtBMine].lv, 1);
  dtBCtrlLevel = lv;
  if (dtSpNewChar == dtSpMainChar) dtSpCounter = 61;
}
void dtSpTick() {
  if (--dtSpAlarm > 0) return;
  int c = dtSpCounter;
  if (c == 0) { dtSpFirst(); dtSound("dtswaphar"); c = dtSpCounter; }
  if (c >= 0 && c <= 30) { dtSpCounter++; dtSpAlarm = 3; }
  else if (c <= 60) { dtSpCounter++; dtSpAlarm = 3; }
  else if (c == 61) { dtSound("dtevospr"); dtSpCounter++; dtSpAlarm = 15; }
  else if (c <= 68) { dtSpCounter++; dtSpAlarm = 15; }
  else if (c <= 72) { dtSpCounter++; dtSpAlarm = c + 1 == 72 ? 45 : 15; }
  else if (c <= 76) { dtSpCounter++; dtSpAlarm = 15; }
  else if (c == 77) { dtSpCounter++; dtSpAlarm = 30; }
  else if (c <= 109) { dtSpCounter++; dtSpAlarm = 6; }
  else if (c == 110) { dtSpCounter++; dtSpAlarm = 3; }
  else if (c <= 142) { dtSpCounter++; dtSpAlarm = 3; }
  else if (c == 143) { dtSpCounter++; dtSpAlarm = 15; }
  else if (c <= 150) { dtSpCounter++; dtSpAlarm = 15; }
  else if (c <= 157) { dtSpCounter++; dtSpAlarm = 15; }
  else if (c <= 161) { dtSpCounter++; dtSpAlarm = 15; }
  else if (c == 162) { dtSpCounter++; dtSpAlarm = 60; }
  else if (c <= 194) { dtSpCounter++; dtSpAlarm = 6; }
  else if (c <= 198) { dtSpCounter++; dtSpAlarm = 30; }
  else if (c == 199) { dtMsEnter(); return; }
}
void dtSpRender() {
  int c = dtSpCounter;
  char evoSpr[40]; strcpy(evoSpr, dtDbSpr(dtSpEvo));
  if (c == 0) dtPose(dtSpMainChar, 0, 3, 4, 0);
  else if (c <= 30) dtPoseF(dtSpMainChar, 0, 27 - c, 4, 0);
  else if (c <= 61) dtPose(dtSpNewChar, 0, 64 - c, 4, 0);
  else if (c <= 68) {
    dtPose(dtSpNewChar, 0, 3, 4, 0);
    if ((c % 2) == 0) dtSpr("spr_summon_dtector", 0, 0, 5);
  } else if (c <= 72) {
    dtPose(dtSpNewChar, 5, 3, 4, 0);
    if ((c % 2) == 0) dtSpr("spr_summon_dtector", 0, 0, 5);
  } else if (c <= 77) {
    if (c % 2) dtSpr("spr_spirits_dtector", 3, 4, dtSpSel);
  } else if (c <= 110) {
    dtSpr("spr_spirits_dtector", 3 - (c - 78), 4, dtSpSel);
    dtSpr("spr_spirits_dtector", 3 + (c - 78), 4, dtSpSel);
    dtSpr("spr_spirits_dtector", 3, 4 - (c - 78), dtSpSel);
    dtSpr("spr_spirits_dtector", 3, 4 + (c - 78), dtSpSel);
  } else if (c <= 143) dtPose(dtSpNewChar, 0, 3, 36 - (c - 111) * 2, 0);
  else if (c <= 150) {
    if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 0);
    else dtSpr("spr_summon_dtector", 0, 0, 2);
  } else if (c <= 162) {
    if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 0);
    else { dtSpr("spr_summon_dtector", 0, 0, 0); dtSpr(evoSpr, 3, 4, 4); }
  } else if (c <= 196) {
    dtSpr(evoSpr, 3, 4, 0);
    dtSpr("spr_catch_dtector", 0, 32 - (c - 163) * 2, 0);
  } else if (c == 197) dtSpr(evoSpr, 3, 4, 1);
  else dtSpr(evoSpr, 3, 4, 0);
}

// ---- obj_menu_spirit: ATTACK / SCAN / SPIRIT OFF / ESCAPE ----
int dtMsIdx = 0;
void dtMsEnter() {
  if (dt.dpower < dtDpowerCost()) { dtSpoffEnter(false); return; }
  dtMsIdx = 0;
  dtGo(DT_MSPIRIT);
}
void dtMsKey(int vk) {
  if (vk == 40) {
    dtMsIdx++;
    if (dtMsIdx > 3 || dtBEvoTurn) dtMsIdx = 0;
    dtSound(dtBEvoTurn ? "dv1cancel" : "dv1sel");
  } else if (vk == 38) { dtSound("dv1sel"); dtChkEnter(2, dtMsIdx); }
  else if (vk == 39) {
    if (dtMsIdx == 0) { dtSound("dv1sel"); dtMaEnter(); }
    else if (dtMsIdx == 1) { dtSound("dv1sel"); dtScEnter(3); }
    else if (dtMsIdx == 2) { dtSound("dv1sel"); dtSpoffEnter(false); }
    else { dt.finishBattleEvent = false; dtSound("dv1sel"); dtSpoffEnter(true); }
  }
}

// ---- obj_spirit_off: revert to char ----
int dtSoCounter = 0, dtSoAlarm = 6, dtSoChar = 0;
bool dtSoEscape = false;
void dtSpoffEnter(bool escape) {
  M5.Speaker.stop(); dtSound("dtspoff");
  dtSoEscape = escape; dtSoCounter = 0; dtSoAlarm = 6;
  dtSoChar = 0;
  if (dtBMine == 100 || dtBMine == 101) dtSoChar = 0;
  else if (dtBMine == 102 || dtBMine == 103) dtSoChar = 1;
  else if (dtBMine == 104 || dtBMine == 105) dtSoChar = 2;
  else if (dtBMine == 106 || dtBMine == 7) dtSoChar = 3;    // GML typo: 7 not 107
  else if (dtBMine == 108 || dtBMine == 109) dtSoChar = 4;
  else if (dtBMine == 110 || dtBMine == 111) dtSoChar = 5;
  dtGo(DT_SPOFF);
}
void dtSoTick() {
  if (--dtSoAlarm > 0) return;
  int c = dtSoCounter;
  if (c <= 16) { dtSoCounter++; dtSoAlarm = 6; }
  else if (c <= 30) { dtSoCounter++; dtSoAlarm = 15; }
  else if (c <= 33) { dtSoCounter++; dtSoAlarm = 60; }
  else if (c == 34) { dtSoCounter++; dtSoAlarm = 60; }
  if (dtSoCounter == 35) {               // resolves in the same fire as 34->35
    if (dtBMineHp == 0) dtDp2Resolve();
    else if (dtBEnemyHp == 0) dtDp2Resolve();
    else if (dtSoEscape) {
      dt.finishBattleEvent = false;
      int r = dt.distance == 0 ? 100 : dtIrand(100);
      if (30 > r) dtPosEnter(true, false);
      else { dtPosEnter(false, true); dt.distance += 500; }
      dtSaveNow();
    } else dtMbEnter();
  }
}
void dtSoRender() {
  int c = dtSoCounter;
  char spr[40]; strcpy(spr, dtDbSpr(dtBMine));
  if (c <= 16) {
    dtSpr(spr, 3, 4 - c, 0);
    dtSpr(spr, 3, 4 + c, 0);
  } else if (c <= 21) {
    if (c % 2) { dtSpr(spr, 3, 4 - 16, 0); dtSpr(spr, 3, 4 + 16, 0); }
  } else if (c <= 26) {
    if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 5);
  } else if (c <= 31) {
    dtPose(dtSoChar, 0, 3, 4, 0);
    if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 5);
  } else if (c == 32) dtPose(dtSoChar, 0, 3, 4, 0);
  else if (c == 33) {
    dtPose(dtSoChar, 4, 3, 4, 0);
    if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 5);
  } else dtPose(dtSoChar, 4, 3, 4, 1);
}

// ---- obj_spirit_power_reduce: dpower drain + dispatch ----
int dtPcLast = -4, dtPcCounter = 0, dtPcAl0 = 15, dtPcSel = 32, dtPcCost = 0, dtPcStart = 0;
char dtPcCompose[6] = "";
DtType dtPcType = DT_ROOKIE;
bool dtCanEvolveIntoSpirit(int id) {     // can_evolve_into_spirit(id, char_party)
  int p = (id - 100) / 2;
  return id >= 100 && id <= 111 && dt.charParty[p];
}
bool dtCanEvolveIntoAncient(int id) {    // can_evolve_into_ancient(id, obtained, party)
  if (id < 122 || id > 127) return false;
  if (id == 127) return false;           // GML reads party[10] (out of range) -> never
  int g = (id - 122) * 2;
  return dt.charParty[id - 122] && dt.spiritsObtained[g] && dt.spiritsObtained[g + 1];
}
int dtSpiritFromDigimon(int id) {        // fun_calculate_spirit_from_digimon (101/103 missing in GML)
  switch (id) {
    case 100: return 0; case 102: return 2; case 106: return 6; case 104: return 4;
    case 108: return 8; case 110: return 10; case 107: return 7; case 105: return 5;
    case 109: return 9; case 111: return 11; default: return -1;
  }
}
void dtPcEnter(int lastMenu) {
  dtPcLast = lastMenu;
  dtPcCompose[0] = 0;
  dtPcCost = dtDpowerCost();
  dtPcSel = 32; dtPcType = DT_ROOKIE;
  dtPcCounter = 0; dtPcAl0 = 15;
  dtPcStart = dt.dpower;
  dtGo(DT_POWCUT);
}
void dtPcSetCompose(const char* code) { strncpy(dtPcCompose, code, 5); dtPcCompose[5] = 0; }
void dtPcDispatch() {
  if (dtPcLast == 2) {
    int sp = dtSpiritFromDigimon(dtPcSel);
    if (dtPcType == DT_SPIRIT && dtCanEvolveIntoSpirit(dtPcSel) && sp >= 0) dtSpEnter(sp);
    else if (dtPcType == DT_SPIRIT) { dtBMine = 32; dtCdEnter(); }
    else if (dtPcType == DT_ANCIENT && dtPcStart == 99 && dtCanEvolveIntoAncient(dtPcSel)) {
      dtBMine = dtPcSel; dtAeEnter();
    } else if (dtPcType == DT_ANCIENT) { dtBMine = 32; dtCdEnter(); }
    else { dtBMine = dtPcSel; dtCdEnter(); }
  } else if (dtPcLast == 3) {
    dtBEnemyMove = dtFilterEnemyAttack(dtBEnemyMove);
    dtBMineMove = dtChoose3(0, 2, 1);
    dtAkEnter(true);
  } else if (dtPcLast == 4) {
    int8_t lv; memcpy_P(&lv, &dtDb[dtPcSel].lv, 1);
    int diff = dt.level - lv;
    bool fail = !(dtIrand(100) < 50 + diff);
    dtDpwEnter(fail, dtPcSel);
  }
}
void dtPcTick() {
  if (--dtPcAl0 > 0) return;
  int c = dtPcCounter;
  if (c <= 12) {
    if (c == 0 && dtPcCompose[0]) {      // resolve the entered code
      for (int i = 0; i < 141; i++) {
        char code[6]; strncpy_P(code, dtDb[i].code, 5); code[5] = 0;
        if (!strcmp(dtPcCompose, code)) { dtPcSel = i; break; }
      }
      dtPcType = dtDbType(dtPcSel);
    }
    dtPcCounter++; dtPcAl0 = 15;
  }
  if (dtPcCounter >= 13 && dtPcCounter <= 21) {   // separate ifs in GML: 12->13->14
    if (dtPcCounter == 13) dtSound("dv1sel");
    else if (dtPcCounter == 17) {
      dtSound("dv1sel");
      dt.dpower -= dtPcType == DT_ANCIENT ? 20 : dtPcCost;
      if (dt.dpower < 0) dt.dpower = 0;
    }
    dtPcCounter++; dtPcAl0 = 15;
  } else if (dtPcCounter == 22) dtPcDispatch();
}
void dtPcRender() {
  int c = dtPcCounter;
  if (c <= 8) dtSpr("spr_spirit_power_dtector", 0, 0, c % 2 ? 0 : 1);
  else if (c <= 13) dtSpr("spr_spirit_power_dtector", 0, 0, c % 2 ? 2 : 3);
  else {
    dtSpr("spr_spirit_power_dtector", 0, 0, c % 2 ? 4 : 5);
    dtNum(dt.dpower, 23, 24, "spr_numbers_white");
  }
}

// ---- obj_ancient_evo: 122..127 awakening ----
int dtAeCounter = 0, dtAeAlarm = 3, dtAeChar = 0, dtAeId = 122, dtAeReq0 = 0, dtAeReq1 = 1;
void dtAeEnter() {
  dtAeId = dtBMine;
  dtAeChar = dtAeId - 122;
  dtAeReq0 = (dtAeId - 122) * 2; dtAeReq1 = dtAeReq0 + 1;
  dtAeCounter = 0; dtAeAlarm = 3;
  M5.Speaker.stop(); dtSound("dtevoanc");
  dtGo(DT_AEVO);
}
void dtAeTick() {
  if (--dtAeAlarm > 0) return;
  int c = dtAeCounter;
  if (c <= 27) dtAeAlarm = 2;
  else if (c == 28) dtAeAlarm = 6;
  else if (c <= 34) dtAeAlarm = 6;
  else if (c == 35) dtAeAlarm = 2;
  else if (c <= 64) dtAeAlarm = 2;
  else if (c <= 92) dtAeAlarm = 2;
  else if (c == 93) dtAeAlarm = 6;
  else if (c <= 99) dtAeAlarm = 6;
  else if (c == 100) dtAeAlarm = 2;
  else if (c <= 128) dtAeAlarm = 2;
  else if (c == 129) dtAeAlarm = 15;
  else if (c <= 135) dtAeAlarm = 15;
  else if (c == 136) dtAeAlarm = 60;
  else if (c == 137) dtAeAlarm = 15;
  else if (c <= 143) dtAeAlarm = 15;
  else if (c == 144 || c == 145) dtAeAlarm = 30;
  else if (c == 146) dtAeAlarm = 15;
  else if (c <= 153) dtAeAlarm = 15;
  else if (c == 154) dtAeAlarm = 15;
  else if (c <= 161) dtAeAlarm = 15;
  else if (c <= 165) dtAeAlarm = 15;
  else if (c <= 170) dtAeAlarm = 30;
  else if (c == 171) {
    dtBEnemyMove = dtFilterEnemyAttack(dtBEnemyMove);
    dtBMineMove = dtChoose3(0, 2, 1);
    dtBMineHp = dtHp[dtBMine];
    dtAkEnter(true);
    return;
  }
  dtAeCounter++;
}
void dtAeRender() {
  int c = dtAeCounter;
  char digSpr[40]; strcpy(digSpr, dtDbSpr(dtAeId));
  if (c <= 28) dtSpr("spr_spirits_dtector", 3, 32 - c, dtAeReq0);
  else if (c <= 35) {
    dtSpr("spr_spirits_dtector", 3, 4, dtAeReq0);
    if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 5);
  } else if (c <= 64) dtSpr("spr_spirits_dtector", 3, 4 - (c - 36), dtAeReq0);
  else if (c <= 93) dtSpr("spr_spirits_dtector", 3, 32 - (c - 65), dtAeReq1);
  else if (c <= 100) {
    dtSpr("spr_spirits_dtector", 3, 4, dtAeReq1);
    if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 5);
  } else if (c <= 129) dtSpr("spr_spirits_dtector", 3, 4 - (c - 101), dtAeReq1);
  else if (c <= 136) {
    dtSpr("spr_ancient_dtector", 0, 0, c % 2 ? 0 : 1);
    dtSpr("spr_ancient_cover_dtector", 0, 0, 0);
  } else if (c == 137) dtPose(dtAeChar, 0, 3, 4, 0);
  else if (c <= 144) {
    dtSpr("spr_ancient_dtector", 0, 0, c % 2 ? 0 : 1);
    dtSpr("spr_ancient_cover_dtector", 0, 0, 0);
  } else if (c == 145) dtPose(dtAeChar, 0, 3, 4, 0);
  else if (c == 146) dtPose(dtAeChar, 5, 3, 4, 0);
  else if (c <= 154) {
    dtSpr("spr_ancient_dtector", 0, 0, c % 2 ? 0 : 1);
    dtSpr("spr_ancient_cover_dtector", 0, 0, (c - 147) / 2);
  } else if (c <= 161) {
    if (c % 2) dtSpr("spr_ancient_cover_dtector", 0, 0, 3);
  } else if (c <= 166) { if (c % 2) dtSpr(digSpr, 3, 4, 0); }
  else if (c == 167) dtSpr(digSpr, 3, 4, 0);
  else if (c == 168) dtSpr(digSpr, 3, 4, 1);
  else dtSpr(digSpr, 3, 4, 0);
}

// ---- obj_digipower: stat-boost ritual (code-entered digimon) ----
bool dtDpwFail = true;
int dtDpwCounter = 0, dtDpwAlarm = 6, dtDpwSel = 32, dtDpwSpirit = 100;
void dtDpwEnter(bool fail, int sel) {
  dtDpwFail = fail; dtDpwCounter = 0; dtDpwAlarm = 6;
  dtDpwSel = sel; dtDpwSpirit = dtBMine;
  dtGo(DT_DPOWER);
}
void dtDpwTick() {
  if (--dtDpwAlarm > 0) return;
  int c = dtDpwCounter;
  if (dtDpwFail) {
    if (c == 0) { M5.Speaker.stop(); dtSound("dtdpfail"); dtDpwCounter++; dtDpwAlarm = 6; }
    else if (c == 1) { dtDpwCounter++; dtDpwAlarm = 30; }
    else if (c <= 3) { dtDpwCounter++; dtDpwAlarm = 6; }
    else if (c == 4 || c == 5) { dtDpwCounter++; dtDpwAlarm = 30; }
    else if (c <= 8) { dtDpwCounter++; dtDpwAlarm = 30; }
    else if (c == 9) { dtDpwCounter++; dtDpwAlarm = 15; }
    else if (c <= 17) { dtDpwCounter++; dtDpwAlarm = 15; }
    else if (c == 18) { dtDpwCounter++; dtDpwAlarm = 90; }
    else if (c == 19) { dtBEvoTurn = true; dtMsEnter(); }
  } else {
    if (c == 0) { M5.Speaker.stop(); dtSound("dtdpwin"); dtDpwCounter++; dtDpwAlarm = 6; }
    else if (c == 1) { dtDpwCounter++; dtDpwAlarm = 30; }
    else if (c <= 3) { dtDpwCounter++; dtDpwAlarm = 6; }
    else if (c == 4) { dtDpwCounter++; dtDpwAlarm = 30; }
    else if (c <= 70) { dtDpwCounter++; dtDpwAlarm = 5; }
    else if (c <= 134) { dtDpwCounter++; dtDpwAlarm = 3; }
    else if (c == 135) { dtDpwCounter++; dtDpwAlarm = 15; }
    else if (c <= 141) { dtDpwCounter++; dtDpwAlarm = 15; }
    else if (c == 142) { dtDpwCounter++; dtDpwAlarm = 90; }
    else if (c == 143) {
      dtBIncAb = dtAb[dtDpwSel]; dtBIncEn = dtEn[dtDpwSel]; dtBIncCr = dtCr[dtDpwSel];
      dtBEvoTurn = true;
      dtMsEnter();
    }
  }
}
void dtDpwRender() {
  int c = dtDpwCounter;
  char digSpr[40], spiritSpr[40];
  strcpy(digSpr, dtDbSpr(dtDpwSel));
  int sp = (dtDpwSpirit >= 0 && dtDpwSpirit < 141) ? dtDpwSpirit : 32;
  strcpy(spiritSpr, dtDbSpr(sp));
  if (dtDpwFail) {
    if (c == 0 || c == 3) dtSpr("spr_summon_dtector", 0, 0, 1);
    else if (c == 1 || c == 4) dtSpr("spr_summon_dtector", 0, 0, 2);
    else if (c == 2 || c == 5) dtSpr(digSpr, 3, 4, 0);
    else if (c % 2) dtSpr(digSpr, 3, 4, 0);       // 6..18
  } else {
    if (c == 0 || c == 3) dtSpr("spr_summon_dtector", 0, 0, 1);
    else if (c == 1 || c == 4) dtSpr("spr_summon_dtector", 0, 0, 2);
    else if (c == 2 || c == 5) dtSpr(digSpr, 3, 4, 0);
    else if (c <= 38) {
      dtSpr(digSpr, 3, 4, 0);
      dtSpr("spr_catch_dtector", 0, c - 38, 1);
    } else if (c <= 70) dtSpr("spr_catch_dtector", 0, c - 38, 1);
    else if (c <= 134) {
      dtSpr(spiritSpr, 3, 4, 0);
      dtSpr("spr_catch_dtector", 0, 32 - (c - 71), 0);
    } else {
      dtSpr(spiritSpr, 3, 4, 0);
      if ((c % 2) == 0) dtSpr("spr_summon_dtector", 0, 0, 5);
    }
  }
}

// ---- obj_catch: capture animation + dock assign ----
int dtCaCounter = 0, dtCaAlarm = 3;
int dtCaLast = 0;                     // obj_catch last_menu: 0=battle 1=TV 2=GAME1
void dtCaEnter(int last) {
  dtCaCounter = 0; dtCaAlarm = 3; dtCaLast = last;
  M5.Speaker.stop(); dtSound("dtcatch");
  dtGo(DT_CATCH);
}
void dtCaTick() {
  if (--dtCaAlarm > 0) return;
  int c = dtCaCounter;
  if (c <= 65) { dtCaCounter++; dtCaAlarm = 3; }
  else if (c == 66) { dtCaCounter++; dtCaAlarm = 20; }
  else if (c <= 74) { dtCaCounter++; dtCaAlarm = 20; }
  else if (c == 75) {
    if (!dt.dbUnlocked[dtBEnemy]) {
      dt.dbUnlocked[dtBEnemy] = true;
      for (int i = 0; i < 4; i++) if (dt.docks[i] == -1) { dt.docks[i] = dtBEnemy; break; }
    }
    if (dtCaLast == 1) {                       // TV exit: char happy
      dt.finishBattleEvent = false;
      dtGo(DT_WALK); dtWalkEnter2(true, false); dtSaveNow();
    } else if (dtCaLast == 2) {                // GAME1 exit: char happy + swap menu
      dt.finishBattleEvent = false; dtWalkSwap = 1;
      dtGo(DT_WALK); dtWalkEnter2(true, false); dtSaveNow();
    } else if (dt.distance != 0) { dtGo(DT_WALK); dtWalkEnter2(false, false); dtSaveNow(); }
    else dtMapSwapEnter();
    return;
  }
}
void dtCaRender() {
  int c = dtCaCounter;
  char spr[40]; strcpy(spr, dtDbSpr(dtBEnemy));
  if (c <= 32) {
    dtSpr(spr, 3, 4, 0);
    dtSpr("spr_catch_dtector", 0, 32 - c, 0);
  } else if (c <= 65) {
    dtSpr(spr, 3, 36 - c, 0);
    dtSpr("spr_catch_dtector", 0, 32 - c, 0);
  } else {
    if (c % 2) dtSpr("spr_dtector_catch_dtector", 0, 0, 0);
    dtSpr("spr_dtector_catch_dtector", 0, 0, 1);
  }
}

// ---- obj_boss_catch: random reward reveal, then catch ----
int dtBcCounter = 0, dtBcAlarm = 6, dtBcCatch = 0;
void dtBcEnter() {
  dtBcCounter = 0; dtBcAlarm = 6;
  do {                                   // GML re-rolls (with its irandom(141) overflow clamped)
    dtBcCatch = dtIrand(140);
  } while (dtDbType(dtBcCatch) == DT_SPIRIT || dtDbType(dtBcCatch) == DT_BOSS ||
           dtDbType(dtBcCatch) == DT_ANCIENT || dtDbType(dtBcCatch) == DT_FINALBOSS ||
           dtBcCatch == 96 || dtBcCatch == 97 || dtBcCatch == 98 || dtBcCatch == 99);
  dtBEnemy = dtBcCatch;
  dtGo(DT_BCATCH);
}
void dtBcTick() {
  if (--dtBcAlarm > 0) return;
  int c = dtBcCounter;
  if (c <= 31) { dtBcCounter++; dtBcAlarm = 6; }
  else if (c == 32) { dtBcCounter++; dtBcAlarm = 60; }
  else if (c <= 40) { dtBcCounter++; dtBcAlarm = 20; }
  else if (c == 41 || c == 42) { dtBcCounter++; dtBcAlarm = 60; }
  else if (c == 43) { dtCaEnter(); return; }
}
void dtBcRender() {
  int c = dtBcCounter;
  char spr[40]; strcpy(spr, dtDbSpr(dtBcCatch));
  if (c <= 32) {
    if (c % 2) dtSpr("spr_capture_ball_dtector", 0, c - 32, 0);
    else dtDbSprF(dtBcCatch, 27, c - 28, 0);
  } else if (c == 33) {
    dtDbSprF(dtBcCatch, 27, 4, 0);
    dtSpr("spr_capture_ball_dtector", 0, 0, 0);
  } else if (c <= 42) {
    dtDbSprF(dtBcCatch, 27, 4, 0);
    if (c % 2) dtSpr("spr_capture_ball_dtector", 0, 0, 0);
  } else dtSpr(spr, 3, 4, 0);
}

// ---- obj_recover_spirit: lost spirit restored ----
int dtRsCounter = 0, dtRsAlarm = 5, dtRsId = 0;
void dtRsEnter(int id) {
  dtRsId = id; dtRsCounter = 0; dtRsAlarm = 5;
  dtGo(DT_RSPIRIT);
}
void dtRsTick() {
  if (--dtRsAlarm > 0) return;
  int c = dtRsCounter;
  if (c <= 27) { dtRsCounter++; dtRsAlarm = 5; }
  else if (c == 28) { dtRsCounter++; dtRsAlarm = 120; }
  else if (c == 29) {
    dt.spiritsObtained[dtRsId] = dt.spiritsUnlocked[dtRsId] = true;
    if (dt.distance == 0) dtMapSwapEnter();
    else { dtGo(DT_WALK); dtWalkEnter2(false, false); }
    dtSaveNow();
  }
}
void dtRsRender() {
  dtSpr("spr_spirit_stand_dtector", 0, 0, 0);
  if (dtRsCounter <= 27) dtSprF("spr_spirits_dtector", 27, dtRsCounter - 24, dtRsId);
  else dtSprF("spr_spirits_dtector", 27, 4, dtRsId);
}

// ---- obj_map_swap: boss cleared, move to the next area ----
void dtMapSwapEnter() {                  // obj_map_swap_dtector (instant) + obj_map params
  dt.areaStatus[dt.area] = true;
  bool allDone = true;
  for (int i = 0; i < 12; i++) if (!dt.areaStatus[i]) allDone = false;
  dtSaveNow();
  if (allDone) {                         // obj_map5_swap (animation stage 4): area 12 opens
    dt.area = 12;
    dt.distance = pgm_read_word(&dtAreaDistance[12]);
    dtSaveNow();
    dtGo(DT_WALK); dtWalkEnter2(false, false);
    return;
  }
  int oldArea = dt.area;
  int g = oldArea / 3 * 3;
  bool grp = dt.areaStatus[g] && dt.areaStatus[g + 1] && dt.areaStatus[g + 2];
  dtGo(DT_MAP); dtMapEnter();
  if (grp) {                             // whole group cleared -> next map group
    static const uint8_t grpNew[12] = {3,3,3, 6,6,6, 9,9,9, 0,0,0};
    int oldMap = dtAreaToMap(oldArea);
    dt.area = grpNew[oldArea];
    dt.distance = pgm_read_word(&dtAreaDistance[dt.area]);
    dtSaveNow();
    dtMapMap = oldMap; dtMapScroll = 1; dtMapAl0 = 6; dtMapIsSwap = true;
  } else {                               // next uncleared area in the same group
    int na = -1;
    for (int off = 1; off < 3; off++) {
      int cand = g + ((oldArea - g + off) % 3);
      if (!dt.areaStatus[cand]) { na = cand; break; }
    }
    if (na >= 0) { dt.area = na; dt.distance = pgm_read_word(&dtAreaDistance[dt.area]); dtSaveNow(); }
    dtMapChange = 1; dtMapAux = dt.area;
  }
}

// ---- obj_lose_spirit / obj_delete: defeat consequences ----
int dtLsCounter = 0, dtLsAlarm = 6, dtLsSpirit = 0;
void dtLsEnter() {
  int spirits[12], n = 0;
  for (int i = 0; i < 12; i++) if (dt.spiritsObtained[i]) spirits[n++] = i;
  if (!n) { dtGo(DT_WALK); dtWalkEnter2(false, false); return; }
  dtLsSpirit = spirits[dtIrand(n - 1)];
  dt.spiritsObtained[dtLsSpirit] = false;
  dtLsCounter = 0; dtLsAlarm = 6;
  dtSound("dtattravel");
  dtSaveNow();
  dtGo(DT_LSPIRIT);
}
void dtLsTick() {
  if (--dtLsAlarm > 0) return;
  int c = dtLsCounter;
  if (c <= 131) { dtLsCounter++; dtLsAlarm = 6; }
  else if (c <= 164) { dtLsCounter++; dtLsAlarm = 3; }
  else if (c == 165) { dtGo(DT_WALK); dtWalkEnter2(false, false); }
}
void dtLsRender() {
  int c = dtLsCounter;
  char foeSpr[40]; strcpy(foeSpr, dtDbSpr(dtBEnemy));
  if (c <= 14) {
    dtSpr("spr_lose_spirit_dtector", c - 1, 4, 0);
    dtSprF(foeSpr, 22, 4, 0);
  } else if (c <= 44) dtSpr("spr_lose_spirit_dtector", c - 40, 4, 0);
  else if (c <= 99) {
    dtSpr("spr_lose_spirit_dtector", 5 - (c - 45), 4, 0);
    dtSprF("spr_spirits_dtector", 30 - (c - 45), 4, dtLsSpirit);
  } else if (c <= 131) {
    dtSpr("spr_lose_spirit_dtector", 5 - (c - 101), 4, 0);
    dtSprF("spr_spirits_dtector", 30 - (c - 101), 4, dtLsSpirit);
    dtSprF(foeSpr, 22, 4, 0);
  } else dtSprF(foeSpr, 22, 4 - (c - 132), 0);
}
int dtDelCounter = 0, dtDelAlarm = 10, dtDelDigimon = 0;
int dtDelLast = 0;                      // obj_delete last_menu: 0=battle 1=GAME1
void dtDelEnter(int last) {             // obj_delete: the fallen digimon is released
  dtDelDigimon = dtBMine; dtDelLast = last;
  DtType t = dtDbType(dtDelDigimon);
  int docks = 0;
  for (int i = 0; i < 4; i++) if (dt.docks[i] != -1) docks++;
  if (t == DT_SPIRIT || t == DT_ANCIENT) { dtLsEnter(); return; }
  if (docks <= 1) {                     // last one standing: no delete, just walk out
    if (last == 1) { dt.finishBattleEvent = false; dtWalkSwap = 1; dtGo(DT_WALK); dtWalkEnter2(false, true); }
    else { dtGo(DT_WALK); dtWalkEnter2(false, false); }
    return;
  }
  dtDelCounter = 0; dtDelAlarm = 10;
  M5.Speaker.stop(); dtSound("dtlose");
  dtGo(DT_DELETE);
}
void dtDelTick() {
  if (--dtDelAlarm > 0) return;
  int c = dtDelCounter;
  if (c <= 15) { dtDelCounter++; dtDelAlarm = 10; }
  else if (c == 16) { dtDelCounter++; dtDelAlarm = 20; }
  else if (c == 17) { dtDelCounter++; dtDelAlarm = 30; }
  else if (c == 18) { dtDelCounter++; dtDelAlarm = 30; }
  else if (c == 19) { dtDelCounter++; dtDelAlarm = 60; }
  else if (c == 20) {
    dt.dbUnlocked[dtDelDigimon] = false;
    for (int i = 0; i < 4; i++) if (dt.docks[i] == dtDelDigimon) dt.docks[i] = -1;
    dtSaveNow();
    if (dtDelLast == 1) {               // GAME1 exit: sad walk back to the game menu
      dt.finishBattleEvent = false; dtWalkSwap = 1;
      dtGo(DT_WALK); dtWalkEnter2(false, true);
    } else { dtGo(DT_WALK); dtWalkEnter2(false, false); }
  }
}
void dtDelRender() {
  int c = dtDelCounter;
  char spr[40]; strcpy(spr, dtDbSpr(dtDelDigimon));
  if (c <= 4) {
    dtSpr(spr, 3, 4, 0);
    if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 3);
  } else if (c <= 16) { if (c % 2) dtSpr(spr, 3, 4, 0); }
  else if (c == 17) dtSpr(spr, 3, 4, 0);
  else if (c == 18) dtSpr("spr_summon_dtector", 0, 0, 3);
}

// ---- post-battle hooks on obj_char Alarm_2 (happy/sad cooldown end) ----
int dtBossId(int e) {                    // fun_get_digimon_id_boss
  if (e >= 131 && e <= 138) return 112 + (e - 131);
  return e;
}
int dtSpiritToUnlock(int b) {            // fun_get_spirit_to_unlock
  switch (b) {
    case 112: return 4; case 113: return 5; case 114: return 8; case 115: return 9;
    case 116: return 2; case 117: return 0; case 118: return 6; case 119: return 7;
    case 96: case 98: return 1; case 99: case 97: return 3; default: return -1;
  }
}
int dtSpiritInconsistency() {            // fun_check_spirit_inconsistencies
  int list[12], n = 0;
  for (int i = 0; i < 12; i++) if (dt.spiritsUnlocked[i] && !dt.spiritsObtained[i]) list[n++] = i;
  return n ? list[dtIrand(n - 1)] : -1;
}
void dtWalkAlarm2Fire() {
  dt.defeat = false;
  if (dtWalkSad) {
    dtWalkSad = false;
    if (dt.finishBattleEvent) {
      dt.finishBattleEvent = false;
      if (50 > dtIrand(100)) {          // defeat -> delete/lose_spirit
        dt.defeat = true;
        dtDelEnter();
        return;
      }
    }
  }
  if (dtWalkHappy) {
    int incons = dtSpiritInconsistency();
    if (incons != -1 && dt.finishBattleEvent && dt.distance != 0) {
      dtRsEnter(incons);
      return;
    } else if (dt.finishBattleEvent && dt.distance != 0) {
      dt.finishBattleEvent = false;
      if (50 > dtIrand(100)) { dtCaEnter(); return; }
    } else if (dt.finishBattleEvent && dt.distance == 0 && dt.area != 12) {
      dt.finishBattleEvent = false;
      int boss = dtBossId(dtBEnemy);
      int sp = dtSpiritToUnlock(boss);
      dt.dbUnlocked[boss] = true;
      if (sp == -1 || dt.spiritsUnlocked[sp]) { dtBcEnter(); return; }
      else { dtRsEnter(sp); return; }
    } else if (dt.finishBattleEvent && dt.distance == 0 && dt.area == 12 && !dt.lastBossUnlocked) {
      dt.lastBossUnlocked = true;
      dt.distance = 50;
      if (!dt.newGame) { dt.dbUnlocked[120] = dt.dbUnlocked[121] = true; }
    } else if (dt.finishBattleEvent && dt.distance == 0 && dt.area == 12) {
      // endgame reset, then koichi (first loop) / lucemon (new_game) animation
      if (!dt.newGame) {
        dt.charParty[5] = dt.charUnlocked[5] = true;
        dt.spiritsObtained[10] = dt.spiritsObtained[11] = true;
        dt.spiritsUnlocked[10] = dt.spiritsUnlocked[11] = true;
      }
      for (int i = 0; i < 13; i++) dt.areaStatus[i] = false;
      dt.lastBossUnlocked = false;
      dt.area = 0;
      dt.distance = pgm_read_word(&dtAreaDistance[0]);
      dtSaveNow();
      dtWalkHappy = false;
      dtWalkAlarm2 = -1;
      if (!dt.newGame) dtEekEnter(); else dtEelEnter();
      return;
    }
  }
  dtWalkHappy = false;
  dtWalkAlarm2 = -1;
  if (dtWalkSwap == 1) {              // obj_char Alarm_2: swap_menu "GAME1" -> menu_game
    dtWalkSwap = -4;
    dtGo(DT_MENUGAME); dtMgEnter();
    return;
  }
  dtSaveNow();
}

// ---- obj_event: walk encounter dispatcher (spec D-1) ----
int dtEvAnim = 1, dtEvAnim2 = 1, dtEvAl0 = 30, dtEvAl1 = 10, dtEvPresses = 0;
bool dtEvDiscrep = false;
void dtEvEnter() {
  dtEvAnim = 1; dtEvAnim2 = 1; dtEvAl0 = 30; dtEvAl1 = 10; dtEvPresses = 0;
  dt.lastWasBattle = false; dt.eventStart = false; dt.battleStart = false;
  dtEvDiscrep = false;
  for (int i = 0; i < 6; i++) if (dt.charParty[i] != dt.charUnlocked[i]) { dtEvDiscrep = true; break; }
  M5.Speaker.stop(); dtSound("dtevent2");
  dtGo(DT_EVENT);
}
void dtEvTick() {
  if (dtEvAl0 > 0 && --dtEvAl0 == 0) { dtEvAl0 = 30; dtEvAnim = !dtEvAnim; }
  if (dtEvAl1 > 0 && --dtEvAl1 == 0) { dtEvAl1 = 10; dtEvAnim2 = !dtEvAnim2; }
}
void dtEvRender() {
  if (!dtEvDiscrep) {
    if (dtEvAnim2) dtSpr("spr_alert_dtector", 0, 0, 0);
    dtPose(dt.cur, 4, 3, 4, dtEvAnim ? 0 : 1);           // attack f0/1
  } else if (dtEvAnim) dtPose(dt.cur, 0, 3, 4);
  else {
    dtPose(dt.cur, 3, 3, 4);
    dtSpr("spr_happy", 23, 0, 0); dtSpr("spr_happy", 0, 0, 0);
  }
}
void dtEvKey(int vk) {
  if (vk == 39 || vk == 40) {                             // -> storm, or recover when scattered
    if (!dtEvDiscrep) dtDsEnter(); else dtDrEnter();
  } else if (vk == 38) {                                  // 4th press resolves (check then ++)
    M5.Speaker.stop(); dtSound("dtevent2");
    if (dtEvPresses > 2) {
      dt.finishBattleEvent = false;
      bool happy = 30 > dtIrand(100);
      if (!happy) dt.distance += 500;
      dtGo(DT_POSITION); dtPosEnter(happy, !happy);
    } else dtEvPresses++;
  }
}

// ---- obj_digistorm: storm QTE + party scatter (spec D-2) ----
int dtDsC = 0, dtDsAl = 6, dtDsPress = 0, dtDsOut = 3, dtDsIdx = 0, dtDsListN = 0;
int dtDsList[6];
bool dtDsCap = true, dtDsTel = true;
void dtDsEnter() {
  dtDsC = 0; dtDsAl = 6; dtDsPress = 0; dtDsOut = 3; dtDsIdx = 0; dtDsListN = 0;
  dtDsCap = true; dtDsTel = true;
  M5.Speaker.stop(); dtSound("dtdigistorm");
  dtGo(DT_DIGISTORM);
}
void dtDsTick() {
  if (dtDsAl <= 0 || --dtDsAl > 0) return;
  if (dtDsOut == 0 || dtDsOut == 1) {                     // outcome checked at alarm top
    dt.finishBattleEvent = dt.eventStart = dt.battleStart = false;
    bool happy = dtDsOut == 0;
    dtSaveNow();
    dtGo(DT_POSITION); dtPosEnter(happy, !happy);
    return;
  }
  if (dtDsOut == 2) {                                     // teleported: +500 & random uncleared area
    dt.distance += 500; dt.eventStart = false; dt.battleStart = false;
    int pool[12], n = 0;
    for (int i = 0; i < 12; i++) if (!dt.areaStatus[i]) pool[n++] = i;
    if (n > 0) dt.area = pool[dtIrand(n - 1)];
    dtSaveNow();
    dtGo(DT_MAP); dtMapEnter(); dtMapChange = 1; dtMapAux = dt.area;
    return;
  }
  int c = dtDsC;
  if (c >= 0 && c <= 81) { dtDsAl = 6; dtDsC++; }
  else if (c == 82) {                                     // verdict frame
    int others = 0;
    for (int i = 0; i < 6; i++) if (dt.charParty[i] && i != dt.cur) others++;
    if (dtDsPress >= 40 && others > 1) {
      dtDsList[dtDsListN++] = dt.cur;
      if (dtIrand(100) > 80) {
        for (int i = 0; i < 6; i++)
          if (dt.charParty[i] && i != dt.cur) dtDsList[dtDsListN++] = i;
        dtDsCap = true; dtDsTel = true;
      } else { dtDsCap = false; dtDsTel = false; }
    } else if (dtDsPress < 40 && others > 1) {
      bool inclMain = false;
      if (dtIrand(100) > 80) { dtDsList[dtDsListN++] = dt.cur; inclMain = true; }
      int captured = 0;
      while (captured == 0) {
        for (int i = 0; i < 6; i++) {
          if (dt.charParty[i] && i != dt.cur) {
            if (dtIrand(100) > 50) {
              dtDsList[dtDsListN++] = i;
              if (!inclMain) dt.charParty[i] = false;      // scattered (recoverable)
              captured++;
            } else if (inclMain) dt.charParty[i] = false;
          }
        }
      }
      dtDsCap = true; dtDsTel = inclMain;
    } else {
      dtDsList[dtDsListN++] = dt.cur;
      dtDsCap = false; dtDsTel = false;
    }
    dtDsAl = 30; dtDsC++;
  }
  else if (c == 83) { dtDsAl = 30; dtDsC++; }
  else if (c == 84) { dtDsAl = 6; dtDsC++; }
  else if (c <= 122) { dtDsAl = 6; dtDsC++; }
  else if (c == 123) {
    dtDsC++;
    if (dtDsCap) {
      dtDsAl = 30;
      if (dtDsIdx >= dtDsListN - 1) {
        if (!dtDsTel) { dtDsOut = 1; dtDsC = -1; dtDsIdx = 0; }
        else { dtDsIdx = 0; dtDsC = 151; }
      } else { dtDsIdx++; dtDsC = 83; }
    } else dtDsAl = 6;
  }
  else if (c <= 148) { dtDsAl = 6; dtDsC++; }
  else if (c == 149) { dtDsAl = 60; dtDsC++; }
  else if (c == 150) { dtDsAl = 60; if (!dtDsCap) dtDsOut = 0; M5.Speaker.stop(); }
  else if (c <= 215) { M5.Speaker.stop(); dtDsAl = 3; dtDsC++; }
  else if (c == 216) {
    dtDsAl = 60;
    if (dtDsIdx >= dtDsListN - 1) dtDsOut = 2;
    else { dtDsIdx++; dtDsC = 151; }
  }
}
void dtDsRender() {
  int c = dtDsC;
  int ch = dtDsIdx < dtDsListN ? dtDsList[dtDsIdx] : dt.cur;
  if (c >= 0 && c <= 82) {
    dtSpr("spr_digistorm_dtector", 38 - c, 0, 0);
    dtSpr("spr_digistorm_dtector", 76 - c, 0, 0);
  } else if (c == 83) {
    dtPoseF(ch, 0, 27, 4);
    dtSpr("spr_question_dtector", 22, 0, 0);
  } else if (c == 84) dtPose(ch, 0, 3, 4);
  else if (c >= 85 && c <= 100) {
    int x = c == 85 ? 3 : c == 86 ? 2 : c == 87 ? 1 : 0;
    dtPose(ch, 1, x, 4, c % 2);
    dtSpr("spr_digistorm_dtector", 30 - (c - 85), 0, 0);
  } else if (c >= 101 && c <= 123) {
    dtPose(ch, 1, 0, 4, c % 2);
    if (dtDsCap) dtSpr("spr_digistorm_dtector", 30 - (c - 85), 0, 0);
    else dtSpr("spr_digistorm_dtector", 15, 0, 0);
  } else if (c >= 124 && c <= 150) {
    dtPose(ch, 1, -(c - 124), 4, c % 2);
    dtSpr("spr_digistorm_dtector", 15 + (c - 124), 0, 0);
  } else if (c >= 151 && c <= 215) {
    if (c >= 183) dtPose(ch, 0, 3, 4);
    dtSpr("spr_catch_dtector", 0, -32 + (c - 151), 1);
  }
}

// ---- obj_digistorm_recover: scattered members walk back (spec D-3) ----
int dtDrC = 0, dtDrAl = 6, dtDrIdx = 0, dtDrListN = 0;
int dtDrList[6];
void dtDrEnter() {
  dtDrC = 0; dtDrAl = 6; dtDrIdx = 0; dtDrListN = 0;
  for (int i = 0; i < 6; i++)
    if (dt.charUnlocked[i] && !dt.charParty[i]) {
      dtDrList[dtDrListN++] = i;
      dt.charParty[i] = true;
    }
  dtGo(DT_DSTORMREC);
}
void dtDrTick() {
  if (dtDrListN == 0) {                                   // nothing to recover: straight out
    dt.eventStart = dt.battleStart = dt.finishBattleEvent = false;
    dtSaveNow();
    dtGo(DT_POSITION); dtPosEnter(true, false);
    return;
  }
  if (dtDrAl <= 0 || --dtDrAl > 0) return;
  dtDrC++; dtDrAl = 6;
  if (dtDrC == 28) {
    if (dtDrIdx < dtDrListN - 1) { dtDrIdx++; dtDrC = 0; }
    else {
      dt.eventStart = dt.battleStart = dt.finishBattleEvent = false;
      dtSaveNow();
      dtGo(DT_POSITION); dtPosEnter(true, false);
    }
  }
}
void dtDrRender() {
  int ch = dtDrIdx < dtDrListN ? dtDrList[dtDrIdx] : dt.cur;
  dtPoseF(ch, 1, dtDrC * 2, 4, dtDrC % 2);
}

// ---- obj_tv: channel scan with outcomes (spec D-8) ----
int dtTvMenu = 0, dtTvC = 0, dtTvAl0 = -1, dtTvAl1 = 30, dtTvAnim = 0;
bool dtTvConf = false, dtTvScan = false;
void dtTvEnter() {
  dtTvMenu = 0; dtTvC = 0; dtTvAnim = 0; dtTvConf = false; dtTvScan = false;
  dtTvAl0 = -1; dtTvAl1 = 30;
  dtGo(DT_TV);
}
void dtTvTick() {
  if (dtTvAl0 > 0 && --dtTvAl0 == 0) {                    // scan clock (3f after first 60f)
    dtTvAl0 = 3; dtTvC++;
    if (dtTvC > 128) dtTvConf = true;
    if (dtTvC > 256) {
      dtTvScan = false;
      int r = dtIrand(100);
      if (r <= 30) dtBnEnter(0);
      else if (r <= 60) dtTcEnter(0);
      else if (r <= 90) dtBsEnter();
      else dtDsEnter();
      return;
    }
  }
  if (dtTvAl1 > 0 && --dtTvAl1 == 0) { dtTvAl1 = 30; dtTvAnim = !dtTvAnim; }
}
void dtTvRender() {
  if (dtTvMenu == 0) dtSpr("spr_tv_dtector", 0, 0, dtTvAnim ? 0 : 1);
  else if (dtTvMenu == 2) dtSpr("spr_tv_dtector", 0, 0, 2);
  else {
    int c = dtTvC;
    if (c < 32) dtSpr("spr_tv_dtector", 0, c, 4);
    if (c < 64) dtSpr("spr_tv_dtector", 0, c - 32, 5);
    if (c < 96) dtSpr("spr_tv_dtector", 0, c - 64, 4);
    if (c < 128) dtSpr("spr_tv_dtector", 0, c - 96, 5);
    if (c < 224) dtSpr("spr_tv_dtector", 0, c - 128, 4);
    if (c < 256) dtSpr("spr_tv_dtector", 0, c - 160, 6);
    if (c < 288) dtSpr("spr_tv_dtector", 0, c - 192, 7);
    if (c < 320) dtSpr180("spr_tv_dtector", 30, c - 192, 6);  // xscale -1 yscale -1 band
    if (c < 352) dtSpr("spr_tv_dtector", 0, c - 256, 4);
    if (c == 0) dtSpr("spr_tv_dtector", 0, 0, 3);
  }
}
void dtTvKey(int vk) {
  if (vk == 38) {
    if (dtTvMenu == 0 || dtTvMenu == 2) {
      dtSound("dv1cancel");
      dtGo(DT_MENUEXTRA); dtMenuExtraEnter(); dtMeIdx = 3;
    }
  } else if ((vk == 39 || vk == 40) && dtTvMenu == 2) dtTvMenu = 0;
}
// raw press/release: hold B (vk37) scans; releasing before confirmed -> static
void dtTvKeyRaw(char k, bool down) {
  if (k == 'B') {
    if (down) {                                           // KeyPress_37
      if (dtTvMenu == 0 && !dtTvConf) { dtTvMenu = 1; dtTvC = 0; dtTvAl0 = 60; dtTvScan = true; }
    } else if (dtTvMenu == 1 && !dtTvConf) {              // KeyRelease_37
      dtTvMenu = 2; dtTvC = 0; dtTvAl0 = -1; dtTvScan = false;
    }
  } else if (down) dtTvKey(k == 'A' ? 39 : 38);
}

// ---- obj_tv_catch: random reveal -> catch (spec D-8) ----
int dtTcC = 0, dtTcAl = 10, dtTcId = 0, dtTcLast = 0;
void dtTcEnter(int last) {
  do { dtTcId = dtIrand(140); }
  while (dtDbType(dtTcId) == DT_SPIRIT || dtDbType(dtTcId) == DT_BOSS ||
         dtDbType(dtTcId) == DT_ANCIENT || dtDbType(dtTcId) == DT_FINALBOSS ||
         dtTcId == 96 || dtTcId == 97 || dtTcId == 98 || dtTcId == 99);
  dtBEnemy = dtTcId;
  dtTcC = 0; dtTcAl = 10; dtTcLast = last;
  M5.Speaker.stop(); dtSound("dtsummon");
  dtGo(DT_TVCATCH);
}
void dtTcTick() {
  if (dtTcAl <= 0 || --dtTcAl > 0) return;
  int c = dtTcC;
  if (c <= 15) { dtTcC++; dtTcAl = 15; }
  else if (c == 16) { dtTcC++; dtTcAl = 30; }
  else if (c == 17) { dtTcC++; dtTcAl = 60; }
  else if (c == 18 || c == 19 || c == 20) { dtTcC++; dtTcAl = 30; }
  else if (c == 21) dtCaEnter(dtTcLast == 1 ? 2 : 1);
}
void dtTcRender() {
  int c = dtTcC;
  char spr[40]; strcpy(spr, dtDbSpr(dtTcId));
  if (c <= 5) { if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 0); }
  else if (c <= 11) {
    if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 0);
    else dtSpr("spr_summon_dtector", 0, 0, 1);
  } else if (c <= 16) {
    int ph = c % 3;
    dtSpr("spr_summon_dtector", 0, 0, ph);                // ph 0/1/2 cycle
  } else if (c == 17) { dtSpr(spr, 3, 4, 0); dtSpr("spr_summon_dtector", 0, 0, 3); }
  else if (c == 18) dtSpr(spr, 3, 4, 0);
  else if (c == 19) { dtSpr(spr, 3, 4, 0); dtSpr("spr_summon_dtector", 0, 0, 3); }
  else if (c == 20) dtSpr(spr, 3, 4, 2);
  else dtSpr(spr, 3, 4, 0);
}

// ---- obj_menu_game: GAME1 / GAME2 (spec D-11) ----
int dtMgIdx = 0;
void dtMgEnter() { dtMgIdx = 0; dtGo(DT_MENUGAME); }
void dtMgKey(int vk) {
  if (vk == 40) { dtSound("dv1sel"); dtMgIdx = (dtMgIdx + 1) % 2; }  // GML +1 no wrap; wrap keeps it usable
  else if (vk == 39) {
    if (dt.defeat) dtSound("dv1cancel");
    else if (dtMgIdx == 0) { dtSound("dv1sel"); dtS1Enter(); }
    else { dtSound("dv1sel"); dtG2Enter(); }
  } else if (vk == 38) {
    dtSound("dv1cancel");
    dtGo(DT_MENUEXTRA); dtMenuExtraEnter(); dtMeIdx = 2;
  }
}

// ---- obj_start_game1 + use + attack + hit + miss + fail (spec D-6) ----
int dtS1C = 0, dtS1Al = 10, dtS1Target = 0, dtS1Id = 0;
void dtS1Enter() {
  dtS1Target = dtChoose3(0, 2, 1);                        // choose(0,2,1)
  int docks[4], n = 0;
  for (int i = 0; i < 4; i++) if (dt.docks[i] != -1) docks[n++] = dt.docks[i];
  dtS1Id = n ? docks[dtIrand(n - 1)] : 32;                // GML would fault on empty docks
  dtS1C = 0; dtS1Al = 10;
  dtGo(DT_START1);
}
void dtS1Tick() {
  if (dtS1Al <= 0 || --dtS1Al > 0) return;
  int c = dtS1C;
  if (c <= 22) { if (c == 19) dtSound("dtencnew"); dtS1C++; dtS1Al = 15; }
  else if (c == 23) { dtS1C++; dtS1Al = 60; }
  else if (c == 24) { dtS1C++; dtS1Al = 6; }
  else if (c <= 40) { if (c == 25) dtSound("dtsummon"); dtS1C++; dtS1Al = 15; }
  else if (c == 41) { dtS1C++; dtS1Al = 30; }
  else if (c == 42) { dtS1C++; dtS1Al = 60; }
  else if (c == 43 || c == 44) { dtS1C++; dtS1Al = 30; }
  else if (c == 45) { dtS1C++; dtS1Al = 90; }
  else dtU1Enter();
}
void dtS1Render() {
  int c = dtS1C;
  char spr[40]; strcpy(spr, dtDbSpr(dtS1Id));
  if (c <= 8) { if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 3); }
  else if (c <= 17) {
    if (c % 2) dtSpr("spr_box_dtector", 3, 4, 0);
    else dtSpr("spr_summon_dtector", 0, 0, 3);
  } else if (c <= 24) { if ((c % 2) == 0) dtSpr("spr_box_dtector", 3, 4, 0); }
  else if (c <= 30) { if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 0); }
  else if (c <= 36) {
    if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 0);
    else dtSpr("spr_summon_dtector", 0, 0, 1);
  } else if (c <= 41) dtSpr("spr_summon_dtector", 0, 0, (c - 37) % 3);
  else if (c == 42) { dtSpr(spr, 3, 4, 0); dtSpr("spr_summon_dtector", 0, 0, 3); }
  else if (c == 43) dtSpr(spr, 3, 4, 0);
  else if (c == 44) { dtSpr(spr, 3, 4, 0); dtSpr("spr_summon_dtector", 0, 0, 3); }
  else dtSpr(spr, 3, 4, c == 45 ? 2 : 0);
}
int dtU1Anim = 0, dtU1Al = 30;
void dtU1Enter() { dtU1Anim = 0; dtU1Al = 30; dtGo(DT_USE1); }
void dtU1Tick() { if (dtU1Al > 0 && --dtU1Al == 0) { dtU1Al = 30; dtU1Anim = !dtU1Anim; } }
void dtU1Key(int vk) {
  if (vk == 39 || vk == 40) { dtSound("dv1sel"); dtScEnter(5); }   // scan, last_menu GAME1
  else if (vk == 38) {
    dtSound("dv1cancel");
    dtGo(DT_MENUGAME); dtMgIdx = 0;
  }
}
void dtU1Render() {
  dtSpr("spr_use_move_dtector", 0, 0, dtS1Target);
  if (dtU1Anim) dtSpr("spr_use_move_dtector", 0, 0, 3);
}
int dtA1Anim = 0, dtA1Mp = 0, dtA1Al0 = 15, dtA1Al1 = -1, dtA1Scan = 1;
void dtA1Enter() {
  dtA1Anim = 0; dtA1Mp = 0; dtA1Al0 = 15; dtA1Al1 = -1; dtA1Scan = 1;
  dtGo(DT_ATTACK1);
}
void dtA1Tick() {
  if (dtA1Al0 > 0 && --dtA1Al0 == 0) {
    if (dtA1Anim == 0) { dtA1Anim = 1; dtA1Al0 = 30; }
    else if (dtA1Anim == 1) { M5.Speaker.stop(); dtSound("dtlaunch"); dtA1Anim = 2; dtA1Al1 = 3; }
  }
  if (dtA1Al1 > 0 && --dtA1Al1 == 0) {
    dtA1Al1 = 3; dtA1Mp--;
    int a = dtA1Mp < 0 ? -dtA1Mp : dtA1Mp;
    if (a == 32 && dtA1Anim != 3) { dtA1Anim = 3; dtA1Mp = 0; M5.Speaker.stop(); dtSound("dtattravel"); }
    else if (a == 60 && dtA1Anim == 3) dtH1Enter(dtS1Target == dtA1Scan);
  }
}
void dtA1Render() {
  char spr[40]; strcpy(spr, dtDbSpr(dtS1Id));
  if (dtA1Anim == 0) dtSpr(spr, 3, 4, 0);
  else if (dtA1Anim == 1) dtSpr(spr, 7, 4, 0);
  else if (dtA1Anim == 2) {
    if (dtA1Scan == 0) {
      dtSpr("spr_energy_dtector", 7 + dtA1Mp, 4, dtEnergyIndex(dtEn[dtS1Id]));
      dtSpr(spr, 7, 4, 1);
    } else if (dtA1Scan == 2) { dtSpr(spr, 7 + dtA1Mp, 4, 3); dtSpr(spr, 7, 4, 1); }
    else {
      dtSpr(spr, 7, 4, 2);
      for (int p = 0; p >= dtA1Mp * 4; p -= 4) dtSpr(spr, 7 + p, 4, 2);
    }
  } else {
    if (dtA1Scan == 0) dtSpr("spr_energy_dtector", 32 + dtA1Mp, 4, dtEnergyIndex(dtEn[dtS1Id]));
    else if (dtA1Scan == 2) dtSpr(spr, 32 + dtA1Mp, 4, 3);
    else dtSpr(spr, 32 + dtA1Mp, 4, 2);
  }
}
int dtH1C = 0, dtH1Al = 30, dtH1Break = 0;
void dtH1Enter(bool brk) { dtH1C = 0; dtH1Al = 30; dtH1Break = brk ? 1 : 0; dtGo(DT_HIT1); }
void dtH1Tick() {
  if (dtH1Al <= 0 || --dtH1Al > 0) return;
  int c = dtH1C;
  if (c == 0) {
    dtH1Al = 30; dtH1C++;
    if (dtH1Break) dtSound("dtexplode");
  } else if (c <= 3) { dtH1Al = 30; dtH1C++; }
  else if (c == 4) { dtH1Al = 60; dtH1C++; }
  else if (c == 5) {
    if (dtH1Break) {
      int r = dtIrand(100);
      if (r <= 60) dtBnEnter(1);
      else if (r <= 90) dtTcEnter(1);
      else dtM1Enter();
    } else dtF1Enter();
  }
}
void dtH1Render() {
  int c = dtH1C;
  if (c == 0) dtSpr("spr_box_dtector", 3, 4, 0);
  else if (c <= 4) {
    if (dtH1Break) dtSpr("spr_hit_dtector", 3, 4, c % 2);
    else {
      dtSpr("spr_box_dtector", 3, 4, 0);
      if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 5);
    }
  } else {
    if (dtH1Break) dtSpr("spr_box_dtector", 3, 4, 1);
    else dtSpr("spr_box_dtector", 3, 4, 0);
  }
}
int dtM1C = 0, dtM1Al = 30;
void dtM1Enter() { dtM1C = 0; dtM1Al = 30; dtGo(DT_MISS1); }
void dtM1Tick() {
  if (dtM1Al <= 0 || --dtM1Al > 0) return;
  dtM1Al = 30; dtM1C++;
  if (dtM1C == 6) {                                      // empty box -> char sad + menu return
    dt.finishBattleEvent = false; dtWalkSwap = 1;
    dtGo(DT_WALK); dtWalkEnter2(false, true); dtSaveNow();
  }
}
void dtM1Render() { if ((dtM1C % 2) == 0) dtSpr("spr_empty_dtector", 3, 4, 0); }
int dtF1C = 0, dtF1Al = 3;
void dtF1Enter() {
  dtF1C = 0; dtF1Al = 3;
  M5.Speaker.stop(); dtSound("dtattravel");
  dtGo(DT_FAIL1);
}
void dtF1Exit() {                                        // char sad + swap_menu GAME1
  dt.finishBattleEvent = false; dtWalkSwap = 1;
  dtGo(DT_WALK); dtWalkEnter2(false, true); dtSaveNow();
}
void dtF1Tick() {
  if (dtF1Al <= 0 || --dtF1Al > 0) return;
  int c = dtF1C;
  if (c < 60) { dtF1C++; dtF1Al = 3; }
  else if (c == 60) {
    int r = dtIrand(100);
    int n = 0;
    for (int i = 0; i < 4; i++) if (dt.docks[i] != -1) n++;
    if (n <= 1) r = 1;                                   // forced <=50 branch on last dock
    if (r > 50 && r <= 90) dtF1Exit();
    else if (r > 90) { dtBMine = dtS1Id; dtDelEnter(1); }
    else { dtF1C++; dtF1Al = 3; }
  }
  else if (c == 61) { dtSound("dv1sel"); dtF1C++; dtF1Al = 60; }
  else if (c == 62) { dtSound("dv1sel"); dt.distance += 300; dtF1C++; dtF1Al = 60; }
  else if (c == 63) dtF1Exit();
}
void dtF1Render() {
  if (dtF1C <= 60) dtSpr(dtDbSpr(dtS1Id), -24 + dtF1C, 4, 2);
  else {
    dtSpr("spr_bonus_calc_dtector", 0, 0, 0);
    dtNum(dt.distance, 25, 24);
  }
}

// ---- obj_game2: rocket dodge + points settlement (spec D-5) ----
uint8_t dtG2Rows[44], dtG2Backup[44];
int dtG2N = 44, dtG2BackupN = 44;
int dtG2State = 0, dtG2Ship = 2, dtG2Scroll = 0, dtG2Speed = 8, dtG2Lives = 3;
int dtG2Total = 0, dtG2Level = 0, dtG2StartC = 0, dtG2Finish = 0;
int dtG2Al0 = -1, dtG2Al1 = -1, dtG2Al2 = 10, dtG2Al3 = -1;
bool dtG2Dead = false, dtG2aHeld = false, dtG2bHeld = false;
const uint8_t dtG2Patterns[4] = {0b010, 0b011, 0b101, 0b110};  // [F,T,F] [F,T,T] [T,F,T] [T,T,F]
void dtG2GenRows() {
  int prev = dtIrand(3);
  dtG2Rows[0] = dtG2Patterns[prev];
  for (int i = 1; i < 43; i++) {
    int opts[3], n = 0;
    for (int p = 0; p < 4; p++) if (p != prev) opts[n++] = p;
    int sel = opts[dtIrand(2)];
    dtG2Rows[i] = dtG2Patterns[sel];
    prev = sel;
  }
  dtG2Rows[43] = 0b101;                                  // fixed finish row [T,F,T]
  dtG2N = 44;
  memcpy(dtG2Backup, dtG2Rows, sizeof(dtG2Rows)); dtG2BackupN = 44;
}
void dtG2Enter() {
  dtG2Ship = 2; dtG2Dead = false; dtG2Total = 0; dtG2Level = 0; dtG2Lives = 3; dtG2Speed = 8;
  dtG2GenRows();
  dtG2State = 0; dtG2Scroll = 0; dtG2Finish = 0; dtG2StartC = 0;
  dtG2Al0 = -1; dtG2Al1 = -1; dtG2Al3 = -1; dtG2Al2 = 10;
  dtG2aHeld = dtG2bHeld = false;
  dtGo(DT_GAME2);
}
bool dtG2Goal() { return dtG2Scroll == 16 * dtG2N + 6; }
void dtG2Tick() {
  if (dtG2Al2 > 0 && --dtG2Al2 == 0) {                   // state0: ready countdown
    dtG2StartC++; dtG2Al2 = 10;
    if (dtG2StartC == 1) dtSound("dtrocketstart");
    if (dtG2StartC == 16) {
      memcpy(dtG2Rows, dtG2Backup, dtG2BackupN); dtG2N = dtG2BackupN;
      dtG2Al2 = -1; dtG2Speed = 8; dtG2Level = 0; dtG2Scroll = -8; dtG2Ship = 2;
      dtG2Al0 = dtG2Speed; dtG2State = 1;
    }
  }
  if (dtG2Al0 > 0 && --dtG2Al0 == 0) {                   // state1: obstacles scroll
    dtG2Al0 = dtG2Speed;
    dtG2Scroll++;
    int col = dtG2Ship - 1;
    for (int i = 0; i < dtG2N; i++) {
      int rowY = -i * 16 + dtG2Scroll + 8;
      if (rowY == 26) {                                  // abs(rowY - (y+26)) < 1
        if ((dtG2Rows[i] >> col) & 1) {
          if (!dtG2Dead) {
            int rem = dtG2N - i;                         // backup includes the crashing row
            memcpy(dtG2Backup, dtG2Rows + i, rem); dtG2BackupN = rem;
            dtG2Dead = true;
            dtSound("dtrocketcrash");
          }
        } else if (!dtG2Dead) {
          dtG2Total++; dtG2Level++;
          dtSound("dtrocketast");
          if (dtG2Level > 5) dtG2Speed = 2;
          else if (dtG2Level > 2) dtG2Speed = 4;
          else if (dtG2Level > 0) dtG2Speed = 6;
        }
      }
    }
    if (dtG2Dead && dtG2Al3 == -1) { dtG2Total -= 5; dtG2Lives--; dtG2Al3 = 60; }
    else if (dtG2Goal()) { dtG2State = 2; dtG2Al0 = -1; dtG2Al1 = 3; }
  }
  if (dtG2Al3 > 0 && --dtG2Al3 == 0) {                   // respawn or game over
    if (dtG2Lives == 0 || dtG2Goal()) { dtG2State = 2; dtG2Finish = 32; dtG2Al0 = -1; dtG2Al1 = 3; }
    else { dtG2Dead = false; dtG2State = 0; dtG2StartC = 0; dtG2Al0 = -1; dtG2Al2 = 15; }
  }
  if (dtG2Al1 > 0 && --dtG2Al1 == 0) {                   // state2: finish animation
    if (dtG2Finish == 0) dtSound("dtrocketgoal");
    dtG2Finish++; dtG2Al1 = 3;
  }
}
void dtG2Screen() {
  int f = dtG2Speed == 8 ? 1 : dtG2Speed == 6 ? 2 : dtG2Speed == 4 ? 3 : dtG2Speed == 2 ? 4 : 0;
  dtSpr("spr_game2_screen_dtector", 0, 0, f);
}
void dtG2Render() {
  if (dtG2State == 0) {
    dtSpr("spr_game2_screen_dtector", 0, 0, 0);
    if ((dtG2StartC / 2) % 2) dtSpr("spr_game2_start_dtector", 0, 0, 0);
    dtSpr("spr_game2_ship_dtector", 14, dtG2StartC < 9 ? 32 - dtG2StartC : 24, 0);
  } else if (dtG2State == 1) {
    dtG2Screen();
    const char* ship = dtG2Dead ? "spr_game2_break_dtector" : "spr_game2_ship_dtector";
    for (int i = 0; i < dtG2N; i++) {
      int y = -i * 16 + dtG2Scroll;
      if (y >= -40 && y <= 40) {
        if (i != dtG2N - 1) {
          if (dtG2Rows[i] & 1) dtSpr("spr_game2_collision_dtector", 6, y, 0);
          if (dtG2Rows[i] & 2) dtSpr("spr_game2_collision_dtector", 14, y, 0);
          if (dtG2Rows[i] & 4) dtSpr("spr_game2_collision_dtector", 22, y, 0);
        } else dtSpr("spr_game2_finish_dtector", 0, y - 24, 0);
      }
    }
    dtSpr(ship, dtG2Ship == 1 ? 6 : dtG2Ship == 3 ? 22 : 14, 24, 0);
  } else {
    if (dtG2Finish < 32) {
      dtG2Screen();
      dtSpr("spr_game2_finish_dtector", 0, 0, 0);
      dtSpr(dtG2Dead ? "spr_game2_break_dtector" : "spr_game2_ship_dtector",
            dtG2Ship == 1 ? 6 : dtG2Ship == 3 ? 22 : 14, 24 - dtG2Finish, 0);
    } else {
      dtSpr("spr_game2_screen_dtector", 0, 0, 0);
      if ((dtG2Finish / 10) % 2)
        dtSpr(dtG2Dead ? "spr_game2_over_dtector" : "spr_game2_goal_dtector", 0, 0, 0);
    }
  }
}
void dtG2KeyRaw(char k, bool down) {
  if (dtG2State == 1 && !dtG2Dead) {
    if (k == 'A') {
      if (down) { dtG2aHeld = true; dtG2Ship = 3; }
      else { dtG2aHeld = false; if (!dtG2bHeld) dtG2Ship = 2; }
    } else if (k == 'B') {
      if (down) { dtG2bHeld = true; dtG2Ship = 1; }
      else { dtG2bHeld = false; if (!dtG2aHeld) dtG2Ship = 2; }
    }
    return;
  }
  if (dtG2State == 2 && down) {
    if (k == 'C') {                                      // up: settle or bail
      if (dtG2Finish > 32) { dtSound("dv1sel"); dtGpEnter(dtG2Total); }
      else { dtSound("dv1cancel"); dtGo(DT_MENUGAME); dtMgIdx = 1; }
    } else if ((k == 'A' || k == 'B') && dtG2Finish > 32) {
      dtSound("dv1sel"); dtGpEnter(dtG2Total);
    }
  }
}
int dtGpC = 0, dtGpAl = 60, dtGpTotal = 0;
void dtGpEnter(int total) {
  dtGpTotal = total < 0 ? 0 : total;
  dtGpC = 0; dtGpAl = 60;
  dtGo(DT_GAME2PTS);
}
void dtGpTick() {
  if (dtGpAl <= 0 || --dtGpAl > 0) return;
  dtGpAl = 60; dtGpC++;
  if (dtGpC <= 4) dtSound("dv1sel");
  else if (dtGpC == 5) {
    dt.distance -= dtGpTotal * 10;                       // distance payoff
    if (dt.distance < 1) dt.distance = 1;
    dtSound("dthappys");
    dtSaveNow();
  }
}
void dtGpKey(int vk) {
  if (dtGpC >= 5) {                                      // any key after the tally
    dtSound("dv1sel");
    dtGo(DT_MENUGAME); dtMgIdx = 1;
  }
}
void dtGpRender() {
  if (dtGpC == 1) dtSpr("spr_game2_score_dtector", 0, 0, 0);
  else if (dtGpC == 2) { dtSpr("spr_game2_score_dtector", 0, 0, 0); dtNum(dtGpTotal, 26, 9); }
  else if (dtGpC == 3) { dtSpr("spr_game2_score_dtector", 0, 0, 1); dtNum(dtGpTotal, 26, 9); }
  else if (dtGpC >= 4) {
    dtSpr("spr_game2_score_dtector", 0, 0, 1);
    dtNum(dtGpTotal, 26, 9);
    dtNum(dt.distance, 26, 25);
  }
}

// ---- obj_camp: defeat healing tent (spec D-7) ----
int dtCpMenu = 0, dtCpPos = 0, dtCpAl = 6, dtCpAnim = 0;
void dtCampEnter() {
  dt.lastWasBattle = false; dt.defeat = false;
  dtCpMenu = 0; dtCpPos = 0; dtCpAnim = 0; dtCpAl = 6;
  dtGo(DT_CAMP);
}
void dtCpTick() {
  if (dtCpAl <= 0 || --dtCpAl > 0) return;
  dtCpAnim = !dtCpAnim;
  switch (dtCpMenu) {
    case 0: dtCpAl = 6; dtCpPos--; if (dtCpPos <= -27) dtCpMenu = 1; break;
    case 1: dtCpAl = 6; dtCpPos++; if (dtCpPos >= 0) { dtCpAl = 30; dtCpMenu = 2; } break;
    case 2: dtCpAl = 30; break;                          // rest flicker, any key continues
    case 3: dtCpAl = 6; dtCpPos--; if (dtCpPos <= -27) dtCpMenu = 4; break;
    case 4: dtCpAl = 6; dtCpPos++; if (dtCpPos >= 0) { dtCpAl = 30; dtCpMenu = 5; } break;
    default:
      dtGo(DT_WALK); dtWalkEnter2(true, false); dtSaveNow();
      return;                                            // obj_char happy
  }
}
void dtCpKey(int vk) {
  if (dtCpMenu == 2 && (vk == 37 || vk == 38 || vk == 39 || vk == 40)) dtCpMenu = 3;
}
void dtCpRender() {
  switch (dtCpMenu) {
    case 0: dtPose(dt.cur, 1, 3 + dtCpPos, 4, dtCpAnim); break;      // GML literal y=4
    case 1: dtSpr("spr_camp_dtector", 3 + dtCpPos, 4, 0); break;
    case 2: dtSpr("spr_camp_dtector", 3, 4, dtCpAnim); break;
    case 3: dtSpr("spr_camp_dtector", 3 + dtCpPos, 4, 0); break;
    case 4: dtPoseF(dt.cur, 1, 3 + dtCpPos + 24, 4, dtCpAnim); break;
    default: dtPose(dt.cur, 0, 3, 4, dtCpAnim); break;
  }
}

// ---- obj_bonus: reward reveal (spec B-18) ----
int dtBnC = 0, dtBnAl = 30, dtBnType = 0, dtBnLast = 0;
void dtBnEnter(int last) {
  dtBnC = 0; dtBnAl = 30; dtBnType = 0; dtBnLast = last;
  dtGo(DT_BONUS);
}
void dtBnTick() {
  if (dtBnAl <= 0 || --dtBnAl > 0) return;
  if (dtBnC == 0) {
    int r = dtIrand(100);
    if (r > 40 && r <= 70) dtBnType = 1;
    else if (r > 70 && r <= 85) dtBnType = 2;
    else if (r > 85) dtBnType = 3;
    if (dt.level >= 99) dtBnType = 0;
    M5.Speaker.stop(); dtSound(dtBnType == 3 ? "dtlvlup" : "dtbonus");
  }
  if (dtBnC <= 13) { dtBnAl = 12; dtBnC++; }
  else if (dtBnC == 14) { dtBnAl = 6; dtBnC++; }
  else if (dtBnC <= 22) { dtBnAl = 6; dtBnC++; }
  else if (dtBnC == 23) { dtBnAl = 60; dtBnC++; }
  else if (dtBnC == 24) { dtSound("dv1sel"); dtBnAl = 60; dtBnC++; }
  else if (dtBnC == 25) {
    dtSound("dv1sel");
    if (dtBnType == 0) { dt.distance -= 500; if (dt.distance < 1) dt.distance = 1; }
    else if (dtBnType == 1) dt.distance += 300;
    else if (dtBnType == 2) { dt.dpower += 10; if (dt.dpower > 99) dt.dpower = 99; }
    else { dtLevelUp(); dtBuildStats(); }
    dtBnAl = 60; dtBnC++;
  }
  else if (dtBnC == 26) { dtBnAl = 60; dtBnC++; }
  else {
    dt.finishBattleEvent = false;
    bool happy = dtBnType != 1;
    if (dtBnLast == 1) dtWalkSwap = 1;
    dtGo(DT_WALK); dtWalkEnter2(happy, !happy); dtSaveNow();
  }
}
void dtBnRender() {
  int type = 0; int32_t data = dt.distance;              // calc-sheet mapping
  if (dtBnType == 2) { type = 1; data = dt.dpower; }
  else if (dtBnType == 3) { type = 2; data = dt.level; }
  if (dtBnC > 0 && dtBnC <= 6) dtSpr("spr_object_dtector", 0, 0, dtBnC % 4);
  else if (dtBnC > 6 && dtBnC <= 10) {
    dtSpr("spr_object_dtector", 0, 0, dtBnC % 4);        // frame wraps at 4 subimages
    if (dtBnC % 2) dtSpr("spr_bonus_dtector", 7, 8, dtBnType);
  } else if (dtBnC > 10 && dtBnC <= 14) {
    dtSpr("spr_object_dtector", 0, 0, dtBnC % 4);
    dtSpr("spr_bonus_dtector", 7, 8, dtBnType);
  } else if (dtBnC >= 15 && dtBnC <= 23) dtSpr("spr_bonus_dtector", 7, 8 - (dtBnC - 15), dtBnType);
  else if (dtBnC == 24) {
    dtSpr("spr_bonus_calc_dtector", 0, 0, type);
    dtSpr("spr_bonus_dtector", 7, 0, dtBnType);
  }
  if (dtBnC >= 25) {
    dtSpr("spr_bonus_calc_dtector", 0, 0, type);
    dtSpr("spr_bonus_dtector", 7, 0, dtBnType);
    dtNum(data, 25, 24);
  }
}

// ---- endgame trilogy (spec D-4) ----
int dtEkC = 0, dtEkAl = 10;
void dtEekEnter() {                                      // koichi: sphinx unsealing
  dt.newGame = true; dtSaveNow();
  dtEkC = 0; dtEkAl = 10;
  M5.Speaker.stop(); dtSound("dtendkoichi");
  dtGo(DT_ENDEKO);
}
void dtEekTick() {
  if (dtEkAl <= 0 || --dtEkAl > 0) return;
  int c = dtEkC;
  if (c <= 16) { dtEkC++; dtEkAl = 10; }
  else if (c <= 105) { dtEkC++; dtEkAl = 6; }
  else if (c <= 131) { dtEkC++; dtEkAl = 15; }           // 106 @15, 107..131 @15
  else if (c == 132 || c == 133) { dtEkC++; dtEkAl = 30; }
  else if (c == 134) { dtEkC++; dtEkAl = 15; }
  else if (c <= 141) { dtEkC++; dtEkAl = 15; }
  else if (c <= 195) { dtEkC++; dtEkAl = 6; }
  else if (c <= 203) {
    if (c == 196) dtSound("d3happyl");
    dtEkC++; dtEkAl = 30;
  }
  else if (c == 204) { dtEkC++; dtEkAl = 30; }
  else dtEtEnter();
}
void dtEekRender() {
  int c = dtEkC;
  if (c <= 8) { if ((c % 2) == 0) dtSprF("spr_ancientsphinxmon_dtector", 27, 4, 0); }
  else if (c <= 16) { if ((c % 2) == 0) dtSpr("spr_summon_dtector", 0, 0, 4); }
  else if (c <= 42) {                                    // shader split == two mirrored halves
    dtSprF("spr_ancientsphinxmon_dtector", 27 - (c - 16), 4, 0);
    dtSprF("spr_ancientsphinxmon_dtector", 27 + (c - 16), 4, 0);
  } else if (c <= 74) {                                  // spirit 10 drops
    if (c > 58) dtSpr("spr_spirits_dtector", 3, 4, 10);
    dtSpr("spr_catch_dtector", 0, -32 + (c - 42) * 2, 1);
  } else if (c <= 106) {                                 // spirit 11 drops
    if (c > 94) dtSpr("spr_spirits_dtector", 3, 4, 11);
    dtSpr("spr_catch_dtector", 0, -32 + (c - 74) * 2, 1);
  } else if (c <= 112) {
    dtSpr("spr_ancient_dtector", 0, 0, c % 2);
    dtSpr("spr_ancient_cover_dtector", 0, 0, 0);
  } else if (c <= 118) {
    if (c % 2) { dtSpr("spr_ancient_dtector", 0, 0, 0); dtSpr("spr_ancient_cover_dtector", 0, 0, 0); }
  } else if (c <= 126) {
    if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 3);
  } else if (c <= 132) {
    dtSpr("spr_koichi_defeat", 3, 4, 0);
    if (c % 2) dtSpr("spr_summon_dtector", 0, 0, 3);
  } else if (c == 133) dtSpr("spr_koichi", 3, 4, 0);
  else if (c == 134) { dtSpr("spr_koichi", 3, 4, 0); dtSpr("spr_question_dtector", 0, 0, 0); }
  else if (c == 135) dtSpr("spr_koichi", 3, 4, 0);
  else if (c <= 142) {                                   // data-flicker koichi
    if (c % 2) dtSpr("spr_koichi", 3, 4, 0);
    else dtSprF("spr_koichi", 27, 4, 0);
  } else if (c <= 196) {                                 // farewell walk-off
    dtPose(dt.cur, 0, 57 - (c - 142), 4, 0);
    dtSprF("spr_koichi", 27 - (c - 142), 4, 0);
  } else if (c <= 204) {
    if (c % 2) dtPose(dt.cur, 0, 3, 4, 0);
    else {
      dtPose(dt.cur, 3, 3, 4, 0);
      dtSpr("spr_happy", 23, 0, 0); dtSpr("spr_happy", 0, 0, 0);
    }
  }
}
int dtElC = 0, dtElAl = 6;
void dtEelEnter() {                                      // lucemon: sealed drop
  dtElC = 0; dtElAl = 6;
  M5.Speaker.stop(); dtSound("dtendluce");
  dtGo(DT_ENDELUC);
}
void dtEelTick() {
  if (dtElAl <= 0 || --dtElAl > 0) return;
  int c = dtElC;
  if (c <= 31) { dtElC++; dtElAl = 6; }
  else if (c <= 47) { dtElC++; dtElAl = 15; }
  else if (c <= 80) { dtElC++; dtElAl = 6; }
  else if (c == 81) { dtElC++; dtElAl = 30; }
  else dtEtEnter();
}
void dtEelRender() {
  int c = dtElC;
  if (c <= 32) {
    dtSprF("spr_lucemon_dtector", 27, (4 - 32) + c, 0);
    dtSpr("spr_capture_ball_dtector", 0, -32 + c, 0);
  } else if (c <= 40) {
    dtSprF("spr_lucemon_dtector", 27, 4, c % 2 ? 0 : 4);
    dtSpr("spr_capture_ball_dtector", 0, 0, 0);
  } else if (c <= 48) {
    if (c % 2) dtSprF("spr_lucemon_dtector", 27, 4, 4);
    dtSpr("spr_capture_ball_dtector", 0, 0, 0);
  } else dtSpr("spr_capture_ball_dtector", 0, c - 48, 0);
}
int dtEtC = 0, dtEtAl = 6, dtEtIdx = 0, dtEtPartyN = 0, dtEtMissingN = 0;
int dtEtParty[6], dtEtMissing[6];
void dtEtEnter() {                                       // the train farewell
  dtEtC = 0; dtEtAl = 6; dtEtIdx = 0; dtEtPartyN = dtEtMissingN = 0;
  for (int i = 0; i < 6; i++) {
    if (i == dt.cur) continue;
    if (dt.charParty[i]) dtEtParty[dtEtPartyN++] = i;
    else dtEtMissing[dtEtMissingN++] = i;
  }
  M5.Speaker.stop(); dtSound("dtendgame");
  dtGo(DT_ENDTRAIN);
}
void dtEtTick() {
  if (dtEtAl <= 0 || --dtEtAl > 0) return;
  int c = dtEtC;
  if (c <= 40) { dtEtC++; dtEtAl = 6; }
  else if (c <= 58) { dtEtC++; dtEtAl = 10; }
  else if (c <= 61) { dtEtC++; dtEtAl = 30; }
  else if (c == 62) {
    dtEtC++; dtEtAl = 3;
    if (dtEtPartyN == 0) dtEtC = 119;
  }
  else if (c <= 116) { dtEtC++; dtEtAl = 6; }
  else if (c == 117) {
    if (dtEtIdx < dtEtPartyN - 1) { dtEtIdx++; dtEtAl = 3; dtEtC = 64; }
    else { dtEtAl = 3; dtEtC++; }
  }
  else if (c <= 139) { dtEtC++; dtEtAl = 6; }
  else if (c <= 141) { dtEtC++; dtEtAl = 60; }
  else if (c == 142) { dtEtC++; dtEtAl = 6; }
  else if (c <= 160) {
    dtEtC++; dtEtAl = 6; dtEtIdx = 0;
    if (dtEtMissingN == 0 && dtEtC == 160) { dtEtAl = 60; dtEtC = 214; }
  }
  else if (c <= 212) { dtEtC++; dtEtAl = 6; }
  else if (c == 213) {
    if (dtEtIdx < dtEtMissingN - 1) { dtEtIdx++; dtEtAl = 3; dtEtC = 161; }
    else { dtEtAl = 60; dtEtC++; }
  }
  else { dtEtC++; dtEtAl = 6; }
}
void dtEtKey(int vk) {
  if (dtEtC > 500 && (vk == 38 || vk == 39 || vk == 40)) {   // restart the loop
    M5.Speaker.stop();
    dtGo(DT_BOOT); dtBootMenu = 0; dtBootCounter = 0; dtBootAlarm = 3;
  }
}
void dtEtMarquee(const char* text, int reset) {          // fun_text_to_sprites, counter-driven
  int n = strlen(text);
  for (int i = 0; i < n; i++) {
    char c = text[i];
    if (c >= 'A' && c <= 'Z') c += 32;
    int f = c == ' ' ? -4 : (c >= 'a' && c <= 'z') ? c - 'a' : -4;
    if (f != -4) dtSpr("spr_font_dtector", 30 - reset + i * 6, 0, f);
  }
}
void dtEtRender() {
  int c = dtEtC;
  if (c <= 59) {                                         // train assembles from both sides
    dtSpr("spr_train_trail2_dtector", -60 + c, 0, 0);
    dtSpr("spr_train_trail2_dtector", -30 + c, 0, 1);
    dtSpr("spr_train_trail2_dtector", c, 0, 2);
    dtSpr("spr_train_dtector", 30 - c, 0, 0);
    dtSpr("spr_train_dtector", 60 - c, 0, 1);
    dtSpr("spr_train_dtector", 90 - c, 0, 1);
    dtSpr("spr_train_dtector", 120 - c, 0, 1);
  } else if (c == 60) { dtSpr("spr_train_trail2_dtector", 0, 0, 0); dtSpr("spr_train_dtector", 0, 0, 1); }
  else if (c == 61) { dtSpr("spr_train_trail2_dtector", 0, 0, 0); dtSpr("spr_train_dtector", 0, 0, 2); }
  else if (c == 62) { dtSpr("spr_train_trail2_dtector", 0, 0, 0); dtSpr("spr_train_dtector", 0, 0, 3); }
  else if (c == 63) dtSpr("spr_train_station_dtector", 0, 0, 0);
  else if (c <= 118) {                                   // party boards one by one
    dtPose(dtEtParty[dtEtIdx], 1, 30 - (c - 64), 4, c % 2);
    dtSpr("spr_train_station_dtector", 0, 0, 0);
  } else if (c < 141) {
    dtPose(dt.cur, 1, 30 - (c - 119), 4, c % 2);
    dtSpr("spr_train_station_dtector", 0, 0, 0);
  } else if (c == 141) { dtPose(dt.cur, 0, 8, 4, 0); dtSpr("spr_train_station_dtector", 0, 0, 0); }
  else if (c == 142) { dtPoseF(dt.cur, 0, 32, 4, 0); dtSpr("spr_train_station_dtector", 0, 0, 0); }
  else if (c == 143) { dtPose(dt.cur, 0, 8, 4, 0); dtSpr("spr_train_station_dtector", 0, 0, 0); }
  else if (c <= 162) {                                   // main char departs left
    dtPose(dt.cur, 1, 8 - (c - 143), 4, c % 2);
    dtSpr("spr_train_station_dtector", 0, 0, 0);
  } else if (c <= 213) {                                 // missing chars board
    dtPose(dtEtMissing[dtEtIdx], 1, 30 - (c - 163), 4, c % 2);
    dtSpr("spr_train_station_dtector", 0, 0, 0);
  } else if (c == 214) dtSpr("spr_train_station_dtector", 0, 0, 1);
  else if (c == 215) dtSpr("spr_train_station_dtector", 0, 0, 2);
  else if (c <= 305) {                                   // train leaves (reverse scroll)
    dtSpr("spr_train_trail2_dtector", -90 + (c - 215), 0, 0);
    dtSpr("spr_train_trail2_dtector", -60 + (c - 215), 0, 1);
    dtSpr("spr_train_trail2_dtector", -30 + (c - 215), 0, 2);
    dtSpr("spr_train_trail2_dtector", c - 215, 0, 0);
    dtSpr("spr_train_dtector", -(c - 215), 0, 0);
    dtSpr("spr_train_dtector", 30 - (c - 215), 0, 1);
    dtSpr("spr_train_dtector", 60 - (c - 215), 0, 1);
    dtSpr("spr_train_dtector", 90 - (c - 215), 0, 1);
  } else if (c <= 315) {
    int s = c % 60;
    dtSpr("spr_train_trail2_dtector", s, 0, 0);
    dtSpr("spr_train_trail2_dtector", -30 + s, 0, 0);
    dtSpr("spr_train_trail2_dtector", -60 + s, 0, 0);
    dtSpr("spr_train_dtector", 0, 0, 1);
  } else {
    int s = c % 60;
    dtSpr("spr_train_trail2_dtector", s, 0, 0);
    dtSpr("spr_train_trail2_dtector", -30 + s, 0, 0);
    dtSpr("spr_train_trail2_dtector", -60 + s, 0, 0);
    dtSpr("spr_train_dtector", 0, 0, 4);
    int size = 9 * 6 + 30 + 2;                           // "THANK YOU"
    int reset = (c - 315) % size;
    dtEtMarquee("THANK YOU", reset);
    dtSpr("spr_question_dtector", 84 - reset, 0, 0);
  }
}

// ---- per-frame logic (60 Hz) ----
void dtFrame() {
  int f = dtStFrame++;
  dtFrames++;
  switch (dtSt) {
    case DT_BOOT: dtBootTick(f); break;
    case DT_TEXT: dtTextTick(); break;
    case DT_TEXTOK: dtOkTick(); break;
    case DT_STARTANIM: dtSaTick(); break;
    case DT_WALK: dtWalkTick(); break;
    case DT_STATS: case DT_MENU: case DT_MENUEXTRA:  // Step_0: pending encounter reopens walk
      if (dt.battleStart || dt.eventStart) { dtGo(DT_WALK); dtWalkEnter(false); }
      break;
    case DT_STATUSV: case DT_SHOWSPIRITS: case DT_DBSTATS: case DT_DOCKS:
      if (dtPgAlarm > 0 && --dtPgAlarm == 0) { dtPgAlarm = 6; dtPgPos++; }
      break;
    case DT_MAP: dtMapTick(); break;
    case DT_MAP5: dtMap5Tick(); break;
    case DT_CHANGE: dtChangeTick(); break;
    case DT_BATTLE: dtBtTick(); break;
    case DT_BSTART: dtBsTick(); break;
    case DT_SCAN: dtScTick(); break;
    case DT_CCALL: dtCcTick(); break;
    case DT_CDIGI: dtCdTick(); break;
    case DT_MATTACK: dtMaTick(); break;
    case DT_ATTACK: dtAkTick(); break;
    case DT_COLLISION: dtCoTick(); break;
    case DT_HIT: dtHiTick(); break;
    case DT_SREADY: dtSrTick(); break;
    case DT_CHECKD: dtChkTick(); break;
    case DT_DEPORT: dtDp2Tick(); break;
    case DT_POSITION: dtPoTick(); break;
    case DT_CLVL: dtClvlTick(); break;
    case DT_EVO: dtEvoTick(); break;
    case DT_EVOEN: dtEeTick(); break;
    case DT_SPCHECK: dtSpcTick(); break;
    case DT_SPIRITX: dtSpTick(); break;
    case DT_SPOFF: dtSoTick(); break;
    case DT_POWCUT: dtPcTick(); break;
    case DT_AEVO: dtAeTick(); break;
    case DT_DPOWER: dtDpwTick(); break;
    case DT_EVENT: dtEvTick(); break;
    case DT_DIGISTORM: dtDsTick(); break;
    case DT_DSTORMREC: dtDrTick(); break;
    case DT_TV: dtTvTick(); break;
    case DT_TVCATCH: dtTcTick(); break;
    case DT_MENUGAME: break;
    case DT_START1: dtS1Tick(); break;
    case DT_USE1: dtU1Tick(); break;
    case DT_ATTACK1: dtA1Tick(); break;
    case DT_HIT1: dtH1Tick(); break;
    case DT_MISS1: dtM1Tick(); break;
    case DT_FAIL1: dtF1Tick(); break;
    case DT_GAME2: dtG2Tick(); break;
    case DT_GAME2PTS: dtGpTick(); break;
    case DT_CAMP: dtCpTick(); break;
    case DT_BONUS: dtBnTick(); break;
    case DT_ENDEKO: dtEekTick(); break;
    case DT_ENDELUC: dtEelTick(); break;
    case DT_ENDTRAIN: dtEtTick(); break;
    case DT_CATCH: dtCaTick(); break;
    case DT_BCATCH: dtBcTick(); break;
    case DT_RSPIRIT: dtRsTick(); break;
    case DT_LSPIRIT: dtLsTick(); break;
    case DT_DELETE: dtDelTick(); break;
    default: break;
  }
}

// ---- shell + LCD ----
void dtFrameBG(const char* hint) {
  uint16_t palette[3][3] = {{0xB613,0x2184,0x9D50},{0xC637,0x31A5,0xAD74},{0xD5F0,0x49C4,0xC54D}};
  bg = palette[theme][0]; ink = palette[theme][1]; ghost = palette[theme][2];
  canvas.fillSprite(bg);
  canvas.fillRect(256, 0, 64, 240, 0x2124);
  canvas.setTextDatum(middle_center); canvas.setFont(&fonts::Font0); canvas.setTextSize(2);
  for (int i = 0; i < 3; i++) {
    canvas.fillCircle(288, 40 + i * 80, 20, 0x39E6); canvas.drawCircle(288, 40 + i * 80, 20, 0x5B29);
    canvas.setTextColor(0xE754); char k[2] = {(char)('A' + i), 0}; canvas.drawString(k, 288, 40 + i * 80);
  }
  canvas.setTextSize(1); canvas.setTextColor(ghost, bg); canvas.setTextDatum(top_left);
  canvas.drawString(hint, 16, 226);
}
void dtRenderLCD() {
  switch (dtSt) {
    case DT_BOOT: dtBootRender(dtStFrame); break;
    case DT_TEXT: dtTextRender(); break;
    case DT_TEXTOK: dtOkRender(); break;
    case DT_STARTANIM: dtSaRender(); break;
    case DT_WALK: dtWalkRender(); break;
    case DT_STATS: dtStatsRender(); break;
    case DT_MENU: dtSpr("spr_main_menu_dtector", 0, 0, dtMmIdx); break;
    case DT_STATUS: dtStatusRender(); break;
    case DT_STATUSV: dtStatusvRender(); break;
    case DT_SPIRITS: dtSpiritsRender(); break;
    case DT_SHOWSPIRITS: dtShowSpiritsRender(); break;
    case DT_MENUEXTRA: dtSpr("spr_menu_extra_dtector", 0, 0, dtMeIdx); break;
    case DT_DB: dtSpr("spr_database_dtector", 0, 0, dtDbCat); break;
    case DT_DBVIEW: dtDbViewRender(); break;
    case DT_DBSTATS: dtDbStatsRender(); break;
    case DT_DOCKS: dtDocksRender(); break;
    case DT_CHANGE: dtChangeRender(); break;
    case DT_MAP: dtMapRender(); break;
    case DT_CHANGEMAP: dtChangeMapRender(); break;
    case DT_MAP5: dtMap5Render(); break;
    case DT_BATTLE: dtBtRender(); break;
    case DT_BSTART: dtBsRender(); break;
    case DT_MBATTLE: dtSpr("spr_battle_menu_dtector", 0, 0, dtMbIdx); break;
    case DT_SCAN: dtScRender(); break;
    case DT_CCALL: dtCcRender(); break;
    case DT_CDIGI: dtCdRender(); break;
    case DT_MCALL: dtSpr("spr_call_menu_dtector", 0, 0, dtMcIdx); break;
    case DT_MATTACK: dtMaRender(); break;
    case DT_ATTACK: dtAkRender(); break;
    case DT_COLLISION: dtCoRender(); break;
    case DT_HIT: dtHiRender(); break;
    case DT_SREADY: dtSrRender(); break;
    case DT_CHECKD: dtChkRender(); break;
    case DT_DEPORT: dtDp2Render(); break;
    case DT_POSITION: dtPoRender(); break;
    case DT_CLVL: dtClvlRender(); break;
    case DT_EVO: dtEvoRender(); break;
    case DT_EVOEN: dtEeRender(); break;
    case DT_SPCHECK: dtSpcRender(); break;
    case DT_SPSEL: dtSsRender(); break;
    case DT_SPIRITX: dtSpRender(); break;
    case DT_MSPIRIT: dtSpr("spr_spirit_menu_dtector", 0, 0, dtMsIdx); break;
    case DT_SPOFF: dtSoRender(); break;
    case DT_POWCUT: dtPcRender(); break;
    case DT_AEVO: dtAeRender(); break;
    case DT_DPOWER: dtDpwRender(); break;
    case DT_EVENT: dtEvRender(); break;
    case DT_DIGISTORM: dtDsRender(); break;
    case DT_DSTORMREC: dtDrRender(); break;
    case DT_TV: dtTvRender(); break;
    case DT_TVCATCH: dtTcRender(); break;
    case DT_MENUGAME: dtSpr("spr_menu_game_dtector", 0, 0, dtMgIdx); break;
    case DT_START1: dtS1Render(); break;
    case DT_USE1: dtU1Render(); break;
    case DT_ATTACK1: dtA1Render(); break;
    case DT_HIT1: dtH1Render(); break;
    case DT_MISS1: dtM1Render(); break;
    case DT_FAIL1: dtF1Render(); break;
    case DT_GAME2: dtG2Render(); break;
    case DT_GAME2PTS: dtGpRender(); break;
    case DT_CAMP: dtCpRender(); break;
    case DT_BONUS: dtBnRender(); break;
    case DT_ENDEKO: dtEekRender(); break;
    case DT_ENDELUC: dtEelRender(); break;
    case DT_ENDTRAIN: dtEtRender(); break;
    case DT_CATCH: dtCaRender(); break;
    case DT_BCATCH: dtBcRender(); break;
    case DT_RSPIRIT: dtRsRender(); break;
    case DT_LSPIRIT: dtLsRender(); break;
    case DT_DELETE: dtDelRender(); break;
    default: dtSpr("spr_scan_dtector", 0, 0, 4); break;
  }
}
void dtRender() {
  const char* hint = "A/B/C: ANY KEY";
  if (dtSt == DT_BOOT) {
    if (dtBootMenu == 0) hint = "A/B/C: SCAN";
    else if (dtBootMenu == 4) hint = "B: NEXT CHAR  A: GO  C: REDO";
    else hint = "WAIT...";
  } else if (dtSt == DT_TEXT) hint = "B: LETTER(hold:run)  A: PICK  C: -";
  else if (dtSt == DT_TEXTOK) hint = "A: OK  B: EDIT";
  else if (dtSt == DT_STARTANIM) hint = "CAPTURE OPENER";
  else if (dtSt == DT_WALK) hint = "TAP: STEP  A: STATS  B: MENU";
  else if (dtSt == DT_STATS) hint = "A: NEXT PAGE  C: BACK";
  else if (dtSt == DT_MENU) hint = "A: ENTER  B: NEXT  C: BACK  HOLD B: EXTRA";
  else if (dtSt == DT_STATUS) hint = "B: NEXT CHAR  A: VIEW  C: BACK";
  else if (dtSt == DT_STATUSV) hint = "B: NEXT PAGE  C: BACK";
  else if (dtSt == DT_SPIRITS) hint = "B: NEXT SPIRIT  A: VIEW  C: BACK";
  else if (dtSt == DT_SHOWSPIRITS) hint = "A/B: PAGES  C: BACK";
  else if (dtSt == DT_MENUEXTRA) hint = "A: ENTER  B: NEXT  C: WALK  HOLD B: MENU";
  else if (dtSt == DT_DB) hint = "B: CATEGORY  A: LIST  C: BACK";
  else if (dtSt == DT_DBVIEW) hint = "B: NEXT  A: DETAIL  C: BACK";
  else if (dtSt == DT_DBSTATS) hint = "B: PAGE  A: TO DOCK  C: BACK";
  else if (dtSt == DT_DOCKS) hint = "B: DOCK  A: SWAP  C: BACK";
  else if (dtSt == DT_MAP) hint = "B: SCROLL/AREA  A: SELECT  C: BACK";
  else if (dtSt == DT_CHANGEMAP) hint = "A: TRAVEL  C: BACK";
  else if (dtSt == DT_MAP5) hint = "A: SELECT  C: BACK";
  else if (dtSt == DT_BATTLE) hint = "A/B: FIGHT  C x4: ESCAPE";
  else if (dtSt == DT_MBATTLE) hint = "A: ENTER  B: NEXT  C: DPOWER";
  else if (dtSt == DT_SCAN) hint = "HOLD B: SCAN  A: BIT  C: BACK";
  else if (dtSt == DT_MCALL) hint = "A: ENTER  B: NEXT  C: DPOWER";
  else if (dtSt == DT_MATTACK) hint = "B: MOVE  A: GO  C: SPIRIT";
  else if (dtSt == DT_MSPIRIT) hint = "A: ENTER  B: NEXT  C: DPOWER";
  else if (dtSt == DT_SPSEL) hint = "B: SPIRIT  A: EVOLVE  C: BACK";
  dtFrameBG(hint);
  dtRenderLCD();
  canvas.pushSprite(0, 0);
}

// ---- input: firmware A=->39 confirm, B=down40 select, B-hold=left37, C=up38 ----
void dtKeyGml(int vk, bool hold) {
  switch (dtSt) {
    case DT_BOOT: dtBootKeyGml(vk); break;
    case DT_TEXT:
      if (vk == 37) { dtTxtPosLeft = !dtTxtPosLeft; dtSound("dv1sel"); }
      else if (vk == 40) { dtTxtHeld = hold; if (!hold || true) dtTextCycle(); }
      else if (vk == 39) dtTextAdvance();
      else if (vk == 38) {  // cancel: back to the menu that opened the entry
        dtSound("dv1cancel");
        if (dtTxtLastMenu == 1) { dtGo(DT_MENUEXTRA); dtMenuExtraEnter(); }
        else if (dtTxtLastMenu == 2) { dtMbEnter(); dtMbIdx = 2; }
      }
      break;
    case DT_TEXTOK:
      if (vk == 39) dtOkConfirm();
      else if (vk == 40 && dtOkNoErr) {  // back to editor at slot 4
        dtGo(DT_TEXT); dtTextEnter(dtTxtLastMenu);
        dtTxtLetter = 4; dtTxtSel = dtOkSel;
        for (int i = 0; i < 5; i++) dtTxtText[i] = dtOkKeep[i];
      }
      break;
    case DT_WALK:
      if (dtWalkHappy || dtWalkSad) break;
      if (vk == 39) { dtSound("dv1sel"); dtGo(DT_STATS); dtStatsEnter(); }
      else if (vk == 40 || vk == 37) { dtSound("dv1sel"); dtGo(DT_MENU); dtMenuEnter(); }
      break;
    case DT_STATS:  // obj_stats
      if (vk == 39) { dtSound("dv1sel"); dtStatsPage = (dtStatsPage + 1) % 7; }
      else if (vk == 40) dtSound("dv1cancel");
      else if (vk == 38) { dtSound("dv1sel"); dtGo(DT_WALK); dtWalkEnter(false); }
      break;
    case DT_MENU: {  // obj_main_menu
      if (vk == 39) {
        if (dt.defeat) {
          if (dtMmIdx == 3) { dtSound("dv1sel"); dtCampEnter(); }
          else dtSound("dv1cancel");
        } else if (dtMmIdx == 0) {
          dtSound("dv1sel");
          if (dt.area == 12) { dtGo(DT_MAP5); dtMap5Enter(); }
          else { dtGo(DT_MAP); dtMapEnter(); }
        } else if (dtMmIdx == 1) {
          dtSound("dv1sel"); dtGo(DT_STATUS); dtStatusEnter();
        } else if (dtMmIdx == 2) {
          if (dtAnySpiritUnlocked()) { dtSound("dv1sel"); dtGo(DT_SPIRITS); dtSpiritsEnter(); }
          else dtSound("dv1cancel");
        } else if (dtMmIdx == 3) { dtSound("dv1sel"); dtCampEnter(); }
        else dtSound("dv1cancel");  // connect cut
      } else if (vk == 40) { dtSound("dv1sel"); dtMmIdx = (dtMmIdx + 1) % 5; }
      else if (vk == 38) { dtSound("dv1sel"); dtGo(DT_WALK); dtWalkEnter(false); }
      else if (vk == 37) { dtSound("dv1sel"); dtGo(DT_MENUEXTRA); dtMenuExtraEnter(); }
      break;
    }
    case DT_STATUS:  // obj_status: cycle chars
      if (vk == 39) { dtSound("dv1sel"); dtGo(DT_STATUSV); dtStatusvEnter(dtStCur); }
      else if (vk == 40) {
        dtSound("dv1sel");
        dtStCur = (dtStCur + 1) % 6;
        while (!dt.charParty[dtStCur]) dtStCur = (dtStCur + 1) % 6;
      } else if (vk == 38) { dtSound("dv1cancel"); dtGo(DT_MENU); dtMenuEnter(); dtMmIdx = 1; }
      break;
    case DT_STATUSV:  // obj_status_view (A unused in GML)
      if (vk == 40) { dtSound("dv1sel"); dtSvPage = (dtSvPage + 1) % 4; }
      else if (vk == 38) { dtSound("dv1cancel"); dtGo(DT_STATUS); dtStatusEnter(); dtStCur = dtSvChar; }
      break;
    case DT_SPIRITS:  // obj_spirits
      if (vk == 39) { dtSound("dv1sel"); dtGo(DT_SHOWSPIRITS); dtShowSpiritsEnter(100 + dtSpCur); }
      else if (vk == 40) {
        dtSound("dv1sel");
        dtSpCur = (dtSpCur + 1) % 12;
        while (!dt.spiritsObtained[dtSpCur]) dtSpCur = (dtSpCur + 1) % 12;
      } else if (vk == 38) { dtSound("dv1cancel"); dtGo(DT_MENU); dtMenuEnter(); dtMmIdx = 2; }
      break;
    case DT_SHOWSPIRITS:  // obj_show_spirits (A/B identical page toggle)
      if (vk == 39 || vk == 40) {
        if (!dtSsSwappable()) dtSound("dv1cancel");
        else {
          dtSound("dv1sel");
          if (dtSsPage == 0) dtSsPage = 1;
          else dtSsPage = dtSsPage == 1 ? 2 : 1;
        }
      } else if (vk == 38) {
        if (dtSsPage == 0) { dtSound("dv1cancel"); dtGo(DT_SPIRITS); dtSpiritsEnter(); dtSpCur = (dtSsId - 100); }
        else { dtSound("dv1cancel"); dtSsPage = 0; }
      }
      break;
    case DT_MENUEXTRA:  // obj_menu_extra
      if (vk == 39) {
        if (dt.defeat) dtSound("dv1cancel");
        else if (dtMeIdx == 0) { dtSound("dv1sel"); dtGo(DT_DB); dtDbCat = 0; }
        else if (dtMeIdx == 1) { dtSound("dv1sel"); dtGo(DT_TEXT); dtTextEnter(1); }
        else if (dtMeIdx == 2) { dtSound("dv1sel"); dtMgEnter(); }
        else { dtSound("dv1sel"); dtTvEnter(); }
      } else if (vk == 40) { dtSound("dv1sel"); dtMeIdx = (dtMeIdx + 1) % 4; }
      else if (vk == 38) { dtSound("dv1sel"); dtGo(DT_WALK); dtWalkEnter(false); }
      else if (vk == 37) { dtSound("dv1sel"); dtGo(DT_MENU); dtMenuEnter(); }
      break;
    case DT_EVENT: dtEvKey(vk); break;
    case DT_DIGISTORM:                                    // ->/↓ count during 0..81
      if ((vk == 39 || vk == 40) && dtDsC >= 0 && dtDsC <= 81) dtDsPress++;
      break;
    case DT_DSTORMREC: break;                             // no keys
    case DT_TV: break;                                    // keys via dtLaneKey (raw press/release)
    case DT_MENUGAME: dtMgKey(vk); break;
    case DT_USE1: dtU1Key(vk); break;
    case DT_GAME2PTS: dtGpKey(vk); break;
    case DT_CAMP: dtCpKey(vk); break;
    case DT_ENDTRAIN: dtEtKey(vk); break;
    case DT_DB:  // obj_database: category
      if (vk == 39) {
        dtDbViewBuild(dtDbCat);
        if (dtDvN > 0) { dtSound("dv1sel"); dtGo(DT_DBVIEW); }
        else dtSound("dv1cancel");
      } else if (vk == 40) { dtSound("dv1sel"); dtDbCat = (dtDbCat + 1) % 6; }
      else if (vk == 38) { dtSound("dv1cancel"); dtGo(DT_MENUEXTRA); dtMenuExtraEnter(); }
      break;
    case DT_DBVIEW:  // obj_dabase_view
      if (vk == 39) { dtSound("dv1sel"); dtGo(DT_DBSTATS); dtDbStatsEnter(dtDvIds[dtDvCur], dtDvCur); }
      else if (vk == 40) { dtSound("dv1sel"); dtDvCur = (dtDvCur + 1) % dtDvN; }
      else if (vk == 38) {
        dtSound("dv1cancel");
        dtDbCat = (int)dtDbType(dtDvIds[dtDvCur]);
        for (int i = 0; i < 6; i++) if (dtDbCatType[i] == dtDbType(dtDvIds[dtDvCur])) dtDbCat = i;
        dtGo(DT_DB);
      }
      break;
    case DT_DBSTATS:  // obj_database_stats
      if (vk == 39) {
        int8_t lv; memcpy_P(&lv, &dtDb[dtDsId].lv, 1);
        if (lv != -4 && !dtInDocks(dtDsId)) {
          dtSound("dv1sel"); dtGo(DT_DOCKS); dtDocksEnter();
        } else dtSound("dv1cancel");
      } else if (vk == 40) { dtSound("dv1sel"); dtDsPage = (dtDsPage + 1) % 2; }
      else if (vk == 38) { dtSound("dv1cancel"); dtGo(DT_DBVIEW); dtDvCur = dtDsLast; }
      break;
    case DT_DOCKS:  // obj_docks (A silent in GML)
      if (vk == 39) {
        if (dtDkPage == 0) dtDkPage = 1;
        else { dtGo(DT_CHANGE); dtChangeEnter(dt.docks[dtDkDock], dtDsId, dtDkDock); }
      } else if (vk == 40) { dtSound("dv1sel"); dtDkDock = (dtDkDock + 1) % 4; }
      else if (vk == 38) {
        if (dtDkPage == 0) { dtSound("dv1cancel"); dtGo(DT_DBSTATS); dtDbStatsEnter(dtDsId, dtDsLast); }
        else dtDkPage = 0;
      }
      break;
    case DT_MAP: {  // obj_map (all keys dead while auto-scrolling, per GML current_menu==1)
      if (!dtMapScroll) {
        if (vk == 39) {
          if (dtMapChange == 0) {
            dtMapChange = 1; dtMapAux = dt.area;
            if (dtMapMap != dtAreaToMap(dt.area)) dtMapAux = dtMapMap * 3;
            dtSound("dv1sel");
          } else { dtSound("dv1sel"); dtGo(DT_CHANGEMAP); dtChangeMapEnter(dtMapAux, dtMapMap); }
        } else if (vk == 40) {
          if (dtMapChange == 0) { dtSound("dv1sel"); dtMapScroll = 1; dtMapAl0 = 6; }
          else {
            dtSound("dv1sel");
            dtMapAux++;
            if (dtMapAux > dtMapMap * 3 + 2) dtMapAux = dtMapMap * 3;
          }
        } else if (vk == 38) {
          if (dtMapChange == 1) { dtMapChange = 0; dtSound("dv1cancel"); }
          else { dtSound("dv1cancel"); dtGo(DT_MENU); dtMenuEnter(); }
        }
      }
      break;
    }
    case DT_CHANGEMAP:  // obj_change_map (distance previewed BEFORE current_area is reassigned)
      if (vk == 39) {
        dtSound("dv1sel");
        int d = dtChangeMapDistance();
        dt.area = dtCmAux; dt.distance = d;
        dtSaveNow();
        dtGo(DT_WALK); dtWalkEnter(false);
      } else if (vk == 40) dtSound("dv1cancel");
      else if (vk == 38) {
        dtSound("dv1cancel");
        if (dt.area != 12) { dtGo(DT_MAP); dtMapEnter(); dtMapMap = dtCmMap; dtMapAux = dtCmAux; dtMapChange = 1; }
        else { dtGo(DT_MAP5); dtMap5Enter(); }
      }
      break;
    case DT_MAP5:  // obj_map5 (B unused in GML)
      if (vk == 39) {
        dtSound("dv1sel");
        if (dtM5Cur == 0) dtM5Cur = 1;
        else { dtGo(DT_CHANGEMAP); dtChangeMapEnter(12, 0); }
      } else if (vk == 38) {
        dtSound("dv1cancel");
        if (dtM5Cur == 0) { dtGo(DT_MENU); dtMenuEnter(); }
        else dtM5Cur = 0;
      }
      break;
    case DT_BATTLE: dtBtKey(vk); break;
    case DT_MBATTLE: dtMbKey(vk); break;
    case DT_SCAN: dtScKey(vk); break;
    case DT_MCALL: dtMcKey(vk); break;
    case DT_MATTACK: dtMaKey(vk); break;
    case DT_SPCHECK: break;              // no keys while the gate animates
    case DT_SPSEL: dtSsKey(vk); break;   // obj_spirit_select
    case DT_MSPIRIT: dtMsKey(vk); break;
    default: break;
  }
}
void dtLaneKey(char key, bool down) {       // raw press/release for GAME2 lanes & TV scan
  if (dtSt == DT_GAME2) dtG2KeyRaw(key, down);
  else if (dtSt == DT_TV) dtTvKeyRaw(key, down);
}
bool dtG2RawKeys() { return dtSt == DT_GAME2 || dtSt == DT_TV; }
void dtKey(char key, bool hold) {
  if (dtSt == DT_GAME2 || dtSt == DT_TV) { dtLaneKey(key, true); return; }
  if (key == 'A') dtKeyGml(39, hold);
  else if (key == 'B') dtKeyGml(hold ? 37 : 40, hold);
  else if (key == 'C') dtKeyGml(38, hold);
}
void dtTapStep() {  // tap the LCD = one step (Keyboard_32 parity)
  if (dtSt == DT_WALK) { dtSound("dv1shake"); dtWalkStepAdd(); }
}

// ---- shake step (obj_dtector Step_0: Y-axis delta > 0.5, 5f cooldown -> vk_space) ----
bool dtImuOk = false;
float dtPrevY = 0;
int dtShakeCd = 0;
void dtSampleImu() {
  if (!dtImuOk) return;
  M5.Imu.update();
  float ax, ay, az;
  M5.Imu.getAccelData(&ax, &ay, &az);
  float d = fabsf(ay - dtPrevY);
  dtPrevY = ay;
  if (dtShakeCd > 0) dtShakeCd--;
  if (d > 0.5f && dtShakeCd == 0 && dtSt == DT_WALK) {
    dtShakeCd = 5;
    dtSound("dv1shake");
    dtWalkStepAdd();
  }
}

// ---- 60 Hz driver ----
void dtTick() {
  static bool inited = false;   // selector entry skips the boot hook
  if (!inited) { inited = true; dtLoad(); }
  static uint32_t last = 0;
  if (dtPaused) { last = millis(); return; }
  dtSampleImu();
  uint32_t now = millis();
  if (!last) last = now;
  while (now - last >= 16) { last += 16; dtFrame(); if (dtStFrame > 120000) dtStFrame = 100000; }
}

// ---- serial QA ----
void dtReportState() {
  Serial.printf("{\"st\":\"%s\",\"bootMenu\":%d,\"bootCnt\":%d,\"char\":%d,\"steps\":%ld,\"dist\":%ld,\"dpower\":%ld,"
                "\"level\":%d,\"area\":%d,\"docks\":[%d,%d,%d,%d],\"newGame\":%d,\"party\":[%d,%d,%d,%d,%d,%d],"
                "\"wins\":%ld,\"battles\":%ld,\"screenOff\":%d,\"defeat\":%d}\n",
                dtStateNames[dtSt], dtBootMenu, dtBootCounter, dt.cur, (long)dt.steps, (long)dt.distance, (long)dt.dpower,
                dt.level, dt.area, dt.docks[0], dt.docks[1], dt.docks[2], dt.docks[3],
                dt.newGame ? 1 : 0, dt.charParty[0], dt.charParty[1], dt.charParty[2],
                dt.charParty[3], dt.charParty[4], dt.charParty[5],
                (long)dt.wins, (long)dt.battles, screenOff ? 1 : 0, dt.defeat ? 1 : 0);
}
void dtCommand(String s) {
  static bool dtQaInited = false;   // serial entry can arrive before the boot hook
  if (!dtQaInited) { dtQaInited = true; dtLoad(); }
  if (s == "state") dtReportState();
  else if (s == "reset") { dtDefaults(); dtBuildStats(); dtSaveNow(); dtSt = DT_BOOT; dtBootMenu = 0; dtBootCounter = 0; dtBootAlarm = 3; Serial.println("DT reset"); }
  else if (s == "pause") { dtPaused = true; Serial.println("DT paused"); }
  else if (s == "run") { dtPaused = false; Serial.println("DT running"); }
  else if (s.startsWith("adv ")) { long n = s.substring(4).toInt(); for (long i = 0; i < n; i++) dtFrame(); Serial.println("DT adv ok"); }
  else if (s.startsWith("step ")) { long n = s.substring(5).toInt(); for (long i = 0; i < n; i++) dtWalkStepAdd(); Serial.printf("DT steps %ld dist %ld dpower %ld\n", (long)dt.steps, (long)dt.distance, (long)dt.dpower); }
  else if (s == "text") { dtGo(DT_TEXT); dtTextEnter(0); Serial.println("DT text entry"); }
  else if (s == "walk") { dtGo(DT_WALK); dtWalkEnter(false); Serial.println("DT walk"); }
  else if (s.startsWith("unlock ")) {  // QA: unlock a db entry (mirrors .unlock = true)
    int i = -1; sscanf(s.c_str(), "unlock %d", &i);
    if (i >= 0 && i < 141) { dt.dbUnlocked[i] = true; Serial.printf("DT unlocked %d\n", i); }
    else Serial.println("DT db range 0..140");
  }
  else if (s.startsWith("db ") || s == "db") {  // dump a db entry: dt db <idx>
    int i = -1; sscanf(s.c_str(), "db %d", &i);
    if (i >= 0 && i < 141) {
      DtDb e; memcpy_P(&e, &dtDb[i], sizeof(e));
      Serial.printf("DT db %d %s #%u lv%d hp%d el%d en%d cr%d ab%d code=%.5s evo%d live hp%d en%d cr%d ab%d\n",
                    i, e.name, e.dex, e.lv, e.hp, e.el, e.en, e.cr, e.ab, e.code, e.evo,
                    dtHp[i], dtEn[i], dtCr[i], dtAb[i]);
    } else Serial.println("DT db range 0..140");
  }
  else if (s.startsWith("area ")) {  // QA: set current area (mirrors current_area for map tests)
    int i = -1; sscanf(s.c_str(), "area %d", &i);
    if (i >= 0 && i <= 12) { dt.area = i; Serial.printf("DT area %d\n", i); }
    else Serial.println("DT area range 0..12");
  }
  else if (s == "txt") Serial.printf("DT txt st=%s slot=%d sel=%d first=%d held=%d kt=%d text=%d,%d,%d,%d,%d paused=%d\n",
                                     dtStateNames[dtSt], dtTxtLetter, dtTxtSel, dtTxtFirst ? 1 : 0,
                                     dtTxtHeld ? 1 : 0, dtTxtKeyTimer, dtTxtText[0], dtTxtText[1],
                                     dtTxtText[2], dtTxtText[3], dtTxtText[4], dtPaused ? 1 : 0);
  else if (s == "ch") Serial.printf("DT ch st=%s counter=%d alarm=%d cur=%d new=%d dock=%d\n",
                                    dtStateNames[dtSt], dtChCounter, dtChAlarm, dtChCur, dtChNew, dtChDock);
  else if (s == "bt") Serial.printf("DT bt st=%s foe=%d mine=%d hpE=%d hpM=%d mvE=%d mvM=%d call=%d "
                                    "evoTurn=%d finish=%d ctrlLv=%d inc=%d/%d/%d boss=%d last=%d "
                                    "next=%d/%d cs=%d,%d,%d,%d,%d,%d\n",
                                    dtStateNames[dtSt], dtBEnemy, dtBMine, dtBEnemyHp, dtBMineHp,
                                    dtBEnemyMove, dtBMineMove, dtBCallPower, dtBEvoTurn ? 1 : 0,
                                    dt.finishBattleEvent ? 1 : 0, dtBCtrlLevel,
                                    dtBIncEn, dtBIncCr, dtBIncAb, dtBIsBoss ? 1 : 0, dtBIsLastBoss ? 1 : 0,
                                    dt.nextUp, dt.nextDown,
                                    dt.cs[0][0], dt.cs[1][0], dt.cs[2][0], dt.cs[3][0], dt.cs[4][0], dt.cs[5][0]);
  else if (s == "spirits") {
    Serial.print("DT spirits ob:");
    for (int i = 0; i < 12; i++) Serial.printf("%d,", dt.spiritsObtained[i] ? 1 : 0);
    Serial.print(" un:");
    for (int i = 0; i < 12; i++) Serial.printf("%d,", dt.spiritsUnlocked[i] ? 1 : 0);
    Serial.println();
  }
  else if (s.startsWith("dbg")) {  // QA: live internals of the active battle state
    long seq = -1; sscanf(s.c_str(), "dbg %ld", &seq);   // echo caller sequence
    Serial.printf("DT dbg seq=%ld st=%s paused=%d fr=%lu", seq, dtStateNames[dtSt],
                  dtPaused ? 1 : 0, (unsigned long)dtFrames);
    switch (dtSt) {
      case DT_ATTACK:   Serial.printf(" anim=%d pos=%d al0=%d al1=%d", dtAkAnim, dtAkPos, dtAkAl0, dtAkAl1); break;
      case DT_COLLISION: Serial.printf(" pos=%d al0=%d", dtCoPos, dtCoAl0); break;
      case DT_HIT:      Serial.printf(" anim=%d pos=%d al0=%d al1=%d", dtHiAnim, dtHiPos, dtHiAl0, dtHiAl1); break;
      case DT_SREADY:   Serial.printf(" c=%d al0=%d al1=%d cost=%d", dtSrCounter, dtSrAl0, dtSrAl1, dtSrCost); break;
      case DT_DEPORT:   Serial.printf(" disp=%d ma=%d al0=%d", dtDp2Display, dtDp2Move, dtDp2Al0); break;
      case DT_POSITION: Serial.printf(" c=%d al0=%d", dtPoCounter, dtPoAl0); break;
      case DT_CLVL:     Serial.printf(" c=%d al0=%d dir=%d", dtClCounter, dtClAl0, dtClDir); break;
      case DT_CCALL:    Serial.printf(" sel=%d al0=%d al1=%d last=%d", dtCcSel, dtCcAl0, dtCcAl1, dtCcLast); break;
      case DT_CDIGI:    Serial.printf(" c=%d al=%d", dtCdCounter, dtCdAlarm); break;
      case DT_CHECKD:   Serial.printf(" c=%d al0=%d last=%d img=%d", dtChkCounter, dtChkAl0, dtChkLast, dtChkImage); break;
      case DT_SPIRITX:  Serial.printf(" c=%d al=%d", dtSpCounter, dtSpAlarm); break;
      case DT_SPSEL:    Serial.printf(" sel=%d", dtSsCur); break;
      case DT_SPOFF:    Serial.printf(" c=%d al=%d", dtSoCounter, dtSoAlarm); break;
      case DT_EVENT:    Serial.printf(" an=%d an2=%d pr=%d disc=%d", dtEvAnim, dtEvAnim2, dtEvPresses, dtEvDiscrep ? 1 : 0); break;
      case DT_DIGISTORM: Serial.printf(" c=%d al=%d pr=%d out=%d cap=%d tel=%d idx=%d n=%d", dtDsC, dtDsAl, dtDsPress, dtDsOut, dtDsCap ? 1 : 0, dtDsTel ? 1 : 0, dtDsIdx, dtDsListN); break;
      case DT_DSTORMREC: Serial.printf(" c=%d idx=%d n=%d", dtDrC, dtDrIdx, dtDrListN); break;
      case DT_TV:       Serial.printf(" menu=%d c=%d conf=%d scan=%d", dtTvMenu, dtTvC, dtTvConf ? 1 : 0, dtTvScan ? 1 : 0); break;
      case DT_TVCATCH:  Serial.printf(" c=%d id=%d last=%d", dtTcC, dtTcId, dtTcLast); break;
      case DT_MENU:     Serial.printf(" idx=%d", dtMmIdx); break;
      case DT_MENUEXTRA: Serial.printf(" idx=%d", dtMeIdx); break;
      case DT_MENUGAME: Serial.printf(" idx=%d", dtMgIdx); break;
      case DT_START1:   Serial.printf(" c=%d al=%d tgt=%d id=%d", dtS1C, dtS1Al, dtS1Target, dtS1Id); break;
      case DT_USE1:     Serial.printf(" an=%d tgt=%d", dtU1Anim, dtS1Target); break;
      case DT_ATTACK1:  Serial.printf(" an=%d mp=%d scan=%d", dtA1Anim, dtA1Mp, dtA1Scan); break;
      case DT_HIT1:     Serial.printf(" c=%d brk=%d", dtH1C, dtH1Break); break;
      case DT_MISS1: case DT_FAIL1: Serial.printf(" c=%d", dtSt == DT_MISS1 ? dtM1C : dtF1C); break;
      case DT_GAME2:    Serial.printf(" st=%d sc=%d ship=%d sp=%d lv=%d tot=%d fin=%d lives=%d al0=%d",
                                      dtG2State, dtG2Scroll, dtG2Ship, dtG2Speed, dtG2Level, dtG2Total, dtG2Finish, dtG2Lives, dtG2Al0); break;
      case DT_GAME2PTS: Serial.printf(" c=%d tot=%d", dtGpC, dtGpTotal); break;
      case DT_CAMP:     Serial.printf(" menu=%d pos=%d an=%d", dtCpMenu, dtCpPos, dtCpAnim); break;
      case DT_BONUS:    Serial.printf(" c=%d type=%d last=%d", dtBnC, dtBnType, dtBnLast); break;
      case DT_ENDEKO:   Serial.printf(" c=%d", dtEkC); break;
      case DT_ENDELUC:  Serial.printf(" c=%d", dtElC); break;
      case DT_ENDTRAIN: Serial.printf(" c=%d idx=%d pn=%d mn=%d", dtEtC, dtEtIdx, dtEtPartyN, dtEtMissingN); break;
      case DT_BSTART:   Serial.printf(" c=%d al=%d boss=%d", dtBsCounter, dtBsAlarm, dtBIsBoss ? 1 : 0); break;
      case DT_MBATTLE:  Serial.printf(" idx=%d", dtMbIdx); break;
      case DT_MCALL:    Serial.printf(" idx=%d", dtMcIdx); break;
      case DT_MATTACK:  Serial.printf(" menu=%d idx=%d c=%d al=%d", dtMaMenu, dtMaIdx, dtMaCounter, dtMaAlarm); break;
      case DT_MSPIRIT:  Serial.printf(" idx=%d", dtMsIdx); break;
      default: break;
    }
    Serial.printf(" hpE=%d hpM=%d\n", dtBEnemyHp, dtBMineHp);
  }
  else if (s.startsWith("hpe ")) { long n = s.substring(4).toInt(); dtBEnemyHp = n; Serial.printf("DT hpe %ld\n", n); }
  else if (s.startsWith("hpm ")) { long n = s.substring(4).toInt(); dtBMineHp = n; Serial.printf("DT hpm %ld\n", n); }
  else if (s.startsWith("nxt ")) { int a = -1, b = -1; sscanf(s.c_str(), "nxt %d %d", &a, &b);
    if (a >= 0 && b >= 0) { dt.nextUp = a; dt.nextDown = b; Serial.printf("DT nxt %d/%d\n", a, b); } }
  else if (s.startsWith("spirit ")) { int i = -1, ob = -1, un = -1;
    sscanf(s.c_str(), "spirit %d %d %d", &i, &ob, &un);
    if (i >= 0 && i < 12 && ob >= 0) {
      dt.spiritsObtained[i] = ob;
      dt.spiritsUnlocked[i] = un >= 0 ? un : ob;
      Serial.printf("DT spirit %d ob=%d un=%d\n", i, ob, dt.spiritsUnlocked[i] ? 1 : 0);
    }
  }
  else if (s == "sc") Serial.printf("DT sc st=%s menu=%d blink=%d posX=%d last=%d n=%d bits=%d,%d,%d "
                                    "live=%d al=%d,%d,%d,%d\n",
                                    dtStateNames[dtSt], dtScMenu, dtScBlink, dtScPosX, dtScLast, dtScN,
                                    dtScScan[0], dtScScan[1], dtScScan[2], dtScLive ? 1 : 0,
                                    dtScAl0, dtScAl1, dtScAl2, dtScAl3);
  else if (s.startsWith("dist ")) { long n = s.substring(5).toInt(); if (n >= 0) { dt.distance = n; Serial.printf("DT dist %ld\n", n); } }
  else if (s.startsWith("dp ")) { long n = s.substring(3).toInt(); if (n >= 0 && n <= 99) { dt.dpower = n; Serial.printf("DT dp %ld\n", n); } }
  else if (s.startsWith("lvl ")) { long n = s.substring(4).toInt(); if (n >= 1 && n <= 99) { dt.level = n; dtBuildStats(); Serial.printf("DT lvl %ld\n", n); } }
  else if (s.startsWith("foe ")) { int i = -1; sscanf(s.c_str(), "foe %d", &i);
    if (i >= 0 && i < 141) { dtBEnemy = i; dtBEnemyHp = dtHp[i]; Serial.printf("DT foe %d\n", i); } }
  else if (s.startsWith("dock ")) { int a = -1, b = -2; sscanf(s.c_str(), "dock %d %d", &a, &b);
    if (a >= 0 && a < 4 && b >= -1 && b < 141) { dt.docks[a] = b; Serial.printf("DT dock %d = %d\n", a, b); } }
  else if (s == "sadroll") { dt.finishBattleEvent = true; dtWalkEnter(false, true); Serial.println("DT sadroll"); }  // QA: re-arm post-defeat sad walk (one more 50% delete roll)
  else if (s == "event") { dtEvEnter(); Serial.println("DT event"); }             // QA: force the walk encounter dispatcher
  else if (s.startsWith("party ")) { int a = -1, b = -1; sscanf(s.c_str(), "party %d %d", &a, &b);
    if (a >= 0 && a < 6 && b >= 0 && b <= 1) { dt.charParty[a] = b; Serial.printf("DT party %d = %d\n", a, b); } }
  else if (s.startsWith("irv ")) { int n = -1; sscanf(s.c_str(), "irv %d", &n);
    if (n >= 0) { dtIrandOv = n; Serial.printf("DT irv %d\n", n); } }             // QA: next irandom returns n (clamped)
  else if (s.startsWith("fin ")) { int n = -1; sscanf(s.c_str(), "fin %d", &n);
    if (n == 0 || n == 1) { dt.finishBattleEvent = n; Serial.printf("DT fin %d\n", n); } }
  else if (s.startsWith("ng ")) { int n = -1; sscanf(s.c_str(), "ng %d", &n);
    if (n == 0 || n == 1) { dt.newGame = n; Serial.printf("DT ng %d\n", n); } }
  else if (s.startsWith("lb ")) { int n = -1; sscanf(s.c_str(), "lb %d", &n);
    if (n == 0 || n == 1) { dt.lastBossUnlocked = n; Serial.printf("DT lb %d\n", n); } }
  else if (s == "walkh") { dtGo(DT_WALK); dtWalkEnter2(true, false); Serial.println("DT walkh"); }  // QA: obj_char(happy=true)
  else if (s == "g2row") {                                     // QA: dump obstacle rows
    Serial.printf("DT g2row n=%d rows=", dtG2N);
    for (int i = 0; i < dtG2N; i++) Serial.printf("%x", dtG2Rows[i] & 7);
    Serial.println();
  }
  else Serial.println("DT commands: state reset pause run adv N step N db <idx> area N dist N dp N lvl N dock <i> <id> foe N bt sc ch txt");
}

// ---- hook chaining: slot 4 uses dtInit/dtSaveNow, others fall through ----
void (*dtPrevInit)() = nullptr;
void (*dtPrevSave)() = nullptr;
void dtInit() {          // restore the runtime state like d3Init/dpInit do:
  dtLoad();              // an unfinished boot chain resumes at BOOT, a started
  dtImuOk = M5.Imu.begin();  // game lands back in WALK instead of replaying boot
  if (dt.start) { dtSt = DT_BOOT; dtBootMenu = 0; dtBootCounter = 0; dtBootAlarm = 3; }
  else { dtSt = DT_WALK; dtWalkEnter(false); }
}
void dtChainedInit() { if (deviceApp == 4) dtInit(); else if (dtPrevInit) dtPrevInit(); }
void dtChainedSave() { if (deviceApp == 4) dtSaveNow(); else if (dtPrevSave) dtPrevSave(); }
bool (*dtPrevIdle)() = nullptr;
bool dtIdleOk() {   // walk/menus only; battles, storms, TV/GAME1/GAME2, events
                    // and the ending trilogy all veto the blank
  switch (dtSt) {
    case DT_WALK: case DT_MENU: case DT_MENUEXTRA: case DT_MENUINFO:
    case DT_STATS: case DT_DBVIEW: case DT_DBSTATS: case DT_DOCKS:
    case DT_STATUS: case DT_STATUSV: case DT_SPIRITS: case DT_SHOWSPIRITS:
    case DT_MAP: case DT_CHANGEMAP: case DT_MAP5: case DT_DB:
      return true;
    default:
      return false;
  }
}
bool dtChainedIdle() { if (deviceApp == 4) return dtIdleOk(); return dtPrevIdle ? dtPrevIdle() : true; }
const bool dtRegistered = (dtPrevInit = appInitHook, dtPrevSave = appSaveHook, dtPrevIdle = appIdleOk,
                           appInitHook = dtChainedInit, appSaveHook = dtChainedSave,
                           appIdleOk = dtChainedIdle, true);
