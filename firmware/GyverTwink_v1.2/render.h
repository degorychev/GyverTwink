#pragma once
namespace tree {
struct Light { int x,y,tail; CRGB color; };
static Light lights[24];
static int count, phase, gust;
static uint32_t clockMs;
static byte hash8(uint32_t n){
  n ^= n >> 16; n *= 0x7feb352d; n ^= n >> 15;
  return n >> 24;
}
static int distanceX(int a,int b){return abs(int(int8_t(a-b)));}
static byte clip(int v){return constrain(v,0,255);}
static CRGB dim(CRGB c,int v){ c.nscale8(clip(v)); return c; }
static CRGB flame(int v){
  byte heat=clip(v);
  if(fire.palette<2) return HeatColor(fire.palette?scale8(heat,207):heat);
  return CHSV((fire.palette==2?165:fire.palette==3?103:210)-heat/12,
              255-qsub8(heat,180)*2,heat);
}
// Calculate trajectories once per frame. Coordinates wrap around the trunk.
static void prepare(byte id,uint32_t elapsed){
  Scene& s=scenes[id];
  clockMs=elapsed*(10+s.speed)/60;
  phase=clockMs/25;
  count=0;
  if(id==2){
    uint32_t shot=clockMs/3200;
    int age=clockMs%3200,x=hash8(shot+72),y=145+hash8(shot+300)*105/255;
    if(age<1050){
      lights[count++]={x,y*age/1050,50,CRGB(255,176,69)};
    }else if(age<3000){
      int t=(age-1050)*255/1950;
      int r=t*(510-t)*(20+s.width)/65536;
      for(int j=0;j<s.amount;++j){
        byte a=j*256/s.amount;
        lights[count++]={x+(cos8(a)-128)*r/128,y+(sin8(a)-128)*r/150-t*t/600,
          12,dim(CHSV(hash8(shot+45)+j*3,205,255),255-t)};
      }
    }
    return;
  }
  if(id!=0 && id!=1 && id!=7 && id!=8)return;
  gust=fire.gust?max(0,int(sin8(clockMs*(fire.gust+10)/1300))-206):0;
  count=id==0?min(24,int(fire.sparks)):s.amount;
  for(int j=0;j<count;++j){
    uint32_t t=clockMs/(id==1?23+j%9:id==0?9+j%6:id==7?6+j%4:8)+j*193;
    byte age=t,seed=hash8((t>>8)*41+j+1);
    int x=hash8(seed+85);
    if(id==0){
      int h=age*(450-age)/194;
      h=h*(170+seed/3)*fire.rise/25500;
      int drift=(int(sin8(age+seed))-128)*fire.wind/450;
      lights[j]={x+drift+gust/3, h+12,-int(fire.tail),
        dim(flame(220+seed/8),clip(365-age*3/2+gust))};
    }else if(id==1){
      lights[j]={x+(int(sin8(seed+age))-128)*s.width/350,
        270-age*285/255,0,CRGB(174,217,255)};
    }else if(id==7){
      lights[j]={x+age/5,270-age*(290+s.width)/255,s.width,CHSV(seed,184,255)};
    }else{
      lights[j]={x,seed,0,dim(CRGB(255,219,140),max(0,255-abs(int(age)-128)*5))};
    }
  }
}
static CRGB particles(int x,int y){
  CRGB c=CRGB::Black;
  for(int j=0;j<count;++j){
    const Light& l=lights[j];
    int dx=distanceX(l.x,x);
    if(dx>16)continue;
    int dy=y-l.y;
    int length=(dy*l.tail>0)?abs(l.tail)+17:17;
    if(abs(dy)>=length)continue;
    int k=255-dx*15-abs(dy)*255/length;
    if(k>0)c+=dim(l.color,k);
  }
  return c;
}
static CRGB pixel(byte id,int i){
  const Scene& s=scenes[id];
  int x=xy[i][0],y=xy[i][1],w=s.width,n=max(1,int(s.amount));
  switch(id){
    case 0:{
      // Circular sampling keeps noise continuous at the front seam.
      int drift=(int(sin8(phase))-128)*fire.wind*y/80000;
      int noise=inoise8(cos8(x+drift)*3,sin8(x+drift)*3,y*6-clockMs/3);
      int temp=114+w+(noise-110)*3/2+gust-y*100/n;
      return flame(max(temp,135-y*3))+particles(x,y);
    }
    case 1:return CRGB(0,3,11)+dim(CRGB(45,76,108),160-y*8)+particles(x,y);
    case 2:case 7:return particles(x,y);
    case 3:{
      int wave=sin8(x*n+phase/2+sin8(y+phase/3)/2);
      int curtain=sin8(y/2+phase/4+sin8(x*2+phase/3)/3);
      return CHSV(103+sin8(x+y+phase/4)/3,220,clip((wave+curtain)/2+w-110));
    }
    case 4:{
      int edge=(x*n+y*2+phase)&255;
      int k=min(edge,255-edge)-w*126/100;
      return blend(CRGB(220,0,5),CRGB(255,205,146),clip(128+18*k));
    }
    case 5:{
      int twist=y*y/160+int(sin8(phase+y))*y/420;
      int d=distanceX(x*n+twist+phase*2,0);
      return CHSV(150+y/5,clip(80+d*4),clip(255-d*255/(12+w)));
    }
    case 6:{
      int d=distanceX(x+y*n+phase,0),e=distanceX(x-y*n-phase,128);
      return dim(CRGB(0,213,255),255-d*255/(9+w))+
             dim(CRGB(255,12,105),255-e*255/(9+w));
    }
    case 8:return dim(CRGB(255,129,34),w*2)+particles(x,y);
    default:{
      static const CRGB bulbs[]={CRGB(255,7,0),CRGB(0,190,20),CRGB(255,150,0),CRGB(8,40,255),CRGB(240,15,85)};
      int t=clockMs/650,group=i%n,age=clockMs%650;
      int k=min(255,age*255/(1+w*6));
      int v=group==t%n?k:group==(t+n-1)%n?255-k:0;
      return dim(bulbs[group],v);
    }
  }
}
}
