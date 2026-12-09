// Device collection shell for CoreS3: boot device menu + hold-C switching.
// Apps: 0 = DigiPocket vpet (legacy flow in main.cpp), 1 = Digivice V1,
// 2..4 = D-3 v2 / D-Power / D-Tector v2 (placeholders until ported).
// deviceApp == -1 is the transient selector screen (never persisted).
#pragma once
void render();  // forward: main.cpp render()
int deviceApp = 0;      // active app, -1 = selector
int lastRealApp = 0;    // app to return to from the selector
int deviceCursor = 0;   // selector row 0..4
const char* deviceNames[5] = {"DigiPocket", "Digivice V1", "D-3 v2", "D-Power", "D-Tector v2"};
const bool deviceReady[5] = {true, true, true, true, true};
// Hooks filled by device modules (digivice_v1.h) at static init.
void (*appInitHook)() = nullptr;   // called from setup() when a non-vpet app boots
void (*appSaveHook)() = nullptr;   // called by switchDevice() before leaving the app
// "screensaver-safe" report: the device is in a walk/menu idle state, so the
// auto blank (and a double-tap-C manual blank) may fire. Battle/event/
// minigame chains veto by returning false - matches the vpet's animation
// exemption (uiMode ANIMATION/TIMING/... and the alert ring never blank).
bool (*appIdleOk)() = nullptr;
void dv1Tick();
void dv1Render();
void dv1Key(char key, bool hold);
void d3Tick();
void d3Render();
void d3Key(char key, bool hold);
void dpTick();
void dpRender();
void dpKey(char key, bool hold);
void dtTick();
void dtRender();
void dtKey(char key, bool hold);
void dtLaneKey(char key, bool down);   // dtector: raw press/release (GAME2 lanes, TV scan)
bool dtG2RawKeys();

void appTick();         // per-loop update for non-vpet apps
void appKey(char key, bool hold);  // A/B/C key for non-vpet apps

void loadDevicePref() {
  Preferences p; p.begin("digipocket", true);
  int v = p.getInt("device", 0); p.end();
  deviceApp = (v >= 0 && v <= 4 && deviceReady[v]) ? v : 0;
  lastRealApp = deviceApp;
}
void saveDevicePref(int app) {
  Preferences p; p.begin("digipocket", false); p.putInt("device", app); p.end();
}
void resetVpetTransient() {
  uiMode = HOME; returnMode = HOME; cursor = -1; page = 0; choice = 0;
  pendingAction = 0; action = "Walk"; message = "Hello, Tamer!";
  screenOff = false; sleepRequested = false; ignoreTouch = true;
  M5.Display.setBrightness((brightness + 1) * 63);
}
void switchDevice(int next) {
  if (next == deviceApp) return;
  if (next < -1 || next > 4 || (next >= 0 && !deviceReady[next])) return;
  if (deviceApp == 0) savePet();
  else if (appSaveHook) appSaveHook();
  M5.Speaker.stop();
  if (deviceApp >= 0) lastRealApp = deviceApp;
  deviceApp = next;
  resetVpetTransient();
  if (next >= 0) saveDevicePref(next);
  Serial.printf("DEVICE %d %s\n", next, next >= 0 ? deviceNames[next] : "SELECT");
  // re-init the newly entered device: the boot hook only ran for the device
  // that was active at power-on, so switching in-session left IMU flags
  // (d3/dp/dv1 shake) false and save state stale
  if (next >= 1 && appInitHook) appInitHook();
  lastInput = millis();
  render();
}
void openDeviceSelect() {
  if (deviceApp == -1) return;
  switchDevice(-1);
}
void selectorConfirm() {
  if (deviceReady[deviceCursor]) switchDevice(deviceCursor);
  else playSound("sys0", 1);
}
void selectorKey(char key) {
  if (key == 'A') selectorConfirm();
  else if (key == 'B') {  // cycle ready devices only
    do { deviceCursor = (deviceCursor + 1) % 5; } while (!deviceReady[deviceCursor]);
    playSound("sys0", 1);
  } else if (key == 'C') switchDevice(lastRealApp);
}
void selectorTap(int y) {  // tap a row directly
  int row = (y - 60) / 36;
  if (row < 0 || row > 4) return;
  deviceCursor = row;
  selectorConfirm();
}
void renderSelector() {
  canvas.fillSprite(0x0000);
  canvas.setTextDatum(top_left);
  canvas.setFont(&fonts::Font0);
  canvas.setTextSize(2); canvas.setTextColor(0x07FF, 0x0000);
  canvas.drawString("DIGIVICE COLLECTION", 16, 12);
  canvas.setTextSize(1); canvas.setTextColor(0x7BEF, 0x0000);
  canvas.drawString("HOLD C ANYWHERE TO SWITCH", 16, 34);
  for (int i = 0; i < 5; i++) {
    int y = 60 + i * 36;
    bool active = i == deviceCursor;
    uint16_t color = deviceReady[i] ? (active ? 0xFFFF : 0xC618) : 0x630C;
    canvas.setTextSize(2); canvas.setTextColor(color, 0x0000);
    canvas.drawString(active ? ">" : " ", 20, y);
    canvas.drawString(deviceNames[i], 44, y);
    if (!deviceReady[i]) { canvas.setTextSize(1); canvas.drawString("SOON", 244, y + 8); }
  }
  canvas.setTextSize(1); canvas.setTextColor(0x7BEF, 0x0000);
  canvas.drawString("A:OK B:NEXT C:BACK  TAP ROW OK", 16, 224);
  canvas.pushSprite(0, 0);
}
// ---- app dispatch (Digivice V1 module + generic placeholders) ----
void appTick() { if (deviceApp == 1) dv1Tick(); else if (deviceApp == 2) d3Tick(); else if (deviceApp == 3) dpTick(); else if (deviceApp == 4) dtTick(); }
void appKey(char key, bool hold) {
  lastInput = millis();
  if (screenOff) {  // a blanked screen wakes on the first input instead of acting
    screenOff = false; M5.Display.setBrightness((brightness + 1) * 63);
    ignoreTouch = true; Serial.printf("APP wake by %c\n", key); render(); return;
  }
  if (deviceApp == -1) { selectorKey(key); return; }
  if (deviceApp == 1) { dv1Key(key, hold); return; }
  if (deviceApp == 2) { d3Key(key, hold); return; }
  if (deviceApp == 3) { dpKey(key, hold); return; }
  if (deviceApp == 4) { dtKey(key, hold); return; }
  if (key == 'C' && hold) { openDeviceSelect(); return; }
  playSound("sys0", 1);
}
void renderDeviceApp() {
  if (deviceApp == -1) { renderSelector(); return; }
  if (deviceApp == 1) { dv1Render(); return; }
  if (deviceApp == 2) { d3Render(); return; }
  if (deviceApp == 3) { dpRender(); return; }
  if (deviceApp == 4) { dtRender(); return; }
  canvas.fillSprite(0x0000);
  canvas.setTextDatum(middle_center);
  canvas.setFont(&fonts::Font0);
  canvas.setTextSize(2); canvas.setTextColor(0xFFFF, 0x0000);
  canvas.drawString(deviceNames[deviceApp], 160, 96);
  canvas.setTextSize(1); canvas.setTextColor(0x7BEF, 0x0000);
  canvas.drawString(deviceApp == 1 ? "STAGE 2 - CORE LOOP" : "COMING SOON", 160, 128);
  canvas.drawString("HOLD C: SWITCH DEVICE", 160, 150);
  canvas.pushSprite(0, 0);
}
