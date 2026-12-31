#pragma once
#include "lettering.h"
static uint32_t frameNumber;
constexpr byte FIRST_SCENE = ACTIVE_PALETTES * 2;
struct Scene {
  bool fav;
  byte speed, amount, width;
};
static Scene scenes[] = {
  {true,50,55,70}, {true,38,18,20}, {true,50,18,70}, {true,32,3,65},
  {true,40,2,48}, {true,60,3,20}, {true,36,2,24}, {true,55,6,45},
  {true,40,12,35}, {true,48,4,65}
};
constexpr byte TEXT_ID = FIRST_SCENE + sizeof(scenes)/sizeof(Scene);
constexpr byte EFFECT_COUNT = TEXT_ID+1;
struct FireOptions {
  byte sparks=12, rise=100, tail=15, wind=20, gust=30, palette=0;
};
static FireOptions fire;
static byte crownMode=0, crownLevel=100;
static uint32_t sceneEdit;
static bool dirtyScenes;

// Keep the original EEManager layout intact. Its begin() address is only 8 bits.
static void sceneStorage(bool write) {
  int addr=EExy.nextAddr();
  const uint32_t tag=0x47545331;
  uint32_t key;
  if (addr+sizeof(tag)+sizeof(scenes)+sizeof(fire)+2 > EEPROM.length()) return;
  if (write) EEPROM.put(addr,tag);
  else if (EEPROM.get(addr,key)!=tag) return;
  addr+=sizeof(tag);
  if (write) EEPROM.put(addr,scenes); else EEPROM.get(addr,scenes);
  addr+=sizeof(scenes);
  if (write) {
    EEPROM.put(addr,fire);
    EEPROM.write(addr+sizeof(fire),crownMode);
    EEPROM.write(addr+sizeof(fire)+1,crownLevel);
    EEPROM.put(letters::address,letters::cfgText);
    EEPROM.commit();
  } else {
    EEPROM.get(addr,fire);
    crownMode=EEPROM.read(addr+sizeof(fire));
    crownLevel=EEPROM.read(addr+sizeof(fire)+1);
  }
}
static void loadScenes(){sceneStorage(false);letters::load();}
static void editScenes(){dirtyScenes=true;sceneEdit=millis();}
static void saveScenesIfDue(){
  if(dirtyScenes && millis()-sceneEdit>=5000){sceneStorage(true);dirtyScenes=false;}
}

static bool& favorite(byte id) {
  if(id==TEXT_ID)return letters::cfgText.fav;
  return id < FIRST_SCENE ? effs[id].fav : scenes[id-FIRST_SCENE].fav;
}

// A real upcoming order, shared by the button, UDP, timers and all clients.
static byte order[EFFECT_COUNT], orderSize, cycleLeft;
static uint64_t previousMask;
static bool shuffled;
static uint64_t favoriteMask() {
  static_assert(EFFECT_COUNT <= 53, "JS integer precision");
  uint64_t bits=0;
  for(byte i=0;i<EFFECT_COUNT;i++) if(favorite(i)) bits |= 1ULL<<i;
  return bits;
}
static void ensureOrder() {
  uint64_t mask=favoriteMask();
  if(orderSize && previousMask==mask && shuffled==cfg.rndCh) return;
  shuffled=cfg.rndCh;
  previousMask=mask;
  orderSize=0;
  for(byte j=1;j<=EFFECT_COUNT;++j) {
    byte id=(curEff+j)%EFFECT_COUNT;
    if(!mask || favorite(id)) order[orderSize++]=id;
  }
  if(shuffled){
    // Leave the current scene last so it cannot repeat immediately.
    int n=orderSize-(order[orderSize-1]==curEff);
    cycleLeft=orderSize;
    for(int i=n-1;i>0;--i){
      int j=random(i+1);
      byte tmp=order[i]; order[i]=order[j]; order[j]=tmp;
    }
  }
}
