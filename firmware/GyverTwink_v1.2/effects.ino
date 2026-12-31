void effects() {
  static Timer frameTimer(30);
  static uint16_t countP;
  static byte previous=255;
  static CRGB outgoing[LED_MAX];
  static uint32_t started;
  if (!frameTimer.ready()) return;
  byte id=forceTmr.state()?forceEff:curEff;
  uint32_t now=millis();
  if (previous!=id) {
    memcpy(outgoing,leds,sizeof(leds));
    previous=id;
    started=now;
  }
  uint32_t elapsed=now-started;
  viewStart=started;
  viewPhase=countP;
  viewTime=now;
  viewId=id;
  byte mix=elapsed>=2400?255:ease8InOutQuad(elapsed*255/2400);
  if(id==TEXT_ID)letters::prepare(elapsed);
  else if(id>=FIRST_SCENE)tree::prepare(id-FIRST_SCENE,elapsed);
  for(int i=0;i<cfg.ledAm;++i){
    CRGB c;
    if(id==TEXT_ID)c=letters::pixel(i);
    else if(id>=FIRST_SCENE)c=tree::pixel(id-FIRST_SCENE,i);
    else {
      byte scale=effs[id].scale;
      // Linear palette effects wrap at the back (128). Keep physical X=0 in front.
      const uint8_t x = uint8_t(xy[i][0] + 128);
      byte idx=id<ACTIVE_PALETTES?
        countP+((mm.w*x/max(1,int(mm.h)))+xy[i][1])*scale/100:
        inoise8(x*scale/10,xy[i][1]*scale/10,countP);
      c=ColorFromPalette(paletteArr[id%ACTIVE_PALETTES],idx,255,LINEARBLEND);
    }
    if(i>=RING_START && i<RING_START+RING_COUNT){
      if(crownMode==1)c=tree::dim(CRGB(255,154,54),168+sin8(now/17)/3);
      if(crownMode==2)c=CRGB::Black;
      c.nscale8_video(crownLevel*255/100);
    }
    leds[i]=mix==255?c:blend(outgoing[i],c,mix);
  }
  if(id<FIRST_SCENE)countP+=(effs[id].speed-128)/10;
  showLedsMixed(cfg.bright);
  ++frameNumber;
}
