/*
  Скетч к проекту "GyverTwink"
  - Страница проекта (схемы, описания): https://alexgyver.ru/gyvertwink/
  - Исходники на GitHub: https://github.com/AlexGyver/GyverTwink
  Проблемы с загрузкой? Читай гайд для новичков: https://alexgyver.ru/arduino-first/
  AlexGyver, AlexGyver Technologies, 2021
*/

/*
  1.1 - исправлена калибровка больше 255 светодиодов
  1.2 - исправлена ошибка с калибровкой
*/

/*
  Мигает синим - открыт портал
  Мигает жёлтым - подключаемся к точке
  Мигнул зелёным - подключился к точке
  Мигнул красным - ошибка подключения к точке
  Мигнул розовым - создал точку
*/

// ================ НАСТРОЙКИ ================
#define BTN_PIN D3      // пин кнопки
#define BTN_TOUCH 0     // 1 - сенсорная кнопка, 0 - нет

#define LED_PIN D1      // пин ленты
#define LED_TYPE WS2812 // чип ленты
#define LED_ORDER RGB   // порядок цветов ленты
#define LED_MAX 500     // макс. светодиодов

// Первые 250 пикселей — RGB, кольца (250..305) — GRB.
#define RING_START 250
#define RING_COUNT 56

// имя точки в режиме AP
#define GT_AP_SSID "GyverTwink"
#define GT_AP_PASS "12345678"
//#define DEBUG_SERIAL_GT   // раскомментируй, чтобы включить отладку

// ================== LIBS ==================
#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>
#include <ESP8266HTTPUpdateServer.h>
#include <SettingsESP.h>
#include "ota_secret.h"
static_assert(sizeof(GT_OTA_PASSWORD) > 12, "Set an OTA password of at least 12 characters");
#include <SimplePortal.h>
#include <FastLED.h>
#include <EEManager.h>
#include <EncButton.h>
#include "palettes.h"
#include "Timer.h"

// ================== OBJECTS ==================
SettingsESP settings("GyverTwink");
ESP8266WebServer& otaWeb = settings.server;
ESP8266HTTPUpdateServer otaUpdater;
WiFiUDP udp;
EEManager EEwifi(portalCfg);
CRGB leds[LED_MAX];
CLEDController *strip;
EncButton<EB_TICK, BTN_PIN> btn;
IPAddress myIP;

// ================== EEPROM BLOCKS ==================
struct Cfg {
  uint16_t ledAm = 50;
  bool power = 1;
  byte bright = 100;
  bool autoCh = 0;
  bool rndCh = 0;
  byte prdCh = 1;
  bool turnOff = 0;
  byte offTmr = 60;
};
Cfg cfg;
EEManager EEcfg(cfg);

byte xy[LED_MAX][2];
EEManager EExy(xy);

struct MM {
  byte minY = 0;
  byte maxY = 255;
  byte minX = 0;
  byte maxX = 255;
  byte w = 255;
  byte h = 255;
};
MM mm;
EEManager EEmm(mm);

#define ACTIVE_PALETTES 11
struct Effects {
  bool fav = true;
  byte scale = 50;
  byte speed = 150;
};
Effects effs[ACTIVE_PALETTES * 2];
EEManager EEeff(effs);

// ================== MISC DATA ==================
Timer forceTmr(30000, false);
Timer switchTmr(0, false);
Timer offTmr(60000, false);
bool calibF = false;
byte curEff = 0;
byte forceEff = 0;

// FastLED использует один порядок цветов для всего контроллера. Перед
// отправкой временно меняем R/G только у колец, затем восстанавливаем
// логический буфер, чтобы эффекты и калибровка продолжали работать
// с обычными CRGB-цветами.
void showLedsMixed(uint8_t brightness) {
  // During Wi-Fi startup the controller already drives the entire strip.
  uint16_t end = min(strip->size(), RING_START + RING_COUNT);
  for (uint16_t i = RING_START; i < end; i++) {
    uint8_t tmp = leds[i].r;
    leds[i].r = leds[i].g;
    leds[i].g = tmp;
  }
  strip->showLeds(brightness);
  for (uint16_t i = RING_START; i < end; i++) {
    uint8_t tmp = leds[i].r;
    leds[i].r = leds[i].g;
    leds[i].g = tmp;
  }
}

#ifdef DEBUG_SERIAL_GT
#define DEBUGLN(x) Serial.println(x)
#define DEBUG(x) Serial.print(x)
#else
#define DEBUGLN(x)
#define DEBUG(x)
#endif

#include "scenes.h"
#include "render.h"
#include "diagnostics.h"

// ================== SETUP ==================
void setup() {
#ifdef DEBUG_SERIAL_GT
  Serial.begin(115200);
  DEBUGLN();
#endif
  delay(200);
  if (BTN_TOUCH) btn.setButtonLevel(HIGH);
  startStrip();
  EEPROM.begin(2048); // с запасом!

  // если это первый запуск или щелчок по кнопке, открываем портал
  if (EEwifi.begin(0, 'a') || checkButton()) portalRoutine();

  // создаём точку или подключаемся к AP
  if (portalCfg.mode == WIFI_AP || (portalCfg.mode == WIFI_STA && portalCfg.SSID[0] == '\0')) setupAP();
  else setupSTA();
  DEBUGLN(myIP);

  EEcfg.begin(EEwifi.nextAddr(), 'a');
  EEeff.begin(EEcfg.nextAddr(), 'a');
  EEmm.begin(EEeff.nextAddr(), (uint8_t)LED_MAX);
  EExy.begin(EEmm.nextAddr(), (uint8_t)LED_MAX);
  loadScenes();

  switchTmr.setPrd(cfg.prdCh * 60000ul);
  if (cfg.autoCh) switchTmr.restart();
  switchEff();
  cfg.turnOff = false;
  strip->setLeds(leds, cfg.ledAm);
  udp.begin(8888);
  if (WiFi.getMode() == WIFI_STA) {
    ArduinoOTA.setHostname("gyvertwink");
    ArduinoOTA.setPassword(GT_OTA_PASSWORD);
    ArduinoOTA.begin();
    otaUpdater.setup(&otaWeb, "/update", "admin", GT_OTA_PASSWORD);
    setupDiagnostics();
    settings.begin(false);
  }
}

// ================== LOOP ==================
void loop() {
  if (WiFi.getMode() == WIFI_STA && WiFi.status() == WL_CONNECTED) {
    ArduinoOTA.handle();
    settings.tick();
  }
  button();   // опрос кнопки

  // менеджер епром
  EEcfg.tick();
  EEeff.tick();
  saveScenesIfDue();

  parsing();  // парсим udp

  // таймер принудительного показа эффектов
  if (forceTmr.ready()) {
    forceTmr.stop();
    switchEff();
  }

  // форс выключен и настало время менять эффект
  if (!forceTmr.state() && switchTmr.ready()) switchEff();

  // таймер выключения
  if (offTmr.ready()) {
    offTmr.stop();
    cfg.turnOff = false;
    cfg.power = false;
    showLedsMixed(0);
    EEcfg.update();
    DEBUGLN("Off tmr");
  }

  // показываем эффект, если включены
  if (!diagnosticFrame() && !calibF && cfg.power) effects();
}
