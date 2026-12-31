#pragma once
#include <viewer_data.h>
#include "panel.h"
static uint32_t viewStart,viewTime;
static uint16_t viewPhase;
static byte viewId;

// Modes are temporary and do not touch the user's effect preferences.
enum TestMode { NORMAL, RED_TEST, GREEN_TEST, BLUE_TEST, WHITE_TEST,
                SECTIONS, RING1, RING2, RING3, SINGLE, CHASE, HEIGHT, ANGLE, GRID, FRONT };
static int modeId = NORMAL, pixelId = 0, level = 24;
static uint32_t started, lastFrame;

static bool diagnosticFrame() {
  if (!modeId) return false;
  uint32_t now = millis(), elapsed = now - started;
  if (calibF || !cfg.power || elapsed >= 600000UL) {
    modeId = NORMAL;
    return false;
  }
  if (now - lastFrame < 40) return true;
  lastFrame = now;
  const CRGB colors[] = {CRGB::Black, CRGB::Red, CRGB::Lime, CRGB::Blue, CRGB::White};
  for (int i = 0; i < cfg.ledAm; ++i) {
    int x = xy[i][0], y = xy[i][1];
    int section = i < 250 ? i / 50 : i < 274 ? 5 : i < 290 ? 6 : 7;
    CRGB c = CRGB::Black;
    switch (modeId) {
      case RED_TEST: case GREEN_TEST: case BLUE_TEST: case WHITE_TEST:
        c = colors[modeId]; break;
      case SECTIONS:
        c = section < 5 ? colors[1 + section % 3] : colors[section - 4];
        break;
      case RING1: case RING2: case RING3:
        if (section == 5 + modeId - RING1) c = CRGB::White;
        break;
      case SINGLE: if (i == pixelId) c = CRGB::White; break;
      case CHASE: if (i == int(elapsed / 120 % cfg.ledAm)) c = CRGB::White; break;
      case HEIGHT: if (abs(y - int(elapsed / 48 % 272)) <= 9) c = CRGB::White; break;
      case ANGLE: if (uint8_t(x + elapsed / 40 + 12) <= 24) c = CRGB::White; break;
      case GRID: c = colors[1 + x / 64]; break;
      case FRONT: if (x == 0) c = CRGB::White; break;
    }
    leds[i] = c;
  }
  showLedsMixed(min(level, int(cfg.bright)));
  return true;
}

static int testArg(const char* name, int maximum) {
  String v = otaWeb.arg(name);
  if (!v.length() || v.length() > 3) return -1;
  for (unsigned i = 0; i < v.length(); ++i)
    if (v[i] < '0' || v[i] > '9') return -1;
  int n = v.toInt();
  return n <= maximum ? n : -1;
}

#include "playlist.h"
static void buildControls(sets::Builder& ui) {
  ui.beginGuest();
  ui.HTML("", F("<iframe title='Ёлка' src='/diagnostics?embed' style='border:0;width:100%;height:440px;border-radius:16px'></iframe>"));
  ui.Link("Карта и все тесты", "/diagnostics");
  ui.beginGroup("Гирлянда");
  if (ui.Switch("Питание", &cfg.power)) {
    if (!cfg.power) showLedsMixed(0);
    EEcfg.update();
  }
  if (ui.Slider("Яркость", 0, 255, 1, "", &cfg.bright)) EEcfg.update();
  if (ui.Button("Следующий эффект")) {
    modeId = NORMAL;
    forceTmr.stop();
    switchEff();
    if (cfg.autoCh) switchTmr.restart();
  }
  ui.endGroup();
  ui.HTML("", F("<iframe title='Очередь эффектов' src='/playlist' style='border:0;width:100%;height:600px'></iframe>"));
  ui.beginGroup("Макушка");
  if(ui.Select("Режим","По эффекту;Тёплая звезда;Выключена",&crownMode)) editScenes();
  if(ui.Slider("Яркость колец",0,100,1,"%",&crownLevel)) editScenes();
  ui.endGroup();
  ui.beginGroup("Смена избранных эффектов");
  bool change = ui.Switch("Автоматически", &cfg.autoCh);
  change |= ui.Switch("Случайный порядок", &cfg.rndCh);
  change |= ui.Slider("Интервал", 1, 10, 1, " мин", &cfg.prdCh);
  if (change) {
    cfg.prdCh = constrain(cfg.prdCh, 1, 10);
    switchTmr.setPrd(cfg.prdCh * 60000ul);
    if (cfg.autoCh) switchTmr.restart();
    else switchTmr.stop();
    EEcfg.update();
  }
  ui.endGroup();
  ui.beginGroup("Таймер выключения");
  bool timerChange = ui.Switch("Включить таймер", &cfg.turnOff);
  timerChange |= ui.Slider("Выключить через", 1, 250, 1, " мин", &cfg.offTmr);
  if (timerChange) {
    cfg.offTmr = constrain(cfg.offTmr, 1, 250);
    offTmr.setPrd(cfg.offTmr * 60000ul);
    if (cfg.turnOff) offTmr.restart();
    else offTmr.stop();
    EEcfg.update();
  }
  ui.endGroup();
  ui.beginMenu("Длина и подключение");
  ui.Label("IP", WiFi.localIP().toString());
  ui.Label("Маска сети", WiFi.subnetMask().toString());
  int count = cfg.ledAm;
  if (ui.Number("Светодиоды", &count, 1, LED_MAX) && count >= 1 && count <= LED_MAX && !calibF) {
    showLedsMixed(0);
    modeId = NORMAL;
    cfg.ledAm = count;
    strip->setLeds(leds, count);
    EEcfg.update();
    ui.reload();
  }
  ui.endMenu();
  ui.beginMenu("Быстрые тесты");
  const char* labels[] = {"Обычные эффекты", "Красный", "Зелёный", "Синий", "Белый",
    "Все секции", "Кольцо 24", "Кольцо 16 · 1", "Кольцо 16 · 2", "Один диод",
    "Бегущая точка", "Снизу вверх", "Вращение", "Четыре сектора", "Вертикальная линия"};
  for (int i = 0; i <= FRONT; ++i) {
    if (i == SINGLE) continue;
    if (ui.Button(labels[i])) {
      modeId = i;
      started = millis();
      lastFrame = started - 40;
    }
  }
  ui.endMenu();
  ui.Link("Обновить прошивку", "/update");
  ui.endGuest();
}

// Distance in 10 cm steps. Each splice adds one extra step.
static int wire(int i) { return i + i / 50; }

static void geometryRequest() {
  if (cfg.ledAm != 306 || calibF) return otaWeb.send(409);
  const bool save = otaWeb.method() == HTTP_POST;
  if (save && otaWeb.arg("plain") != "save") return otaWeb.send(400);
  if (!save && otaWeb.method() != HTTP_GET) return otaWeb.send(405);
  int a[11];
  for (int j = 0; j < 11; ++j) {
    String key = String(j);
    a[j] = testArg(key.c_str(), 305);
    if (a[j] < 0 || (j && a[j] <= a[j-1])) return otaWeb.send(400);
  }
  if (a[7] >= 250 || a[8] < 250 || a[8] >= 274 || a[9] < 274 ||
      a[9] >= 290 || a[10] < 290 || wire(a[0])*2 >= wire(a[1]) ||
      253-wire(a[7]) >= wire(a[7])-wire(a[6])) return otaWeb.send(400);
  static byte candidate[306][2];
  const float bottom = float(wire(a[0])) / (wire(a[1])-wire(a[0]));
  const float top = 7 + bottom + float(wire(249)-wire(a[7])) / (wire(a[7])-wire(a[6]));
  const float height = top * 20 + 30;
  for (int i = 0, j = 0; i < 250; ++i) {
    if (j < 6 && i >= a[j+1]) ++j;
    float fraction = float(wire(i)-wire(a[j])) / (wire(a[j+1])-wire(a[j]));
    // Viewed from above, positive X runs counterclockwise.
    candidate[i][0] = byte(lroundf(256 * fraction));
    candidate[i][1] = lroundf((bottom + j + fraction) * 20 * 255 / height);
  }
  for (int i = 250; i < 306; ++i) {
    int ring = i < 274 ? 0 : i < 290 ? 1 : 2;
    candidate[i][0] = byte(lroundf(-256.f * (i-a[8+ring]) / (ring ? 16 : 24)));
    candidate[i][1] = lroundf((height - (2-ring)*10) * 255 / height);
  }
  if (save && memcmp(xy, candidate, sizeof(candidate))) {
    memcpy(xy, candidate, sizeof(candidate));
    mm.minX = mm.minY = 0;
    mm.maxY = mm.h = 255;
    mm.maxX = 0;
    for (auto& pt : candidate) mm.maxX = max(mm.maxX, pt[0]);
    mm.w = mm.maxX;
    EExy.updateNow();
    EEmm.updateNow();
  }
  otaWeb.sendHeader("Cache-Control", "no-store");
  otaWeb.send(200, "application/octet-stream", &candidate[0][0], sizeof(candidate));
}

static void setupDiagnostics() {
  setupPlaylist();
  otaWeb.on("/scene", HTTP_GET, [](){
    char buf[64];
    snprintf(buf,sizeof(buf),"[%d,%u,%u]",forceTmr.state()?forceEff:curEff,frameNumber,ESP.getFreeHeap());
    otaWeb.send(200,"application/json",buf);
  });
  otaWeb.on("/geometry", HTTP_ANY, geometryRequest);
  settings.setPass(GT_OTA_PASSWORD);
  settings.onBuild(buildControls);
  // Keep the existing authenticated updater as the only HTTP flash writer.
  for (const char* path : {"/ota", "/upload", "/fetch"}) {
    otaWeb.on(path, HTTP_ANY, []() { otaWeb.send(403); });
  }
  otaWeb.on("/diagnostics", HTTP_GET, []() {
    otaWeb.send_P(200, "text/html; charset=utf-8", diagnosticPage);
  });
  otaWeb.on("/frame", HTTP_GET, []() {
    // One snapshot of the logical colors and the XY calibration, before wire ordering.
    static byte frame[LED_MAX * 5];
    int n = min(int(cfg.ledAm), LED_MAX);
    for (int i = 0; i < n; ++i) {
      byte* pt = frame + i * 5;
      memcpy(pt, xy[i], 2);
      if (cfg.power || calibF) memcpy(pt + 2, leds[i].raw, 3);
      else memset(pt + 2, 0, 3);
    }
    otaWeb.sendHeader("Cache-Control", "no-store");
    otaWeb.send(200, "application/octet-stream", frame, n * 5);
  });
  otaWeb.on("/test", HTTP_ANY, []() {
    if (otaWeb.method() == HTTP_POST) {
      int m = testArg("m", FRONT), p = testArg("p", cfg.ledAm-1), b = testArg("b", 48);
      if (m < 0 || p < 0 || b < 1 || otaWeb.arg("plain") != "test")
        return otaWeb.send(400, "text/plain", "Invalid request");
      if (m && (calibF || !cfg.power || !cfg.bright))
        return otaWeb.send(409, "text/plain", "Not ready");
      modeId = m;
      pixelId = p;
      level = b;
      started = millis();
      lastFrame = started - 40;
    } else if (otaWeb.method() != HTTP_GET) {
      return otaWeb.send(405, "text/plain", "GET or POST");
    }
    char state[80];
    snprintf(state, sizeof(state), "[%d,%d,%d,%d,%d]", modeId, pixelId, level,
             xy[pixelId][0], xy[pixelId][1]);
    otaWeb.sendHeader("Cache-Control", "no-store");
    otaWeb.send(200, "application/json", state);
  });
}
