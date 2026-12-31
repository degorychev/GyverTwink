void fader(CRGB color) {
  static uint32_t tmr;
  static int val = 0;
  static bool dir = true;
  if (millis() - tmr >= 20) {
    tmr = millis();
    val += dir ? 3 : -3;
    val = constrain(val, 5, 120);
    if (val >= 120 || val <= 5) dir = !dir;
    fill_solid(leds, LED_MAX, color);
    showLedsMixed(val);
  }
}

void fadeBlink(CRGB color) {
  for (int i = 0; i < 200; i += 20) {
    fill_solid(leds, LED_MAX, color);
    showLedsMixed(i);
    delay(20);
  }
  for (int i = 200; i > 0; i -= 20) {
    fill_solid(leds, LED_MAX, color);
    showLedsMixed(i);
    delay(20);
  }
  strip->clearLedData();
  showLedsMixed(0);
}
