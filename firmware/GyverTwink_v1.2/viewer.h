#pragma once
static void appendProfile(String& json, byte id){
  Adjustment controls[9];
  int n=controlsFor(id,controls);
  json+='[';
  for(int j=0;j<n;++j){
    if(j)json+=',';
    json+=*controls[j].value;
  }
  if(id==TEXT_ID){
    json+=",\"";json+=letters::cfgText.text;json+="\",\"";json+=letters::cfgText.colors;json+='"';
  }
  json+=']';
}
static void setupViewer(){
  otaWeb.on("/viewer.js",HTTP_GET,[](){
    otaWeb.sendHeader("Cache-Control","public,max-age=31536000,immutable");
    otaWeb.sendHeader("Content-Encoding","gzip");
    otaWeb.send_P(200,"application/javascript",(PGM_P)viewerJS,sizeof(viewerJS));
  });
  otaWeb.on("/tables",HTTP_GET,[](){
    // Export color tables from the installed FastLED version.
    static byte buf[256*4+FIRST_SCENE/2*48];
    for(int i=0;i<256;++i){
      buf[i]=sin8(i);
      CRGB c=CHSV(i,255,255);
      memcpy(buf+256+3*i,c.raw,3);
    }
    for(int i=0;i<FIRST_SCENE/2;++i)
      memcpy(buf+1024+i*48,paletteArr[i].entries,48);
    otaWeb.sendHeader("Cache-Control","public,max-age=86400");
    otaWeb.send(200,"application/octet-stream",buf,sizeof(buf));
  });
  otaWeb.on("/coordinates",HTTP_GET,[](){
    otaWeb.sendHeader("Cache-Control","no-store");
    otaWeb.send(200,"application/octet-stream",&xy[0][0],cfg.ledAm*2);
  });
  otaWeb.on("/profiles",HTTP_GET,[](){
    String json;json.reserve(800);json+='[';
    for(int i=0;i<EFFECT_COUNT;++i){
      if(i)json+=',';
      appendProfile(json,i);
    }
    json+=']';
    otaWeb.sendHeader("Cache-Control","no-store");
    otaWeb.send(200,"application/json",json);
  });
  otaWeb.on("/sync",HTTP_GET,[](){
    uint32_t revision=2166136261UL;
    for(int i=0;i<cfg.ledAm;++i)
      revision=(revision^(xy[i][0]+256u*xy[i][1]))*16777619UL;
    char header[200];
    snprintf(header,sizeof(header),"[%u,%u,%u,%u,%u,%d,%d,%d,%d,%d,%d,%d,%d,%d,",
      millis(),viewTime,viewStart,letters::resetAt,revision,viewId,viewPhase,
      mm.w,mm.h,crownMode,crownLevel,cfg.power,modeId,calibF);
    String json(header);
    appendProfile(json,viewId);
    json+=']';
    otaWeb.sendHeader("Cache-Control","no-store");
    otaWeb.send(200,"application/json",json);
  });
}
