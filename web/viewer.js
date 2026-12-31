(()=>{
 const display=el('viewMode'),form=el('sandbox'),pick=el('pick'),fields=el('tune');
 const feedback=el('feedback'),live=el('live');
 let render,state,profile,trial,origin,previous,revision,offset,requesting=false,timeout;
 let actual=false,offline=false,lastTime=0,lastLabel=0;
 const options={'Шрифт':['3×5','5×7'],'Движение':['Влево','Вправо'],'Проекция':['По кругу','Только спереди'],
  'Показ':['По одному','Крупная строка','Вращение'],'Палитра':['Костёр','Камин','Голубая','Изумрудная','Фиолетовая']};
 function controls(id){
  if(id===32)return [['Шрифт'],['Скорость',0,100],['Движение'],['Ширина, %',50,180],['Высота, %',60,150],
   ['Подъём',0,120],['Сглаживание',0,100],['Проекция'],['Показ'],['Надпись'],['Текст'],['Фон']];
  if(id<22)return [['Скорость',0,255],['Масштаб',0,255]];
  const j=id-22;
  const amount=['Высота пламени, %','Снежинки','Искры залпа','Ленты','Полосы','Вихри','Витки','Метеоры','Вспышки','Группы ламп'];
  const width=['Жар','Ветер','Радиус залпа','Ширина сияния','Доля красного','Ширина вихря','Толщина нитей','Длина хвоста','Фоновый свет','Инерция ламп'];
  const keys=[['Скорость',1,100],[amount[j],j===0?10:j===9?2:1,[100,24,24,6,6,6,5,16,24,5][j]],[width[j],1,100]];
  if(!j)keys.push(['Палитра'],['Искры',0,24],['Высота искр, %',10,100],['Хвост',1,60],['Ветер',0,100],['Частота порывов',0,100]);
  return keys;
 }
 function select(){
  if(!profile||!state)return;
  const id=+pick.value,params=profile[id].slice();
  trial=state.slice();trial[5]=id;trial[6]=0;trial[11]=1;trial[14]=params;
  trial[1]=trial[2]=trial[3]=0;origin=performance.now();
  fields.replaceChildren();feedback.textContent='';
  controls(id).forEach(([name,lo,hi],k)=>{
   const label=document.createElement('label'),select=options[name];
   const input=document.createElement(select?'select':'input'),out=document.createElement('output');
   label.textContent=name;label.append(input);
   if(select)select.forEach((s,j)=>input.add(new Option(s,j)));
   else if(k===9){input.type='text';input.maxLength=48}
   else if(k>9)input.type='color';
   else{input.type='range';input.min=lo;input.max=hi;label.append(out);out.textContent=params[k]}
   input.value=k>9?'#'+params[10].slice(k===10?0:6,k===10?6:12):params[k];
   input.oninput=()=>{
    if(k===9)params[k]=input.value.toUpperCase().replace(/\uFE0F/g,'')||' ';
    else if(k>9)params[10]=k===10?input.value.slice(1)+params[10].slice(6):params[10].slice(0,6)+input.value.slice(1);
    else{params[k]=+input.value;out.textContent=input.value}
    if(id===32)origin=performance.now();
   };
   fields.append(label);
  });
 }
 assets.names.forEach((s,i)=>pick.add(new Option(s,i)));
 pick.onchange=select;
 form.onsubmit=async e=>{
  e.preventDefault();
  if(!trial)return;
  const id=trial[5],values=trial[14],text=id===32;
  if(text&&(!values[9].trim()||values[9].length>48||[...values[9]].some(s=>!assets.font[s]))){
   feedback.textContent='Проверьте символы и длину надписи';return;
  }
  const body='apply:'+values.slice(0,text?9:values.length).map(x=>x.toString(16).padStart(2,'0')).join('')+(text?values[10]+values[9]:'');
  el('commit').disabled=true;
  try{
   const r=await fetch('/queue?id='+id,{method:'POST',body,signal:AbortSignal.timeout(6000)});
   if(!r.ok||(await r.json())[0]!==id)throw Error();
   profile[id]=values.slice();display.value='sync';display.onchange();
  }catch{feedback.textContent='Нет подтверждения от ёлки. Проверьте связь.'}
  finally{el('commit').disabled=false}
 };
 if(embed&&frameElement)new ResizeObserver(()=>frameElement.style.height=Math.max(440,document.querySelector('main').offsetHeight+8)+'px').observe(form);
 async function read(path,json=false){
  const r=await fetch('/'+path,{signal:AbortSignal.timeout(5000)});
  if(!r.ok)throw Error(path);
  return json?r.json():new Uint8Array(await r.arrayBuffer());
 }
 function setPoints(bytes,step){
  if(!bytes.length||bytes.length%step)throw Error();
  points=Array.from({length:bytes.length/step},(_,i)=>{
   const q=new Uint8Array(5);q.set(bytes.subarray(i*step,i*step+step));return q;
  });
  el('count').textContent=points.length;
  el('last').textContent=p.max=points.length-1;
  if(+p.value>=points.length)p.value=0;
 }
 function schedule(delay){clearTimeout(timeout);timeout=setTimeout(sync,delay)}
 async function sync(){
  if(requesting)return;
  if(document.hidden||busy)return schedule(500);
  requesting=true;
  const requested=display.value;
  try{
   if(requested!=='actual'&&(!trial||requested!=='preview')){
    if(!render)render=makeRenderer(await read('tables?v='+encodeURIComponent(document.currentScript?.src||'1')));
    const t0=performance.now(),next=await read('sync',true),t1=performance.now();
    const jump=!state||next[2]!==state[2]||next[5]!==state[5];
    if(revision!==next[4]&&!next[12]&&!next[13]){
     setPoints(await read('coordinates'),2);revision=next[4];initialized=false;
    }
    const estimate=next[0]-(t0+t1)/2;
    if(jump||Math.abs(offset-estimate)>500)offset=estimate;
    else if(t1-t0<200)offset+=.15*(estimate-offset);
    if(jump)previous=state?points.map(p=>p.slice(2)):null;
    state=next;
    if(profile)profile[state[5]]=state[14].slice();
    if(requested==='preview'&&(!trial||!profile)){
     profile=await read('profiles',true);
     if(display.value==='preview'){pick.value=state[5];select()}
    }
   }
   actual=requested==='actual'||(requested==='sync'&&(state[12]||state[13]));
   if(actual){
    const packet=await read('frame');
    if(requested===display.value){setPoints(packet,5);revision=null;draw()}
   }
   offline=false;
  }catch{offline=true}
  finally{
   requesting=false;
   schedule(display.value!==requested?0:offline?1700:actual?340:1200);
  }
 }
 display.onchange=()=>{
  form.hidden=display.value!=='preview';
  trial=null;previous=null;actual=display.value==='actual';
  if(embed&&frameElement)frameElement.style.height=form.hidden?'440px':'600px';
  if(!form.hidden&&profile&&state&&offline){pick.value=state[5];select()}
  schedule(0);
 };
 document.addEventListener('visibilitychange',()=>schedule(0));
 function animate(now){
  requestAnimationFrame(animate);
  if(document.hidden||!points.length||now-lastTime<15)return;
  if(spin)angle+=Math.min(60,now-lastTime)*.0007;
  lastTime=now;
  if(!actual&&render&&state){
   if(display.value==='preview'&&trial)render(points,trial,Math.max(0,Math.floor(now-origin)),null);
   else render(points,state,Math.max(state[1],Math.round(now+offset)),previous);
   draw();
  }else if(spin)draw();
  if(now-lastLabel>250){
   lastLabel=now;
   live.textContent=draft?'Примерка':offline?'Нет связи':(actual?'ESP · ':'● ')+points.filter(q=>q[2]+q[3]+q[4]).length+' из '+points.length+' LED';
  }
 }
 requestAnimationFrame(animate);sync();
})();
