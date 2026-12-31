#pragma once
static const char diagnosticPage[] PROGMEM = R"HTML(<!doctype html>
<html lang="ru"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Ёлка · Диагностика</title>
<style>
body{background:#0d191b;color:#effaf7;font:16px system-ui;margin:auto;max-width:540px;padding:18px}
header,div{display:flex;gap:8px;align-items:center}header{justify-content:space-between}
h1{font-size:24px}h2{font-size:18px;margin:22px 0 10px}
p,a{color:#aecac6;font-size:14px;line-height:1.45}
button,input{color:inherit;background:#203438;font:inherit;border:1px solid #385057;border-radius:12px;min-height:46px;min-width:0;flex:1}
button{cursor:pointer}button.on{background:#9df2ce;color:#0b3025}
input{text-align:center;width:60px;accent-color:#9df2ce}
section{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin:8px 0}
aside{position:sticky;top:0;background:#0d191b;padding:10px 0;border-bottom:1px solid #385057}
output{display:block;color:#9df2ce;margin-bottom:10px}aside button{width:100%}
canvas{display:block;width:100%;height:min(48vh,440px);touch-action:pan-y;cursor:grab}
figure{margin:0;background:radial-gradient(ellipse at 50% 70%,#10292d,#051113);border-radius:18px;padding:12px}
figure header{font-size:13px;color:#95eaca}figure button{flex:none;font-size:14px;min-height:36px;padding:0 12px}
details{margin:12px 0;color:#aed3c9;font-size:14px}label{display:flex;align-items:center;gap:8px}
label input{max-width:70px;min-height:36px}summary{cursor:pointer}
@media(min-width:950px){body{max-width:1000px;display:grid;grid-template-columns:1fr 1fr;gap:0 24px}body>header{grid-column:span 2}main{position:sticky;top:10px;align-self:start}canvas{height:60vh}}
body.embed{display:block;padding:0}body.embed article,body.embed>header,body.embed details{display:none}body.embed canvas{height:344px}
#viewMode,#sandbox select,#sandbox input{color:inherit;background:#173437;border:1px solid #385057;border-radius:10px;font:inherit;padding:5px;max-width:100%;min-width:0}
#viewMode{width:100%;margin-bottom:5px;font-size:14px}
#sandbox select{width:100%;min-height:38px}#sandbox label{justify-content:space-between;font-size:14px;min-height:40px}
#sandbox label select,#sandbox label input{max-width:50%;min-height:32px}
#sandbox output{margin:0}#commit{background:#9df2ce;color:#0b3025;width:100%;margin-top:8px}
body.embed canvas{height:306px}
</style>
<body><header><h1>Ёлка · <span id="count">…</span> LED</h1><a href="/">Управление</a></header>
<main><figure>
<select id="viewMode" aria-label="Визуализация"><option value="sync">Синхронно</option><option value="actual">Кадры с ESP</option><option value="preview">Предпросмотр</option></select>
<header><span id="live">Читаю карту…</span><button id="view">Развёртка</button></header>
<canvas id="tree"></canvas><header><span id="hint">Поверните ёлку пальцем</span><button id="spin">Вращать</button></header></figure>
<form id="sandbox" hidden>
<p>Только на экране. Таймер ёлки продолжает работать.</p>
<select id="pick" aria-label="Примерить эффект"></select>
<fieldset id="tune" style="border:0;padding:6px"></fieldset>
<output id="feedback"></output><button id="commit">Применить на ёлке</button>
</form>
<details><summary>Калибровка по передней линии</summary>
<p>8 номеров снизу вверх, затем 3 кольца в порядке подключения. Нумерация с нуля. Шаг 20 см, кольца через 10 см.</p>
<p>Если смотреть сверху, спираль идёт против часовой стрелки, кольца — по часовой.</p>
<input id="anchors" style="width:98%;font-size:14px" aria-label="Передняя линия" value="25 68 110 150 185 211 234 246 262 282 297">
<section><button id="preview">Примерить</button><button id="apply" disabled>Записать</button>
<button id="cancel">Отменить примерку</button><button data-m="14">Вертикальная линия</button></section>
<output id="note">Тест использует записанную карту.</output></details>
<details><summary>Размеры модели · см</summary><section>
<label>Диаметр<input id="diam" type="number" value="90"></label>
<label>Шаг<input id="pitch" type="number" value="20"></label>
<label>Кольца<input id="gap" type="number" value="10"></label></section>
<p>Размеры меняют только вид модели на этом устройстве. Положение точек и цвета берутся из памяти ёлки. Радиусы колец условные. На развёртке слева и справа одна и та же граница оборота.</p></details></main>
<article>
<aside><output id="status">Подключение…</output><button data-m="0">Вернуть обычные эффекты</button></aside>
<div>Яркость теста <input id="b" type="range" min="1" max="48" value="24"><span id="val">24</span></div>
<h2>Цвет всей ёлки</h2>
<section><button data-m="1">🔴 Красный</button><button data-m="2">🟢 Зелёный</button>
<button data-m="3">🔵 Синий</button><button data-m="4">⚪ Белый</button></section>
<h2>Секции и макушка</h2>
<section><button data-m="5">Все секции</button><button data-m="6">Кольцо 24</button>
<button data-m="7">Кольцо 16 · 1</button><button data-m="8">Кольцо 16 · 2</button></section>
<p>Пять отрезков по 50 — красный, зелёный, синий, красный, зелёный. Кольца — красное, зелёное, синее по порядку подключения.</p>
<h2>Один диод · 0–<span id="last">305</span></h2>
<div><button id="minus">−</button><input id="p" aria-label="Индекс" type="number" min="0" max="305" value="0">
<button id="plus">+</button><button data-m="9">Показать</button></div>
<p>Начало колец — 250, 274, 290. Бегущая точка проходит всю цепочку за 37 секунд.</p>
<h2>Геометрия</h2>
<section><button data-m="10">Бегущая точка</button><button data-m="11">Снизу вверх</button>
<button data-m="12">Вращение</button><button data-m="13">Четыре сектора</button>
<button data-m="14">Вертикальная линия</button></section>
<p>Полоса должна подниматься горизонтально. При вращении светлая линия должна идти по часовой стрелке, если смотреть сверху. Сектора должны образовать вертикальные полосы.</p>
<p>Через 10 минут после последней команды вернутся обычные эффекты. Яркость ограничена общим уровнем и максимумом 48 из 255.</p>
</article><script>
const el=id=>document.getElementById(id),p=el('p'),b=el('b'),out=el('status'),buttons=document.querySelectorAll('[data-m]');
let mode=0,busy=false;
async function run(m){
 if(busy)return;
 busy=true;
 try{
  let r=m===undefined?await fetch('/test'):await fetch('/test?m='+m+'&p='+p.value+'&b='+b.value,{method:'POST',body:'test'});
  if(!r.ok)throw Error(r.status===409?'Включите ёлку, проверьте яркость и завершите калибровку':'Проверьте индекс 0–'+p.max);
  let [n,i,v,x,y]=await r.json();mode=n;
  for(let btn of buttons)btn.classList.toggle('on',+btn.dataset.m===n);
  out.textContent=n===9?'Диод '+i+' · X '+x+' · Y '+y:n?document.querySelector('[data-m="'+n+'"]').textContent:'Обычные эффекты';
  if(m!==undefined||!window.loaded){p.value=i;b.value=v;el('val').textContent=v;window.loaded=true}
 }catch(e){out.textContent=e.message}finally{busy=false}
}
for(let btn of buttons)btn.onclick=()=>run(+btn.dataset.m);
el('minus').onclick=()=>{p.stepDown();run(9)};
el('plus').onclick=()=>{p.stepUp();run(9)};
b.oninput=()=>el('val').textContent=b.value;
b.onchange=()=>{if(mode)run(mode)};
run();setInterval(()=>run(),15000);
const embed=location.search==='?embed';
document.body.classList.toggle('embed',embed);
const canvas=el('tree'),ctx=canvas.getContext('2d');
let points=[],angle=0,flat=false,spin=false,drag=null,coords=[];
let draft=null,initialized=false;
const anchors=el('anchors'),note=el('note'),apply=el('apply');
function discard(){draft=null;apply.disabled=true;note.textContent='Тест использует записанную карту.';draw()}
el('cancel').onclick=()=>{discard();initialized=false};
anchors.oninput=discard;
async function geometry(save){
 const source=anchors.value,ids=source.trim().split(/[ ,;]+/);
 if(ids.length!==11){note.textContent='Введите 11 номеров';return}
 if(save&&(!draft||!confirm('Заменить карту на ёлке?')))return;
 try{
  const res=await fetch('/geometry?'+new URLSearchParams(Object.entries(ids)),save?{method:'POST',body:'save'}:{});
  if(!res.ok)throw Error('Проверьте последовательность и границы колец. Нужно 306 LED.');
  const data=new Uint8Array(await res.arrayBuffer());
  if(data.length!==612||source!==anchors.value)return;
  draft=save?null:data;apply.disabled=save;spin=false;angle=0;spinning(false);
  note.textContent=save?'Записано. Включите вертикальную линию.':'Примерка · белые точки обозначают переднюю линию. Ёлка без изменений.';
  draw();
 }catch(e){note.textContent=e.message}
}
el('preview').onclick=()=>geometry(false);
apply.onclick=()=>geometry(true);
for(let input of document.querySelectorAll('details input[type=number]')){
 try{input.value=localStorage.getItem(input.id)||input.value}catch{}
 input.oninput=()=>{draw();try{localStorage.setItem(input.id,input.value)}catch{}};
}
function draw(){
 let w=canvas.clientWidth,h=canvas.clientHeight,d=Math.min(devicePixelRatio,2);
 if(canvas.width!==Math.round(w*d)||canvas.height!==Math.round(h*d)){
  canvas.width=Math.round(w*d);canvas.height=Math.round(h*d);
 }
 ctx.setTransform(d,0,0,d,0,0);ctx.clearRect(0,0,w,h);
 const val=id=>Math.min(1000,Math.max(1,+el(id).value||1));
 const map=draft?points.map((q,i)=>[draft[i*2],draft[i*2+1],...(draft[i*2]===0?[255,255,255]:[0,60,55])]):points;
 const ids=map.flatMap(([x],i)=>x===0?[i]:[]),wire=i=>i+Math.floor(i/50);
 const calibrated=ids.length===11&&ids[7]<250&&ids[8]>=250;
 if(calibrated&&!draft&&!initialized){anchors.value=ids.join(' ');initialized=true}
 const lengths=ids.slice(0,7).map((id,j)=>wire(ids[j+1])-wire(id));
 let turns=calibrated?7+wire(ids[0])/lengths[0]+(wire(249)-wire(ids[7]))/lengths[6]:12;
 let H=turns*val('pitch'),total=H+3*val('gap'),R=val('diam')/2;
 let k=Math.min((w-30)/(2*R),(h-36)/(total+.32*R));
 coords=map.map(([x,y,r,g,b],i)=>{
  let a=x*Math.PI/128+angle,z=y*total/255;
  let radius=i>=250&&i<306?(i<274?3.5:2.4):Math.max(3.5,R*(1-z/H));
  if(calibrated&&i<250){
   let j=0;while(j<6&&i>=ids[j+1])j++;
   let t=(wire(i)-wire(ids[j]))/lengths[j];
   let u=Math.max(0,Math.min(6,j+t-.5)),lo=Math.floor(u);
   radius=R*(lengths[lo]+(lengths[Math.min(6,lo+1)]-lengths[lo])*(u-lo))/lengths[0];
   z=(wire(ids[0])/lengths[0]+j+t)*val('pitch');
  }else if(calibrated)z=H+val('gap')*(i<274?1:i<290?2:3);
  let depth=Math.cos(a);
  return {i,r,g,b,depth:flat?1:depth,
    u:flat?12+((x+128)%256)*(w-24)/255:w/2+Math.sin(a)*radius*k,
    v:flat?h-14-y*(h-28)/255:h/2+(total/2-z+.16*radius*depth)*k};
 }).sort((a,b)=>a.depth-b.depth);
 ctx.strokeStyle='#224145';ctx.lineWidth=1;
 if(flat){
  for(let i=0;i<=4;i++){let x=12+(w-24)*i/4;ctx.beginPath();ctx.moveTo(x,12);ctx.lineTo(x,h-12);ctx.stroke()}
 }else{
  for(let i=0;i<3;i++){let u=w/2+(i-1)*R*k;ctx.beginPath();ctx.moveTo(w/2,h/2+(total/2-H)*k);ctx.lineTo(u,h/2+total*k/2);ctx.stroke()}
 }
 for(let {i,u,v,r,g,b,depth} of coords){
  let lit=r+g+b>0,size=flat?2.6:2.6+depth*.75;
  ctx.globalAlpha=depth<0?.35:1;
  ctx.fillStyle=lit?'rgb('+[r,g,b]+')':'#426268';
  ctx.shadowColor=ctx.fillStyle;ctx.shadowBlur=lit?7*d:0;
  ctx.beginPath();ctx.arc(u,v,size,0,7);ctx.fill();
  ctx.shadowBlur=0;
  if(i===+p.value&&mode===9){ctx.globalAlpha=1;ctx.strokeStyle='#fff';ctx.beginPath();ctx.arc(u,v,8,0,7);ctx.stroke()}
 }
 ctx.globalAlpha=1;
}
function spinning(v){spin=v;el('spin').textContent=v?'Стоп':'Вращать'}
el('view').onclick=()=>{flat=!flat;spinning(false);el('spin').hidden=flat;el('view').textContent=flat?'Объём':'Развёртка';el('hint').textContent=flat?'Нажмите точку для проверки':'Поверните ёлку пальцем';draw()};
el('spin').onclick=()=>spinning(!spin);
canvas.onpointerdown=e=>{spinning(false);drag=[e.clientX,angle];canvas.setPointerCapture(e.pointerId)};
canvas.onpointermove=e=>{if(drag&&!flat){angle=drag[1]+(e.clientX-drag[0])*.016;draw()}};
canvas.onpointercancel=()=>drag=null;
canvas.onpointerup=e=>{
 if(drag&&Math.abs(e.clientX-drag[0])<5){
  let rect=canvas.getBoundingClientRect(),best=13,hit;
  for(let q of coords){let dist=Math.hypot(q.u-e.clientX+rect.left,q.v-e.clientY+rect.top);if(dist<best){best=dist;hit=q}}
  if(hit&&el('viewMode').value!=='preview'){p.value=hit.i;run(9)}
 }
 drag=null;
};
window.onresize=draw;
</script><script src="/viewer.js?v=)HTML" VIEW_REV R"HTML("></script></html>)HTML";
