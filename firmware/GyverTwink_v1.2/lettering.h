#pragma once
namespace letters {
struct Config {
  uint32_t version=0x54585431;
  char text[145]="2027";
  char colors[13]="ffd266000000";
  byte font=0,speed=24,reverse=0,width=100,height=100,offset=0,smooth=65,front=0;
  bool fav=true;
  byte layout=0;
};
static Config cfgText;
constexpr int address=1536;
static_assert(address+sizeof(Config)<=2048,"Text storage");
struct Glyph { const char* symbol; byte rows[12]; };
static const Glyph glyphs[] = {
  {"0",{7,5,5,5,7,14,17,17,17,17,17,14}},
  {"1",{2,6,2,2,7,4,12,4,4,4,4,14}},
  {"2",{7,1,7,4,7,14,17,1,2,4,8,31}},
  {"3",{7,1,7,1,7,30,1,1,14,1,1,30}},
  {"4",{5,5,7,1,1,2,6,10,18,31,2,2}},
  {"5",{7,4,7,1,7,31,16,16,30,1,1,30}},
  {"6",{7,4,7,5,7,14,16,16,30,17,17,14}},
  {"7",{7,1,2,2,2,31,1,2,4,8,8,8}},
  {"8",{7,5,7,5,7,14,17,17,14,17,17,14}},
  {"9",{7,5,7,1,7,14,17,17,15,1,1,14}},
  {"A",{2,5,7,5,5,14,17,17,31,17,17,17}},
  {"B",{6,5,6,5,6,30,17,17,30,17,17,30}},
  {"C",{3,4,4,4,3,15,16,16,16,16,16,15}},
  {"D",{6,5,5,5,6,28,17,17,17,17,17,28}},
  {"E",{7,4,6,4,7,31,16,16,30,16,16,31}},
  {"F",{7,4,6,4,4,31,16,16,30,16,16,16}},
  {"G",{3,4,5,5,3,15,16,16,23,17,17,14}},
  {"H",{5,5,7,5,5,17,17,17,31,17,17,17}},
  {"I",{7,2,2,2,7,14,4,4,4,4,4,14}},
  {"J",{1,1,1,5,2,7,2,2,2,2,18,12}},
  {"K",{5,5,6,5,5,17,18,20,24,20,18,17}},
  {"L",{4,4,4,4,7,16,16,16,16,16,16,31}},
  {"M",{5,7,7,5,5,17,27,21,21,17,17,17}},
  {"N",{5,7,7,7,5,17,25,21,19,17,17,17}},
  {"O",{2,5,5,5,2,14,17,17,17,17,17,14}},
  {"P",{6,5,6,4,4,30,17,17,30,16,16,16}},
  {"Q",{2,5,5,5,3,14,17,17,17,21,18,13}},
  {"R",{6,5,6,5,5,30,17,17,30,20,18,17}},
  {"S",{3,4,7,1,6,15,16,16,14,1,1,30}},
  {"T",{7,2,2,2,2,31,4,4,4,4,4,4}},
  {"U",{5,5,5,5,7,17,17,17,17,17,17,14}},
  {"V",{5,5,5,5,2,17,17,17,17,17,10,4}},
  {"W",{5,5,7,7,5,17,17,17,21,21,21,10}},
  {"X",{5,5,2,5,5,17,17,10,4,10,17,17}},
  {"Y",{5,5,2,2,2,17,17,10,4,4,4,4}},
  {"Z",{7,1,2,4,7,31,1,2,4,8,16,31}},
  {"Б",{7,4,6,5,6,31,16,16,30,17,17,30}},
  {"Г",{7,4,4,4,4,31,16,16,16,16,16,16}},
  {"Д",{2,5,5,7,7,6,9,9,9,9,31,17}},
  {"Ё",{5,0,7,4,7,10,0,31,16,30,16,31}},
  {"Ж",{5,2,7,2,5,21,21,14,4,14,21,21}},
  {"З",{6,1,7,1,6,30,1,1,14,1,1,30}},
  {"И",{5,5,7,7,5,17,17,19,21,25,17,17}},
  {"Й",{2,5,7,7,5,10,4,17,19,21,25,17}},
  {"Л",{3,5,5,5,5,7,9,9,9,9,17,17}},
  {"П",{7,5,5,5,5,31,17,17,17,17,17,17}},
  {"У",{5,5,1,1,6,17,17,17,15,1,1,14}},
  {"Ф",{2,7,5,7,2,4,14,21,21,21,14,4}},
  {"Ц",{5,5,5,7,1,18,18,18,18,18,31,1}},
  {"Ч",{5,5,7,1,1,17,17,17,15,1,1,1}},
  {"Ш",{5,5,5,7,7,21,21,21,21,21,21,31}},
  {"Щ",{5,5,5,7,1,21,21,21,21,21,31,1}},
  {"Ъ",{6,2,2,3,2,24,8,8,14,9,9,14}},
  {"Ы",{5,5,7,5,7,17,17,17,29,21,21,29}},
  {"Ь",{4,4,6,5,6,16,16,16,30,17,17,30}},
  {"Э",{3,1,7,1,3,30,1,1,15,1,1,30}},
  {"Ю",{5,7,7,5,5,18,23,21,21,21,23,18}},
  {"Я",{3,5,3,5,5,15,17,17,15,5,9,17}},
  {"!",{2,2,2,0,2,4,4,4,4,4,0,4}},
  {"?",{7,1,2,0,2,14,17,1,2,4,0,4}},
  {".",{0,0,0,0,2,0,0,0,0,0,0,4}},
  {",",{0,0,0,2,4,0,0,0,0,0,4,8}},
  {":",{0,2,0,2,0,0,4,0,0,0,4,0}},
  {"-",{0,0,7,0,0,0,0,0,31,0,0,0}},
  {"+",{0,2,7,2,0,0,0,4,31,4,0,0}},
  {"/",{1,1,2,4,4,1,1,2,4,4,8,16}},
  {"❤",{5,7,7,7,2,0,10,27,31,31,14,4}},
  {"А",{2,5,7,5,5,14,17,17,31,17,17,17}},
  {"В",{6,5,6,5,6,30,17,17,30,17,17,30}},
  {"С",{3,4,4,4,3,15,16,16,16,16,16,15}},
  {"Е",{7,4,6,4,7,31,16,16,30,16,16,31}},
  {"Н",{5,5,7,5,5,17,17,17,31,17,17,17}},
  {"К",{5,5,6,5,5,17,18,20,24,20,18,17}},
  {"М",{5,7,7,5,5,17,27,21,21,17,17,17}},
  {"О",{2,5,5,5,2,14,17,17,17,17,17,14}},
  {"Р",{6,5,6,4,4,30,17,17,30,16,16,16}},
  {"Т",{7,2,2,2,2,31,4,4,4,4,4,4}},
  {"Х",{5,5,2,5,5,17,17,10,4,10,17,17}},
  {" ",{0,0,0,0,0,0,0,0,0,0,0,0}},
};
static byte symbols[48],length;
static CRGB ink,background;
static uint32_t resetAt;
static bool decode(const Config& input){
  byte next[48],n=0;
  const char* p=input.text;
  while(*p){
    if(n>=48)return false;
    bool found=false;
    for(unsigned i=0;i<sizeof(glyphs)/sizeof(Glyph);++i){
      const char* s=glyphs[i].symbol;
      size_t size=strlen(s);
      if(strncmp(p,s,size)==0){
        next[n++]=i;p+=size;found=true;break;
      }
    }
    if(!found)return false;
  }
  if(!n)return false;
  for(int i=0;i<12;++i)if(!isxdigit(input.colors[i]))return false;
  memcpy(symbols,next,n);length=n;
  char first[7]={};
  memcpy(first,input.colors,6);
  ink=CRGB(strtoul(first,nullptr,16));
  background=CRGB(strtoul(input.colors+6,nullptr,16));
  resetAt=millis();
  return true;
}
static void load(){
  Config saved;
  EEPROM.get(address,saved);
  if(saved.version==cfgText.version && !saved.text[144] && !saved.colors[12] &&
     saved.width>=50 && saved.height>=60 && decode(saved))cfgText=saved;
  else decode(cfgText);
  if(cfgText.layout>2)cfgText.layout=0;
}
static int stride,rows,period,phase;
static int centers[8],centerCount;
static byte intensity;
static void prepare(uint32_t elapsed){
  const Config& c=cfgText;
  stride=c.font?6:4;rows=c.font?7:5;
  period=max(3200/c.width,length*stride);
  uint32_t age=min(elapsed,uint32_t(millis()-resetAt));
  if(c.layout!=2){
    // Work in actual LED steps relative to each measured front crossing.
    centerCount=0;
    for(int i=0;i<min(250,int(cfg.ledAm)) && centerCount<8;i++)
      if(!xy[i][0])centers[centerCount++]=i;
    uint32_t t=age>2700?age-2700:0;
    uint32_t dwell=54000/max(1,int(c.speed));
    int index=c.speed?(t/dwell)%length:0;
    intensity=255;
    if(c.layout==0){
      phase=(c.reverse?length-1-index:index)*stride*256+(stride-2)*128;
      if(c.speed && length>1){
        uint32_t remain=dwell-t%dwell;
        if(remain<dwell/7)intensity=0;
      }
    }else{
      int move=(uint64_t(t)*c.speed*256/14000)%(length*stride*256);
      phase=(stride-2)*128+(c.reverse?-move:move);
      period=length*stride;
    }
    return;
  }
  // Hold the opening frame, then scroll at a constant column rate.
  int shift=age<5200?0:((uint64_t)(age-5200)*c.speed*256/10000)%(period*256);
  phase=(min(length*stride,16)-2)*128+(c.reverse?-shift:shift);
}
static byte sample(int col,int row){
  col=(col%period+period)%period;
  if(col>=length*stride || col%stride==stride-1 || row<0 || row>=rows)return 0;
  const Glyph& g=glyphs[symbols[col/stride]];
  return (g.rows[(rows==7?5:0)+row] & (1<<(stride-2-col%stride)))?255:0;
}
static CRGB pixel(int i){
  const Config& c=cfgText;
  int x=int8_t(xy[i][0]),y=xy[i][1];
  if(c.front && c.layout==2){
    if(abs(x)>64)return background;
    x=(int(sin8(x))-128)*41/128;
  }
  int u=phase+x*3200/c.width;
  int row=rows-1-int(roundf((y-16-c.offset)*100.f/(27.3f*c.height)));
  if(c.layout!=2){
    if(i>=250 || abs(x)>64 || !centerCount)return background;
    int band=0;
    while(band+1<centerCount && y*2>xy[centers[band]][1]+xy[centers[band+1]][1])++band;
    int mid=centers[band];
    int dx=i-mid;
    int step=(rows==5?300:180)*c.width/100;
    row=rows-1-int(roundf((xy[mid][1]-16-c.offset)*100.f/(27.3f*c.height)));
    if(c.layout==0 && abs(dx)*200>=(stride-1)*step)return background;
    u=phase+dx*25600/step;
    if(c.layout==1)u=(u%(period*256)+period*256)%(period*256);
  }
  int col=(u+128+period*512)/256;
  int delta=u-(col-period*2)*256;
  int a=sample(col,row);
  if(c.smooth){
    int weight=max(0,abs(delta)-128+int(c.smooth)*128/100)*100/c.smooth;
    int b=sample(col+(delta<0?-1:1),row);
    a+=(b-a)*weight/256;
  }
  return blend(background,ink,c.layout==2?a:a*intensity/255);
}
}
