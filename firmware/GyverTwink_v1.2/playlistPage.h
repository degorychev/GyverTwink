#pragma once
static const char playlistPage[] PROGMEM=R"LIST(<!doctype html>
<html lang="ru"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Эффекты</title>
<style>
*{box-sizing:border-box}body{margin:0;color:#153a30;background:#fff;font:15px system-ui}
header{background:#123d34;color:white;border-radius:16px;padding:14px}
small,summary,h3{font-size:13px;font-weight:600}small{color:#a7e4c6}
h2{font-size:21px;margin:6px 0;letter-spacing:-.4px}
#next{font-size:14px;color:#dcf7ed}#remaining{float:right;font-variant-numeric:tabular-nums}
button,select{cursor:pointer;font:inherit;color:inherit;background:none;border:none}
section{display:flex;align-items:center;border-bottom:1px solid #e6eee9}
section button:first-child{flex:1;display:flex;align-items:center;gap:12px;padding:12px 4px;text-align:left}
.star{font-size:23px;width:44px;height:44px;color:#a7b3b0}.on{color:#cd850c}
header .star{float:right;color:#fff}header .on{color:#ffda75}
i{font:13px system-ui;color:#688379;min-width:20px;text-align:center}
b{height:12px;width:12px;border-radius:50%;flex:none}
summary{cursor:pointer;padding:12px 4px}
label{display:flex;gap:8px;align-items:center;font-size:14px;min-height:44px;justify-content:space-between}
input[type=range]{width:38%;margin-left:auto;accent-color:#24825b}
output{min-width:30px;text-align:right}select{max-width:48%}
nav{display:flex;align-items:center;gap:8px;margin:6px 0}
#find{width:45%;margin-left:auto;border:1px solid #bdd4c9;border-radius:12px;padding:9px;font:inherit}
h3{margin:0;padding:8px;background:#edf5f0;color:#367459;border-radius:8px}
#list{overflow:auto;max-height:342px;scrollbar-width:thin}
#err{color:#9e3b18;font-size:13px}
#words{box-sizing:border-box;width:100%;font:16px system-ui;border:1px solid #bdd4c9;border-radius:10px;padding:10px}
#message button{padding:10px;width:100%;background:#167556;color:white;border-radius:10px}
#message input[type=color]{height:34px;border:0;background:none}
#message small{color:#48685f}
</style>
<header><small id="remaining"></small><small id="state">Подключение…</small>
<h2><button id="fav" class="star" aria-label="Избранное"></button><span id="title"></span></h2>
<div id="next"></div></header>
<div id="err" role="status"></div>
<details open><summary>Настройки эффекта</summary>
<form id="message" hidden>
<input id="words" maxlength="48" aria-label="Текст" required>
<small>До 48 знаков · А–Я, A–Z, цифры, ! ? . , : + − / ❤</small>
<label>Текст<input type="color" id="ink">Фон<input type="color" id="back"></label>
<button>Показать с начала</button>
<small>Для крупных цифр выберите «По одному». При скорости 0 первый знак остаётся в центре. Проекция применяется к вращению.</small>
</form><div id="params"></div></details>
<nav><strong>Эффекты · 33</strong><input type="search" id="find" placeholder="Поиск" aria-label="Поиск эффектов"></nav>
<div id="list"></div>
<script>
const names=["Party · градиент","Rainbow · градиент","Stripe · градиент","Sunset · градиент","Pepsi · градиент","Warm · градиент","Cold · градиент","Hot · градиент","Pink · градиент","Cyber · градиент","RedWhite · градиент","Party · шум","Rainbow · шум","Stripe · шум","Sunset · шум","Pepsi · шум","Warm · шум","Cold · шум","Hot · шум","Pink · шум","Cyber · шум","RedWhite · шум","Костёр","Снегопад","Фейерверк","Северное сияние","Карамельная трость","Торнадо","ДНК","Метеоритный дождь","Шампанское","Советская гирлянда"];
names.push('Бегущая строка');
const $=id=>document.getElementById(id);
const has=(mask,i)=>Math.floor(mask/2**i)%2===1;
let editing=false;
$('message').oninput=()=>{editing=true;$('words').setCustomValidity('')};
$('message').onsubmit=e=>{
 e.preventDefault();
 const msg=$('words').value.toUpperCase().replace(/−/g,'-').replace(/\uFE0F/g,'').trim();
 if(!/^[А-ЯЁA-Z0-9 !?.,:+/❤-]{1,48}$/.test(msg)){
  $('words').setCustomValidity('Проверьте длину и символы строки');$('words').reportValidity();return;
 }
 editing=false;
 post('text:'+$('ink').value.slice(1)+$('back').value.slice(1)+msg,32);
};
let data,oldKey='',busy=false,waiting=[],drag=false;
function resize(){if(frameElement)frameElement.style.height=document.body.offsetHeight+6+'px'}
new ResizeObserver(resize).observe(document.body);
function star(btn,i){
 const on=has(data[3],i);
 btn.textContent=on?'★':'☆';btn.className='star'+(on?' on':'');
 btn.setAttribute('aria-pressed',String(on));
 btn.setAttribute('aria-label',(on?'Убрать из избранного · ':'В избранное · ')+names[i]);
 btn.onclick=()=>post('fav',i,+!on);
}
function list(){
 const [active,left,random,mask,status,queue]=data;
 const q=$('find').value.trim().toLowerCase();
 const root=$('list'),last=root.scrollTop;
 root.replaceChildren();
 const pool=names.map((_,i)=>i).filter(i=>i!==active&&!queue.includes(i));
 function group(title,ids,queued){
  const show=ids.filter(i=>i!==active&&names[i].toLowerCase().includes(q));
  if(!show.length)return;
  const h=document.createElement('h3');h.textContent=title+' · '+show.length;root.append(h);
  for(const i of show){
   let row=document.createElement('section'),play=document.createElement('button'),fav=document.createElement('button');
   play.innerHTML='<i>'+(queued?queue.indexOf(i)+1:'·')+'</i><b style="background:hsl('+i*137+' 65% 54%)"></b>'+names[i];
   play.onclick=()=>post('play',i);
   star(fav,i);row.append(play,fav);root.append(row);
  }
 }
 group(random?'Случайная очередь':'По порядку',queue,true);
 group('Уже в этом круге',pool.filter(i=>!mask||has(mask,i)));
 group('Вне очереди',pool.filter(i=>mask&&!has(mask,i)));
 if(!root.childElementCount)root.textContent='Других совпадений нет';
 root.scrollTop=last;
}
function render(d){
 const [id,left,random,mask,status,queue,fields]=d;
 const changed=!data||id!==data[0];
 data=d;
 $('title').textContent=names[id];star($('fav'),id);
 $('state').textContent=['Сейчас','Питание выключено','Идёт тест'][status];
 $('remaining').textContent=left<0?'Вручную':Math.floor(left/60)+':'+String(left%60).padStart(2,'0');
 $('next').textContent=(left<0?'По кнопке · ':'Далее · ')+names[queue[0]];
 const key=[id,random,mask,...queue].join();
 if(key!==oldKey){list();oldKey=key}
 const params=$('params');
 $('message').hidden=id!==32;
 if(id===32&&!editing){
  $('words').value=d[7];$('ink').value='#'+d[8].slice(0,6);$('back').value='#'+d[8].slice(6);
 }
 if(changed)params.replaceChildren();
 fields.forEach(([name,v,min,max],k)=>{
  if(changed){
   const label=document.createElement('label'),palette=({'Палитра':['Костёр','Камин','Голубая','Изумрудная','Фиолетовая'],'Шрифт':['3×5','5×7'],'Движение':['Влево','Вправо'],'Проекция':['По кругу','Только спереди'],'Показ':['По одному','Крупная строка','Вращение']})[name];
   label.textContent=name;
   const control=document.createElement(palette?'select':'input'),out=document.createElement('output');
   if(palette)palette.forEach((n,j)=>control.add(new Option(n,j)));
   else{control.type='range';control.min=min;control.max=max;label.append(control,out)}
   if(palette)label.append(control);
   control.oninput=()=>out.textContent=control.value;
   control.onchange=()=>post('param',id,+control.value,k);
   params.append(label);
  }
  const label=params.children[k];label.children[0].value=v;
  if(label.children[1])label.children[1].textContent=v;
 });
}
$('find').oninput=()=>{if(data){list();$('list').scrollTop=0}};
document.onpointerdown=()=>drag=true;
document.onpointerup=document.onpointercancel=()=>drag=false;
window.onblur=()=>drag=false;
function post(action,id,v=0,k=0){waiting.push([action,id,v,k]);tick()}
async function tick(){
 if(busy||(!waiting.length&&(drag||document.hidden)))return;
 busy=true;
 const job=waiting.shift();
 try{
  const [action,id,v,k]=job||[];
  const r=await fetch(job?'/queue?id='+id+'&v='+v+'&k='+k:'/queue',{method:job?'POST':'GET',body:action,signal:AbortSignal.timeout(4500)});
  if(!r.ok)throw Error(r.status===409?'Эффект уже сменился':'Команда отклонена');
  const d=await r.json();
  if(!waiting.length&&!drag)render(d);
  $('err').textContent='';
 }catch(e){$('err').textContent=e.name==='Error'?e.message:'Нет связи. Повторяю…'}
 finally{busy=false;if(waiting.length)tick()}
}
setInterval(tick,1200);document.onvisibilitychange=tick;tick();
</script></html>)LIST";
