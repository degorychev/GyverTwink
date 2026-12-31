// FastLED integer arithmetic, with the permutation and fonts packed at build time.
function makeRenderer(tables) {
 const {trunc:I,min,max,abs}=Math, clip=x=>min(255,max(0,I(x)));
 const sin=x=>tables[x&255], cos=x=>sin(x+64), signed=x=>x<<24>>24;
 const scale=(x,k)=>x*(k+1)>>8, video=(x,k)=>(x*k>>8)+(x&&k?1:0);
 const dim=(a,k)=>a.map(v=>scale(v,clip(k)));
 const add=(a,b)=>a.map((v,i)=>min(255,v+b[i]));
 const mix=(a,b,k)=>a.map((v,i)=>(v*(256-k)+b[i]*(k+1))>>8);
 const rgb=n=>[n>>16,n>>8&255,n&255], dist=(x,y)=>abs(signed(x-y));
 function hsv(h,s,v){
  const pos=256+(h&255)*3,base=scale(255-s,255-s);
  return [0,1,2].map(j=>scale(scale(tables[pos+j],s)+base,video(v,v)));
 }
 function ease(x){x&=255;const a=x>127?255-x:x;return x>127?255-2*scale(a,a):2*scale(a,a)}
 const perm=x=>assets.perm[x&255],lerp=(a,b,k)=>a+Math.sign(b-a)*scale(abs(b-a),k);
 function gradient(h,x,y,z){
  h&=15;
  let a=h&8?y:x,b=h<4?y:h===12||h===14?x:z;
  if(h&1)a=signed(-a);
  if(h&2)b=signed(-b);
  return ((a+b)>>1)+(a&1);
 }
 function noise(x,y,z){
  let X=x>>8,Y=y>>8,Z=z>>8,u=ease(x),v=ease(y),w=ease(z);
  x=x>>1&127;y=y>>1&127;z=z>>1&127;
  const edge=(j,k)=>lerp(
   gradient(perm(perm(perm(X)+Y+j)+Z+k),x,y-j*128,z-k*128),
   gradient(perm(perm(perm(X+1)+Y+j)+Z+k),x-128,y-j*128,z-k*128),u);
  return clip((lerp(lerp(edge(0,0),edge(1,0),v),lerp(edge(0,1),edge(1,1),v),w)+64)*2);
 }
 function palette(id,idx){
  const base=1024+id%11*48,a=base+((idx&255)>>4)*3,b=base+(a-base+3)%48,f=(idx&15)*16;
  return [0,1,2].map(j=>scale(tables[a+j],255-f)+scale(tables[b+j],f));
 }
 function hash(n){n=Math.imul(n^(n>>>16),0x7feb352d);return (n^(n>>>15))>>>24}
 function scene(id,t,params){
  let [speed,n,w,palette,sparks,rise,tail,wind,gustRate]=params;
  const ms=I(((t*(10+speed))>>>0)/60),phase=I(ms/25),lights=[];
  const gust=gustRate?max(0,sin(I(((ms*(gustRate+10))>>>0)/1300))-206):0;
  function flame(v){
   let h=clip(v);
   if(palette>=2)return hsv([0,0,165,103,210][palette]-I(h/12),255-max(0,h-180)*2,h);
   let temp=video(palette?scale(h,207):h,191),r=(temp&63)*4;
   return temp&128?[255,255,r]:temp&64?[255,r,0]:[r,0,0];
  }
  if(id===2){
   let shot=I(ms/3200),age=ms%3200,x=hash(shot+72),y=145+I(hash(shot+300)*105/255);
   if(age<1050)lights.push([x,I(y*age/1050),50,[255,176,69]]);
   else if(age<3000){
    let a=I((age-1050)*255/1950),r=I(a*(510-a)*(20+w)/65536);
    for(let j=0;j<n;j++){
     let angle=I(j*256/n);
     lights.push([x+I((cos(angle)-128)*r/128),y+I((sin(angle)-128)*r/150)-I(a*a/600),12,
       dim(hsv(hash(shot+45)+3*j,205,255),255-a)]);
    }
   }
  }
  if([0,1,7,8].includes(id)){
   for(let j=0;j<(id===0?sparks:n);j++){
    const tick=I(ms/(id===1?23+j%9:id===0?9+j%6:id===7?6+j%4:8))+j*193;
    let a=tick&255,s=hash((tick>>>8)*41+j+1),x=hash(s+85);
    if(!id)lights.push([x+I((sin(a+s)-128)*wind/450)+I(gust/3),
     I(I(a*(450-a)/194)*(170+I(s/3))*rise/25500)+12,-tail,dim(flame(220+I(s/8)),365-I(a*3/2)+gust)]);
    if(id===1)lights.push([x+I((sin(a+s)-128)*w/350),270-I(a*285/255),0,[174,217,255]]);
    if(id===7)lights.push([x+I(a/5),270-I(a*(290+w)/255),w,hsv(s,184,255)]);
    if(id===8)lights.push([x,s,0,dim([255,219,140],255-abs(a-128)*5)]);
   }
  }
  function particles(x,y){
   let c=[0,0,0];
   for(let [lx,ly,tail,color] of lights){
    let dx=dist(lx,x),dy=y-ly,len=17+(dy*tail>0?abs(tail):0);
    if(dx<=16&&abs(dy)<len)c=add(c,dim(color,255-dx*15-I(abs(dy)*255/len)));
   }
   return c;
  }
  return (x,y,i)=>{
   switch(id){
    case 0:{
     let a=x+I((sin(phase)-128)*wind*y/80000);
     let heat=114+w+I((noise(cos(a)*3,sin(a)*3,y*6-I(ms/3))-110)*3/2)+gust-I(y*100/n);
     return add(flame(max(heat,135-y*3)),particles(x,y));
    }
    case 1:return add(add([0,3,11],dim([45,76,108],160-y*8)),particles(x,y));
    case 2:case 7:return particles(x,y);
    case 3:{
     let wave=sin(x*n+I(phase/2)+I(sin(y+I(phase/3))/2));
     let curtain=sin(I(y/2)+I(phase/4)+I(sin(x*2+I(phase/3))/3));
     return hsv(103+I(sin(x+y+I(phase/4))/3),220,clip(I((wave+curtain)/2)+w-110));
    }
    case 4:{
     let edge=(x*n+y*2+phase)&255;
     return mix([220,0,5],[255,205,146],clip(128+18*(min(edge,255-edge)-I(w*126/100))));
    }
    case 5:{
     let d=dist(x*n+I(y*y/160)+I(sin(phase+y)*y/420)+phase*2,0);
     return hsv(150+I(y/5),clip(80+d*4),clip(255-I(d*255/(12+w))));
    }
    case 6:return add(dim([0,213,255],255-I(dist(x+y*n+phase,0)*255/(9+w))),
                      dim([255,12,105],255-I(dist(x-y*n-phase,128)*255/(9+w))));
    case 8:return add(dim([255,129,34],w*2),particles(x,y));
    default:{
     let j=i%n,step=I(ms/650),k=min(255,I(ms%650*255/(1+w*6)));
     return dim([[255,7,0],[0,190,20],[255,150,0],[8,40,255],[240,15,85]][j],
       j===step%n?k:j===(step+n-1)%n?255-k:0);
    }
   }
  };
 }
 function letters(params,t,map){
  const [big,speed,reverse,width,height,offset,smooth,front,layout,text,colors]=params;
  const ink=rgb(parseInt(colors.slice(0,6),16)),bg=rgb(parseInt(colors.slice(6),16));
  const stride=big?6:4,rows=big?7:5,len=text.length*stride;
  let period=max(I(3200/width),len),phase=0,centers=[];
  if(layout!==2){
   for(let i=0;i<min(250,map.length)&&centers.length<8;i++)if(map[i][0]===0)centers.push(i);
   const time=max(0,t-2700),dwell=I(54000/max(1,speed));
   let index=speed?I(time/dwell)%text.length:0;
   if(!layout){
    phase=(reverse?text.length-1-index:index)*stride*256+(stride-2)*128;
    if(speed&&text.length>1&&dwell-time%dwell<I(dwell/7))return ()=>bg;
   }else{
    phase=(stride-2)*128+(reverse?-1:1)*(I(time*speed*256/14000)%(len*256));
    period=len;
   }
  }else phase=(min(len,16)-2)*128+(reverse?-1:1)*(I(max(0,t-5200)*speed*256/10000)%(period*256));
  function sample(col,row){
   col=(col%period+period)%period;
   if(col>=len||col%stride===stride-1||row<0||row>=rows)return 0;
   return assets.font[text[I(col/stride)]]?.[(big?5:0)+row]&(1<<(stride-2-col%stride))?255:0;
  }
  return (x,y,i)=>{
   x=signed(x);
   if(front&&layout===2){if(abs(x)>64)return bg;x=I((sin(x)-128)*41/128)}
   let u=phase+I(x*3200/width);
   if(layout!==2){
    if(i>=250||abs(x)>64||!centers.length)return bg;
    let j=0;
    while(j+1<centers.length&&y*2>map[centers[j]][1]+map[centers[j+1]][1])j++;
    let mid=centers[j],dx=i-mid,step=I((big?180:300)*width/100);
    if(!layout&&abs(dx)*200>=(stride-1)*step)return bg;
    u=phase+I(dx*25600/step);y=map[mid][1];
   }
   const row=rows-1-Math.round((y-16-offset)*100/(27.3*height)),col=Math.floor((u+128)/256),delta=u-col*256;
   let a=sample(col,row);
   if(smooth){
    let weight=I(max(0,abs(delta)-128+I(smooth*128/100))*100/smooth);
    a+=I((sample(col+(delta<0?-1:1),row)-a)*weight/256);
   }
   return mix(bg,ink,a);
  };
 }
 // Render the same logical RGB buffer as /frame, before physical channel correction.
 return function render(map,state,now,outgoing){
  const [,stamp,start,reset,,id,phase,w,h,crown,level,power,,,params]=state;
  const t=(now-start)>>>0;
  const [speed,scaleValue]=params;
  const counter=(phase+Math.round((now-stamp)/30)*I((speed-128)/10))&65535;
  const color=id===32?letters(params,min(t,(now-reset)>>>0),map):id>=22?scene(id-22,t,params):
   (x,y)=>palette(id,id<11?counter+I((I(w*((x+128)&255)/max(1,h))+y)*scaleValue/100):
    noise(I(((x+128)&255)*scaleValue/10),I(y*scaleValue/10),counter));
  const fade=t<2400?ease(I(t*255/2400)):255;
  for(let i=0;i<map.length;i++){
   let point=map[i],c=color(point[0],point[1],i);
   if(i>=250&&i<306){
    if(crown===1)c=dim([255,154,54],168+I(sin(I(now/17))/3));
    c=c.map(v=>crown===2?0:video(v,I(level*255/100)));
   }
   if(fade<255&&outgoing?.[i])c=mix(outgoing[i],c,fade);
   for(let j=0;j<3;j++)point[j+2]=power?c[j]:0;
  }
 };
}
