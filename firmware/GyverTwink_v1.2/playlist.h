#pragma once
#include "playlistPage.h"

struct Adjustment {
  const char* label;
  byte* value;
  byte low, high;
};
static byte controlsFor(byte id, Adjustment* fields) {
  if(id==TEXT_ID){
    auto& t=letters::cfgText;
    fields[0]={"Шрифт",&t.font,0,1};
    fields[1]={"Скорость",&t.speed,0,100};
    fields[2]={"Движение",&t.reverse,0,1};
    fields[3]={"Ширина, %",&t.width,50,180};
    fields[4]={"Высота, %",&t.height,60,150};
    fields[5]={"Подъём",&t.offset,0,120};
    fields[6]={"Сглаживание",&t.smooth,0,100};
    fields[7]={"Проекция",&t.front,0,1};
    fields[8]={"Показ",&t.layout,0,2};
    return 9;
  }
  if(id<FIRST_SCENE){
    fields[0]={"Скорость",&effs[id].speed,0,255};
    fields[1]={"Масштаб",&effs[id].scale,0,255};
    return 2;
  }
  static const char* const amounts[]={"Высота пламени, %","Снежинки","Искры залпа","Ленты","Полосы","Вихри","Витки","Метеоры","Вспышки","Группы ламп"};
  static const char* const widths[]={"Жар","Ветер","Радиус залпа","Ширина сияния","Доля красного","Ширина вихря","Толщина нитей","Длина хвоста","Фоновый свет","Инерция ламп"};
  static const byte maxima[]={100,24,24,6,6,6,5,16,24,5};
  byte j=id-FIRST_SCENE;
  Scene& s=scenes[j];
  fields[0]={"Скорость",&s.speed,1,100};
  fields[1]={amounts[j],&s.amount,byte(!j?10:j==9?2:1),maxima[j]};
  fields[2]={widths[j],&s.width,1,100};
  if(j) return 3;
  fields[3]={"Палитра",&fire.palette,0,4};
  fields[4]={"Искры",&fire.sparks,0,24};
  fields[5]={"Высота искр, %",&fire.rise,10,100};
  fields[6]={"Хвост",&fire.tail,1,60};
  fields[7]={"Ветер",&fire.wind,0,100};
  fields[8]={"Частота порывов",&fire.gust,0,100};
  return 9;
}

static void playlistRequest(){
  Adjustment fields[9];
  byte active=forceTmr.state()?forceEff:curEff;
  if(otaWeb.method()==HTTP_POST){
    int id=testArg("id",EFFECT_COUNT-1);
    if(id<0) return otaWeb.send(400);
    String action=otaWeb.arg("plain");
    int value=testArg("v",255);
    if(action.startsWith("apply:")){
      int n=controlsFor(id,fields);
      if(action.length()<6+2*n)return otaWeb.send(400);
      byte values[9];
      for(int k=0;k<n;++k){
        String hex=action.substring(6+k*2,8+k*2);
        if(!isxdigit(hex[0])||!isxdigit(hex[1]))return otaWeb.send(400);
        values[k]=strtoul(hex.c_str(),nullptr,16);
        if(values[k]<fields[k].low || values[k]>fields[k].high)return otaWeb.send(400);
      }
      if(id==TEXT_ID){
        String msg=action.substring(6+2*n);
        if(msg.length()<13||msg.length()>156)return otaWeb.send(400);
        auto candidate=letters::cfgText;
        memcpy(candidate.colors,msg.c_str(),12);
        strcpy(candidate.text,msg.c_str()+12);
        if(!letters::decode(candidate))return otaWeb.send(400);
        letters::cfgText=candidate;
      }
      for(int k=0;k<n;++k)*fields[k].value=values[k];
      if(id<FIRST_SCENE)EEeff.update(); else editScenes();
      action="play";
    }
    if(action=="play"){
      modeId=NORMAL;
      forceTmr.stop();
      active=curEff=id;
      orderSize=0;
      if(cfg.autoCh) switchTmr.restart();
    }else{
      if(action=="fav" && (value==0 || value==1)){
        favorite(id)=value;
      }else if(action.startsWith("text:") && id==TEXT_ID){
        if(id!=active)return otaWeb.send(409);
        if(action.length()<18 || action.length()>161)return otaWeb.send(400);
        auto candidate=letters::cfgText;
        memcpy(candidate.colors,action.c_str()+5,12);
        strcpy(candidate.text,action.c_str()+17);
        if(!letters::decode(candidate))return otaWeb.send(400);
        letters::cfgText=candidate;
        if(cfg.autoCh)switchTmr.restart();
      }else if(action=="param"){
        if(id!=active) return otaWeb.send(409);
        int k=testArg("k",8);
        if(k<0 || k>=controlsFor(active,fields) || value<fields[k].low || value>fields[k].high)
          return otaWeb.send(400);
        *fields[k].value=value;
        if(id==TEXT_ID)letters::resetAt=millis();
        if(cfg.autoCh) switchTmr.restart();
      }else return otaWeb.send(400);
      if(id<FIRST_SCENE)EEeff.update(); else editScenes();
    }
  }else if(otaWeb.method()!=HTTP_GET) return otaWeb.send(405);
  ensureOrder();
  Timer& timer=forceTmr.state()?forceTmr:switchTmr;
  uint32_t elapsed=millis()-timer._tmr;
  int left=timer.state()?int((timer._prd-min(timer._prd,elapsed)+999)/1000):-1;
  String json;
  json.reserve(768);
  json+="["; json+=active; json+=','; json+=left; json+=',';
  json+=int(shuffled); json+=','; json+=String((unsigned long long)previousMask); json+=',';
  json+=int(modeId?2:!cfg.power?1:0); json+=",[";
  int n=shuffled?cycleLeft:orderSize;
  for(int j=0;j<n;++j){if(j)json+=',';json+=order[j];}
  json+="],[";
  byte count=controlsFor(active,fields);
  for(byte k=0;k<count;++k){
    if(k)json+=',';
    Adjustment& a=fields[k];
    json+="[\"";json+=a.label;json+="\",";json+=*a.value;json+=',';
    json+=a.low;json+=',';json+=a.high;json+=']';
  }
  json+=']';
  if(active==TEXT_ID){
    json+=",\"";json+=letters::cfgText.text;json+="\",\"";json+=letters::cfgText.colors;json+='"';
  }
  json+=']';
  otaWeb.sendHeader("Cache-Control","no-store");
  otaWeb.send(200,"application/json",json);
}
#include "viewer.h"
static void setupPlaylist(){
  setupViewer();
  otaWeb.on("/playlist",HTTP_GET,[](){otaWeb.send_P(200,"text/html; charset=utf-8",playlistPage);});
  otaWeb.on("/queue",HTTP_ANY,playlistRequest);
}
