'use strict';
const $ = id => document.getElementById(id);
const clone = value => structuredClone(value);
const colors = {compute:'#6279d9',register:'#b788c5',buffer:'#47a99d',cache:'#e0a146',memory:'#5697c8',buffer_cache:'#88a453',interconnect:'#7b91a6',group:'#566b83'};
const labels = {compute:'计算单元',register:'寄存器',buffer:'Buffer',cache:'Cache',memory:'Memory',buffer_cache:'Buffer / Cache',interconnect:'存储连线'};
const accessVisibility=new Map();
let lastClick={id:null,time:0};
let doc, positions={}, scope=null, selection=null, catalog={}, history=[], future=[], dragging=null;
function element(tag, text, cls){ const e=document.createElement(tag); if(text!==undefined)e.textContent=text;if(cls)e.className=cls;return e; }
function message(text, ok=false){$('messages').textContent=text;$('validity').textContent=ok?'✓ 浏览器基础检查通过':'待检查';}
const draftKey='archsearch.editor.draft.v1';
let saveTimer, draftWritesAllowed=false;
function saveDraft(){draftWritesAllowed=true;clearTimeout(saveTimer);saveTimer=setTimeout(()=>{try{localStorage.setItem(draftKey,JSON.stringify({schema:'archsearch.editor.v1',architecture:doc,layout:positions}));$('draftStatus').textContent='草稿已保存在此浏览器';}catch(e){$('draftStatus').textContent='草稿保存失败，请下载项目备份';}},250);}
function check(raw){return ArchSearchChecks.validate(raw,catalog);}
function snapshot(){return clone({doc,positions,scope,selection,manual:[...manualScopes]});}
function checkpoint(){history.push(snapshot());if(history.length>60)history.shift();future=[];}
function restore(state){({doc,positions,scope,selection}=clone(state));manualScopes.clear();for(const key of state.manual||[])manualScopes.add(key);render();saveDraft();message('已恢复编辑状态，请重新检查。');}
function changed(){render();saveDraft();message('修改尚未检查。下载后请用本地 ArchSearch 完整校验、生成实例。');}
function freshId(prefix){let n=0;const used=new Set([...doc.components.map(c=>c.id),...Object.keys(doc.groups||{})]);while(used.has(prefix+n))n++;return prefix+n;}
function components(){return new Map(doc.components.map(c=>[c.id,c]));}
function groups(){return doc.groups||{};}
function owners(){const result={};for(const [id,g] of Object.entries(groups()))for(const member of g.members)result[member]=id;return result;}
function inlineTemplates(){return ARCHSEARCH_DATA.presentation?.inlineGroupTemplates||[];}
function members(){return ArchSearchLayout.members(doc,scope,inlineTemplates());}
function displayScope(id){return ArchSearchLayout.scopeFor(doc,id,inlineTemplates());}

function endpoints(){return doc.components.flatMap(c=>c.type==='buffer_cache'?[c.id+'.buffer',c.id+'.cache']:['buffer','cache','memory','register'].includes(c.type)?[c.id]:[]);}
function appendMember(id){if(scope)groups()[scope].members.push(id);}
function setScope(id){scope=displayScope(id);selection=null;render();}
function selected(){if(!selection)return null;if(selection.kind==='bundle'||selection.kind==='access')return selection;if(['component','bandwidth'].includes(selection.kind))return doc.components.find(c=>c.id===selection.id);if(selection.kind==='group')return groups()[selection.id];return null;}
function revealInspector(){document.body.classList.remove('canvas-focus');document.body.classList.add('inspector-open');$('focus').textContent='专注画布';document.querySelector('aside.right').scrollTop=0;}
function pick(kind,id){selection={kind,id};render();revealInspector();}
function formatRate(value){return value===undefined?'未配置':`${Number(value).toLocaleString()} B/s (${Number(value)/1e9} GB/s)`;}
function linkSummary(link){
  const card=element('div',undefined,'link-card');card.append(element('b',link.id),element('p',`${link.src} → ${link.dst}`,'link-direction'));
  const bw=link.bandwidth||{};
  for(const text of [`读带宽：${formatRate(bw.read)}`,`写带宽：${formatRate(bw.write)}`,`读写共享：${bw.shared?'是':'否'}`,...(bw.shared?[`共享总带宽：${formatRate(bw.total)}`]:[]),`延迟：${Number(link.latency_seconds||0)*1e9} ns`])card.append(element('div',text));
  for(const {owner,key,port} of portList())if(port.links.includes(link.id))card.append(portButton(owner,key,port));
  card.append(button('编辑 '+link.id,()=>pick('component',link.id)));return card;
}
function button(text, fn, cls){const e=element('button',text,cls);e.onclick=()=>Promise.resolve().then(fn).catch(e=>message(e.message));return e;}
function input(label,value,type='text'){const e=element('input');e.type=type;e.setAttribute('aria-label',label);e.value=value??'';$('inspector').append(element('label',label),e);return e;}
function select(label,values,value){const e=element('select');e.setAttribute('aria-label',label);for(const v of [...new Set(value===undefined?values:[...values,value])]){const o=element('option',v);o.value=v;e.append(o);}if(value!==undefined)e.value=value;$('inspector').append(element('label',label),e);return e;}
function area(label,value){const e=element('textarea');e.setAttribute('aria-label',label);e.value=JSON.stringify(value,null,2);e.spellcheck=false;$('inspector').append(element('label',label),e);return e;}
function portList(){
  return doc.components.flatMap(owner=>Object.entries(owner.ports||{}).map(([key,port])=>({owner,key,port})));
}
function portButton(owner,key,port){
  const caption=owner.id+':'+key;
  return button(caption+' · '+port.policy+' ('+port.links.length+')',()=>openPort(owner,key),'tree-item');
}
function openPort(owner,key=null){
  selection={kind:'bandwidth',id:owner.id,portKey:key};
  render();revealInspector();
}
function attachedLinks(owner){
  const cs=components();
  function touches(ref){
    const seen=new Set();
    while(Object.hasOwn(doc.port_aliases||{},ref)&&!seen.has(ref)){
      seen.add(ref);ref=doc.port_aliases[ref];
    }
    if(cs.has(ref))return ref===owner.id;
    return ref.split(':')[0]===owner.id||
      (owner.type==='buffer_cache'&&[owner.id+'.buffer',owner.id+'.cache'].includes(ref));
  }
  return doc.components.filter(c=>c.type==='interconnect'&&(touches(c.src)||touches(c.dst)));
}
function editPort(box,owner,key){
  const port=key===null?null:owner.ports[key];
  const other=new Set(Object.entries(owner.ports||{}).filter(([k])=>k!==key).flatMap(([,p])=>p.links));
  const name=input('端口名称',key||'');
  const rate=input('端口总带宽（B/s）',port?.bandwidth??owner.bandwidth?.total??'','number');
  const policy=select('分配策略',['per_request','static','dynamic','token_bucket'],port?.policy||'per_request');
  const help=element('p','','hint');box.append(help);
  const list=element('div',undefined,'port-links');
  const choices=new Map();
  for(const link of attachedLinks(owner)){
    const label=element('label'),cb=element('input');
    cb.type='checkbox';cb.checked=!!port?.links.includes(link.id);cb.disabled=other.has(link.id);
    label.append(cb,document.createTextNode(link.id+(cb.disabled?'（已分配）':'')));
    label.title=link.src+' → '+link.dst;list.append(label);choices.set(link.id,cb);
  }
  const count=element('b');
  function update(){count.textContent='已选 '+[...choices.values()].filter(cb=>cb.checked).length+' 条连线';}
  list.onchange=update;update();
  const row=element('div',undefined,'row');
  for(const [caption,value] of [['全选可用',true],['清空',false]])row.append(button(caption,()=>{
    for(const cb of choices.values())if(!cb.disabled)cb.checked=value;
    update();
  }));
  box.append(count,row,list);
  if(!choices.size)box.append(element('p','请先连接此存储组件。','hint'));
  const params=area('可选参数（JSON）',port?.parameters||{});
  const hints={per_request:'按活跃请求数均分总带宽。',static:'按启用单元固定均分，空闲份额保留。',dynamic:'按当前活跃单元均分，同一单元内再按请求均分。',token_bucket:'沿用现有 Token Bucket 模型。参数需包含 burst_bytes。'};
  function sync(){help.textContent=hints[policy.value];params.disabled=policy.value==='per_request';}
  policy.onchange=sync;sync();
  function save(remove){
    const next=clone(owner.ports||{});
    if(key!==null)delete next[key];
    if(!remove){
      const id=name.value.trim();
      if(!id||['__proto__','constructor','prototype'].includes(id)||Object.hasOwn(next,id))throw Error('端口名称为空、重复或无效');
      const selected=new Set([...choices].filter(([,cb])=>cb.checked).map(([link])=>link));
      const links=[...(port?.links||[]).filter(link=>selected.has(link)),...[...selected].filter(link=>!port?.links.includes(link))];
      const entry={bandwidth:Number(rate.value),policy:policy.value,links};
      if(!params.disabled){
        const obj=JSON.parse(params.value);
        if(!obj||Array.isArray(obj)||typeof obj!=='object')throw Error('策略参数应为 JSON 对象');
        if(obj.units)for(const ref of port?.links||[])if(!selected.has(ref))delete obj.units[ref];
        if(Object.keys(obj).length)entry.parameters=obj;
      }
      next[id]=entry;
    }
    check({...doc,components:doc.components.map(c=>c===owner?{...c,ports:next}:c)});
    checkpoint();
    if(Object.keys(next).length)owner.ports=next;else delete owner.ports;
    selection={kind:'component',id:owner.id};changed();
  }
  box.append(button('保存端口',()=>save(false)),button('返回组件',()=>pick('component',owner.id)));
  if(port)box.append(button('删除端口',()=>save(true),'danger'));
}
function renderInspector(){
  const box=$('inspector');box.replaceChildren();$('raw').value=JSON.stringify(doc,null,2);
  const item=selected();
  if(!item){$('inspectorTitle').textContent='架构属性';const id=input('架构 ID',doc.id);const desc=input('描述',doc.description||'');box.append(button('保存架构属性',()=>{checkpoint();doc.id=id.value;doc.description=desc.value;changed();}));box.append(element('p','选择存储组件可添加带宽端口。双击组件组进入层级。','hint'));return;}
  const kind=selection.kind;
  if(kind==='bandwidth'){
    $('inspectorTitle').textContent=item.id+' / 带宽端口';
    editPort(box,item,selection.portKey);return;
  }
  $('inspectorTitle').textContent=selection.id;
  box.append(element('span',kind==='component'?(labels[item.type]||item.type):kind==='bundle'?'聚合连接':kind==='access'?'计算访问':'组件组','badge'));
  if(kind==='access'){
    box.append(element('p','计算访问关系：说明计算单元可以读取或写入哪些存储。它不是独立的搬运 Interconnect，没有单独的链路带宽或延迟。','hint'));
    for(const record of item.records){const card=element('div',undefined,'link-card');card.append(element('b',record.unit),element('p',record.storage),element('div',`方向：${record.read?'存储 → 计算（读）':''}${record.read&&record.write?'；':''}${record.write?'计算 → 存储（写）':''}`),button('查看计算单元',()=>pick('component',record.unit)));box.append(card);}
    return;
  }
  if(kind==='bundle'){
    box.append(element('p','仅合并画布显示，实际连接、方向和带宽配置不变。','hint'));
    for(const id of item.links){const link=components().get(id);if(link?.type==='interconnect')box.append(linkSummary(link));else box.append(button(id,()=>pick('component',id),'tree-item'));}
    return;
  }
  if(kind==='group'){
    box.append(element('p',`模板标签：${item.template} · ${item.members.length} 个直接成员`,'hint'));
    const limit=input('最大驻留 Task 数（留空不限制）',item.max_resident_tasks,'number');
    limit.min=1;limit.step=1;
    box.append(button('保存驻留上限',()=>{
      const n=Number(limit.value);
      if(limit.validity.badInput||limit.value!==''&&(!Number.isSafeInteger(n)||n<1))throw Error('驻留上限必须为正整数');
      checkpoint();
      if(limit.value==='')delete item.max_resident_tasks;
      else item.max_resident_tasks=n;
      changed();
    }));
    box.append(button('进入组件组',()=>setScope(selection.id)));
    box.append(button('删除空组件组',()=>{if(item.members.length)throw Error('请先移出或删除组内成员。');checkpoint();const id=selection.id;for(const g of Object.values(groups()))g.members=g.members.filter(x=>x!==id);delete doc.groups[id];for(const alias of Object.keys(doc.port_aliases||{}))if(alias.startsWith(id+':'))delete doc.port_aliases[alias];selection=null;changed();},'danger'));return;
  }
  const parentGroup=select('所属组件组',['(root)',...Object.keys(groups())],owners()[item.id]||'(root)');
  let cap,src,dst,latency,access,readRate,writeRate,sharedRate,totalRate;
  if(item.capacity_bytes!==undefined)cap=input('容量（bytes）',item.capacity_bytes,'number');
  if(item.type==='interconnect'){src=select('源存储端点',endpoints(),item.src);dst=select('目标存储端点',endpoints(),item.dst);latency=input('延迟（ns）',Number(item.latency_seconds||0)*1e9,'number');
    readRate=input('读带宽（B/s）',item.bandwidth?.read,'number');writeRate=input('写带宽（B/s）',item.bandwidth?.write,'number');
    sharedRate=select('读写共享带宽',['是','否'],item.bandwidth?.shared?'是':'否');totalRate=input('共享总带宽（B/s）',item.bandwidth?.total,'number');
    const syncShared=()=>{totalRate.disabled=sharedRate.value!=='是';};sharedRate.onchange=syncShared;syncShared();
    for(const {owner,key,port} of portList())if(port.links.includes(item.id))box.append(portButton(owner,key,port));
  }
  if(item.type==='compute')access=area('可访问的存储端点 / 端口',doc.compute_access[item.id]||[]);
  if(!['compute','interconnect'].includes(item.type)){
    box.append(element('h3','带宽端口'));
    for(const [key,port] of Object.entries(item.ports||{}))box.append(portButton(item,key,port));
    box.append(button('＋ 新建带宽端口',()=>openPort(item)));
  }
  let replacement,writePolicy,allocation;
  if(['cache','buffer_cache'].includes(item.type)){
    const legacy=item.hit_policy!==undefined&&item.write_policy===undefined&&item.write_allocate_policy===undefined;
    replacement=select('缓存替换',['lru','always_miss'],item.replacement_policy??(legacy?'always_miss':'lru'));
    writePolicy=select('写命中',['write_evict','write_through','write_back'],item.write_policy??'write_evict');
    allocation=select('写未命中',['no_write_allocate','fetch_on_write'],item.write_allocate_policy??'no_write_allocate');
    const sync=()=>{
      writePolicy.disabled=replacement.value==='always_miss';
      if(writePolicy.disabled)writePolicy.value='write_evict';
      allocation.disabled=writePolicy.value==='write_evict';
      if(allocation.disabled)allocation.value='no_write_allocate';
    };
    replacement.onchange=writePolicy.onchange=sync;sync();
  }
  const advanced=clone(item);
  if(replacement)for(const k of ['replacement_policy','write_policy','write_allocate_policy','hit_policy','miss_policy'])delete advanced[k];
  delete advanced.ports;delete advanced.id;delete advanced.type;delete advanced.capacity_bytes;if(src){delete advanced.src;delete advanced.dst;delete advanced.latency_seconds;delete advanced.bandwidth;}
  const attributes=area('组件属性（operations / bandwidth / 策略）',advanced);
  box.append(button('应用组件属性',()=>{const attrs=JSON.parse(attributes.value);if('ports' in attrs)throw Error('请在带宽端口区域编辑端口');if('id' in attrs||'type' in attrs)throw Error('ID 和组件类型不可在属性区覆盖。');const next={...attrs,id:item.id,type:item.type};if(replacement)Object.assign(next,{replacement_policy:replacement.value,write_policy:writePolicy.value,write_allocate_policy:allocation.value});if(cap)next.capacity_bytes=Number(cap.value);if(item.ports)next.ports=clone(item.ports);if(src)Object.assign(next,{src:src.value,dst:dst.value,latency_seconds:Number(latency.value)/1e9,bandwidth:{...clone(item.bandwidth||{}),read:Number(readRate.value),write:Number(writeRate.value),shared:sharedRate.value==='是'}});if(src){if(sharedRate.value==='是')next.bandwidth.total=Number(totalRate.value);else delete next.bandwidth.total;for(const field of [readRate,writeRate,latency,...(sharedRate.value==='是'?[totalRate]:[])])if(field.value.trim()===''||!Number.isFinite(Number(field.value))||Number(field.value)<0)throw Error('带宽和延迟必须为非负有限数值。');}const nextAccess=access?JSON.parse(access.value):null;check({...doc,components:doc.components.map(c=>c.id===item.id?next:c)});checkpoint();for(const g of Object.values(groups()))g.members=g.members.filter(id=>id!==item.id);if(parentGroup.value!=='(root)')groups()[parentGroup.value].members.push(item.id);doc.components[doc.components.indexOf(item)]=next;if(access)doc.compute_access[item.id]=nextAccess;changed();}));
  const row=element('div',undefined,'row');row.append(button('复制实例',()=>{checkpoint();const copy=clone(item);copy.id=freshId(item.type);delete copy.ports;doc.components.push(copy);appendMember(copy.id);if(copy.type==='compute')doc.compute_access[copy.id]=clone(doc.compute_access[item.id]||[]);selection={kind:'component',id:copy.id};changed();}),button('删除',()=>removeComponent(item.id),'danger'));box.append(row);
}
function removeComponent(id){
  const removed=new Set([id]);for(const c of doc.components)if(c.type==='interconnect'&&[c.src,c.dst].some(x=>x===id||x.startsWith(id+'.')||x.startsWith(id+':')))removed.add(c.id);
  if(!confirm(`删除 ${id} 及 ${removed.size-1} 条直接关联连线？`))return;
  checkpoint();doc.components=doc.components.filter(c=>!removed.has(c.id));
  for(const g of Object.values(groups()))g.members=g.members.filter(x=>!removed.has(x));
  for(const key of Object.keys(doc.compute_access)){if(key===id||key.startsWith(id+':'))delete doc.compute_access[key];else doc.compute_access[key]=doc.compute_access[key].filter(x=>x!==id&&!x.startsWith(id+'.')&&!x.startsWith(id+':'));}
  for(const [alias,target] of Object.entries(doc.port_aliases||{}))if(removed.has(target.split(':')[0]))delete doc.port_aliases[alias];
  for(const c of doc.components)for(const [key,port] of Object.entries(c.ports||{})){
    port.links=port.links.filter(link=>!removed.has(link));
    if(port.parameters?.units)for(const link of Object.keys(port.parameters.units))if(removed.has(link))delete port.parameters.units[link];
    if(!port.links.length)delete c.ports[key];
  }
  selection=null;changed();
}
function addComponent(type){
  if(type==='interconnect'&&endpoints().length<2){message('请先添加至少两个存储组件。');return;}
  checkpoint();const c={id:freshId(type),type,...clone(catalog[type].defaults)};
  if(['cache','buffer_cache'].includes(type)){
    delete c.hit_policy;delete c.miss_policy;
    Object.assign(c,{replacement_policy:'lru',write_policy:'write_evict',write_allocate_policy:'no_write_allocate'});
  }
  if(type==='interconnect')[c.src,c.dst]=endpoints().slice(0,2);
  doc.components.push(c);appendMember(c.id);if(type==='compute')doc.compute_access[c.id]=[];selection={kind:'component',id:c.id};changed();
}
function svg(tag,attrs,text){const e=document.createElementNS('http://www.w3.org/2000/svg',tag);for(const [k,v] of Object.entries(attrs))e.setAttribute(k,v);if(text!==undefined)e.textContent=text;return e;}
let drawVersion=0;
const elkCache=new Map(), manualScopes=new Set();
const layoutWorker=new Worker(new URL('./layout-worker.js',import.meta.url),{type:'module'});
let layoutRequest=0;
const pendingLayouts=new Map();
layoutWorker.onmessage=({data})=>{
  const pending=pendingLayouts.get(data.id);if(!pending)return;
  pendingLayouts.delete(data.id);
  data.error?pending.reject(Error(data.error)):pending.resolve(data.result);
};
layoutWorker.onerror=event=>{for(const pending of pendingLayouts.values())pending.reject(Error(event.message||'布局线程不可用'));pendingLayouts.clear();};
function requestLayout(input){return new Promise((resolve,reject)=>{const id=++layoutRequest;pendingLayouts.set(id,{resolve,reject});layoutWorker.postMessage({id,...input});});}
async function draw(){
  const version=++drawVersion;
  $('canvas').setAttribute('aria-busy','true');
  const cs=components(),own=owners();const visible=members().filter(id=>groups()[id]||cs.get(id)?.type!=='interconnect');
  const visibleSet=new Set(visible);
  function resolveReference(ref){
    const seen=new Set();
    while(doc.port_aliases?.[ref]&&!seen.has(ref)){seen.add(ref);ref=doc.port_aliases[ref];}
    return ref;
  }
  function endpointOwner(ref){
    ref=resolveReference(ref);
    let id=ref.split(':')[0];if(!cs.has(id)&&!groups()[id])id=id.replace(/\.(buffer|cache)$/,'');
    const ancestors=new Set();while(id&&!visibleSet.has(id)&&!ancestors.has(id)){ancestors.add(id);id=own[id];}
    return visibleSet.has(id)?id:null;
  }
  // Collapse only presentation: retain every underlying directed connection for inspection.
  const bundles=new Map();
  function collect(source,target,id,access=false){
    const a=endpointOwner(source),b=endpointOwner(target);if(!a||!b||a===b)return;
    const pair=[a,b].sort(),key=JSON.stringify([pair,access]);
    if(!bundles.has(key))bundles.set(key,{a:pair[0],b:pair[1],links:[],directions:new Set(),access});
    const entry=bundles.get(key);if(!entry.links.includes(id))entry.links.push(id);entry.directions.add(a===entry.a?'forward':'reverse');
  }
  for(const c of doc.components)if(c.type==='interconnect')collect(c.src,c.dst,c.id);
  const accessRecords=new Map();
  if($('showAccess').checked)for(const [unitRef,refs] of Object.entries(doc.compute_access)){
    const resolved=resolveReference(unitRef),unit=resolved.split(':')[0],port=resolved.split(':')[1];
    const read=port===undefined||port==='inputs',write=port===undefined||port==='outputs';
    for(const ref of refs){const id=JSON.stringify([unitRef,ref]);accessRecords.set(id,{unit,storage:ref,read,write});
      if(read)collect(ref,unit,id,true);if(write)collect(unit,ref,id,true);
    }
  }
  // Breadth-first layers follow actual connectivity, starting at memories or shared stores.
  const neighbors=new Map(visible.map(id=>[id,new Set()]));
  for(const b of bundles.values()){neighbors.get(b.a).add(b.b);neighbors.get(b.b).add(b.a);}
  const ranks=new Map(),queue=[];
  // Find shared-store routing origins separately from their display levels.
  // Effective miss-service paths may bypass a cache in the performance graph.
  const overview=visible.some(id=>groups()[id])&&!visible.some(id=>cs.get(id)?.type==='compute');
  let roots=visible.filter(id=>cs.get(id)?.type==='memory'||(overview&&['cache','buffer_cache'].includes(cs.get(id)?.type)));

  if(!roots.length){const stores=visible.filter(id=>['cache','buffer_cache','buffer','register'].includes(cs.get(id)?.type));
    if(visible.some(id=>cs.get(id)?.type==='compute')){
      // Start at upstream stores; accumulator/output stores must not become
      // additional roots. Compute access remains a separate, directed overlay.
      const outputs=new Set([...accessRecords.values()].filter(r=>r.write).map(r=>endpointOwner(r.storage)));
      const incoming=new Set();
      for(const c of doc.components)if(c.type==='interconnect'){
        const a=endpointOwner(c.src),b=endpointOwner(c.dst);
        if(a&&b&&a!==b&&!outputs.has(a))incoming.add(b);
      }
      roots=stores.filter(id=>!incoming.has(id)&&!outputs.has(id)&&cs.get(id)?.type!=='register');
    }
    if(!roots.length&&stores.length)roots=[stores.sort((a,b)=>neighbors.get(b).size-neighbors.get(a).size)[0]];}
  function walk(root,rank){ranks.set(root,rank);queue.push(root);while(queue.length){const a=queue.shift();for(const b of neighbors.get(a))if(!ranks.has(b)){ranks.set(b,ranks.get(a)+1);queue.push(b);}}}
  for(const id of roots){ranks.set(id,0);queue.push(id);}
  while(queue.length){const a=queue.shift();for(const b of neighbors.get(a))if(!ranks.has(b)){ranks.set(b,ranks.get(a)+1);queue.push(b);}}
  for(const id of visible)if(!ranks.has(id))walk(id,0);
  if(overview){
    const memories=visible.filter(id=>cs.get(id)?.type==='memory');
    const caches=visible.filter(id=>['cache','buffer_cache'].includes(cs.get(id)?.type));
    if(memories.length&&caches.length){
      for(const id of visible){
        if(memories.includes(id))ranks.set(id,0);
        else if(caches.includes(id))ranks.set(id,1);
        else ranks.set(id,Math.max(2,ranks.get(id)+1));
      }
    }
  }
  // Place a distinct result store after its compute unit. A shared register/UB
  // used for all operands remains beside its compute unit rather than creating
  // a fictitious additional stage.
  for(const unit of visible.filter(id=>cs.get(id)?.type==='compute')){
    const records=[...accessRecords.values()].filter(r=>endpointOwner(r.unit)===unit);
    const writes=new Set(records.filter(r=>r.write).map(r=>endpointOwner(r.storage)));
    const hasSeparateInput=records.some(r=>r.read&&!writes.has(endpointOwner(r.storage)));
    if(hasSeparateInput)for(const id of writes)if(id&&id!==unit)ranks.set(id,Math.max(ranks.get(id),ranks.get(unit)+1));
  }
  const layers=new Map();for(const id of visible){const rank=ranks.get(id);if(!layers.has(rank))layers.set(rank,[]);layers.get(rank).push(id);}
  const columns=Math.min(4,Math.max(1,...[...layers.values()].map(ids=>ids.length)));
  const layoutWidth=columns*230+80;
  const pos=positions[scope||'$root']??={};let layerY=35;
  const partitioned=ArchSearchLayout.partitions(doc,scope,inlineTemplates(),ARCHSEARCH_DATA.presentation?.inlineGroupOrder);
  for(const [id,p] of Object.entries(partitioned.positions))pos[id]??=p;
  for(const [rank,ids] of [...layers].sort((a,b)=>a[0]-b[0])){
    ids.sort((a,b)=>a.localeCompare(b,undefined,{numeric:true}));
    ids.forEach((id,i)=>{const row=Math.floor(i/columns),rowSize=Math.min(columns,ids.length-row*columns);pos[id]??={x:(layoutWidth-rowSize*230)/2+25+(i%columns)*230,y:layerY+row*145};});
    layerY+=Math.ceil(ids.length/columns)*145+25;
  }
  let computed;
  const scopeKey=scope||'$root';
  const layoutKey=JSON.stringify([doc,scope,$('showAccess').checked]);
  try{
    const fixed=manualScopes.has(scopeKey)||partitioned.regions.length>0||visible.length>16;
    const key=layoutKey+(fixed?JSON.stringify(visible.map(id=>pos[id])):'');
    if(!elkCache.has(key)){
      if(elkCache.size>20)elkCache.clear();
      const seed=structuredClone(pos),list=[...bundles.values()];
      elkCache.set(key,requestLayout({fixed,visible,bundles:list,positions:seed}));
    }
    computed=await elkCache.get(key);
    if(version!==drawVersion)return;
    Object.assign(pos,computed.positions);
    $('layoutStatus').textContent=(manualScopes.has(scopeKey)?'手动位置':fixed?'约束布局':'ELK 布局')+' · libavoid 避障布线';
    if(draftWritesAllowed)saveDraft();
  }catch(error){
    elkCache.clear();
    if(version!==drawVersion)return;
    $('layoutStatus').textContent='布线失败 · 临时布局';
    message('自动布线失败：'+error.message+'。可点击自动排版重试。');
  }
  $('edges').replaceChildren();$('nodes').replaceChildren();
  const width=Math.max(computed?.width||0,650,layoutWidth,partitioned.regions.length?partitioned.width:0,...visible.map(id=>pos[id].x+230)),height=Math.max(computed?.height||0,460,...visible.map(id=>pos[id].y+120));
  const routePoints=computed?.routes.flatMap(r=>r.points)||[];
  const minX=Math.min(0,...routePoints.map(p=>p[0]-20)),minY=Math.min(0,...routePoints.map(p=>p[1]-20));
  const maxX=Math.max(width,...routePoints.map(p=>p[0]+20)),maxY=Math.max(height,...routePoints.map(p=>p[1]+20));
  $('canvas').setAttribute('viewBox',`${minX} ${minY} ${maxX-minX} ${maxY-minY}`);
  $('canvas').style.aspectRatio=`${maxX-minX} / ${maxY-minY}`;
  for(const region of partitioned.regions){
    const ps=region.members.map(id=>pos[id]);
    const x=Math.min(...ps.map(p=>p.x))-18,y=Math.min(...ps.map(p=>p.y))-38;
    const w=Math.max(...ps.map(p=>p.x+180))-x+18,h=Math.max(...ps.map(p=>p.y+86))-y+20;
    $('edges').append(svg('rect',{x,y,width:w,height:h,rx:12,class:'component-region',fill:'#edf3fa','fill-opacity':.55,stroke:'#b5c6d9','stroke-dasharray':'5 4','pointer-events':'none'}),svg('text',{x:x+14,y:y+23,class:'region-label',fill:'#536e88','font-size':13,'font-weight':600,'pointer-events':'none'},region.label));
  }
  let routeIndex=0;
  for(const bundle of bundles.values()){
    const {a,b,links,directions,access}=bundle;
    const routeInfo=computed?.routes[routeIndex++]||ArchSearchLayout.route(a,b,pos,visible,roots,width);
    const {route,label,forward}=routeInfo;
    const path=svg('path',{d:route,class:'edge'+(access?' access':'')});
    // Arrow direction follows actual src/dst, independent of layout direction.
    if(directions.has(forward?'forward':'reverse'))path.setAttribute('marker-end','url(#arrow)');
    if(directions.has(forward?'reverse':'forward'))path.setAttribute('marker-start','url(#arrow)');
    const rootIndex=roots.indexOf(routeInfo.source);
    if(rootIndex>=0&&roots.length>1)path.style.stroke=['#4389a9','#ba8640','#7e72b3','#459b81'][rootIndex%4];
    path.append(svg('title',{},access?'计算访问（点击查看读写关系）':links.join('\n')));
    const open=()=>{if(access){selection={kind:'access',id:`${a} ↔ ${b}`,records:links.map(id=>accessRecords.get(id))};render();revealInspector();}else if(links.length===1)pick('component',links[0]);else{selection={kind:'bundle',id:`${a} ↔ ${b}`,links};render();revealInspector();}};
    const hit=svg('path',{d:route,fill:'none',stroke:'transparent','stroke-width':14,'pointer-events':'stroke',class:'edge-hit'});
    const focus=()=>{path.classList.add('highlight');for(const node of $('nodes').children)node.classList.toggle('dimmed',![a,b].includes(node.dataset.id));};
    const blur=()=>{path.classList.remove('highlight');for(const node of $('nodes').children)node.classList.remove('dimmed');};
    hit.onpointerenter=focus;hit.onpointerleave=blur;path.onpointerenter=focus;path.onpointerleave=blur;
    // A background stroke makes crossings read as crossings, not junctions.
    const halo=svg('path',{d:route,class:'edge-halo','pointer-events':'none'});
    hit.onclick=open;path.onclick=open;$('edges').append(halo,hit,path);
    if(links.length>1){const badge=svg('text',{x:label.x,y:label.y,class:'edge-count','text-anchor':'middle'},`×${links.length}`);badge.onclick=open;badge.append(svg('title',{},'点击选择具体连接'));$('edges').append(badge);}
  }
  for(const id of visible){const g=groups()[id],c=cs.get(id),type=g?'group':c.type,p=pos[id];const e=svg('g',{class:'node'+(selection?.id===id?' selected':''),transform:`translate(${p.x},${p.y})`,'data-id':id});e.append(svg('rect',{width:180,height:86,rx:11}),svg('rect',{x:12,y:14,width:7,height:17,rx:3,style:`fill:${colors[type]};stroke:none`}),svg('text',{x:27,y:28,class:'label'},id.length>21?id.slice(-21):id),svg('text',{x:15,y:57,class:'sub'},g?`${g.template} · ${g.members.length} 个成员`:labels[type]));e.append(svg('title',{},id));
    e.onpointerdown=event=>{if(event.button!==0)return;const pt=canvasPoint(event);dragging={id,node:e,start:pt,origin:{...p},saved:false};e.setPointerCapture(event.pointerId);};
    e.onpointermove=event=>{if(!dragging||dragging.node!==e)return;const pt=canvasPoint(event);if(Math.hypot(pt.x-dragging.start.x,pt.y-dragging.start.y)>3){if(!dragging.saved){checkpoint();dragging.saved=true;}p.x=Math.max(10,dragging.origin.x+pt.x-dragging.start.x);p.y=Math.max(10,dragging.origin.y+pt.y-dragging.start.y);e.setAttribute('transform',`translate(${p.x},${p.y})`);}};
    e.onpointerup=()=>{const moved=dragging?.saved;dragging=null;if(moved){manualScopes.add(scopeKey);render();saveDraft();}else{const now=performance.now();if(g&&lastClick.id===id&&now-lastClick.time<400){lastClick={id:null,time:0};setScope(id);}else{lastClick={id,time:now};pick(g?'group':'component',id);}}};e.ondblclick=()=>{if(g)setScope(id);};$('nodes').append(e);
  }
  $('empty').hidden=!!visible.length;
  $('canvas').setAttribute('aria-busy','false');
}
function canvasPoint(event){return new DOMPoint(event.clientX,event.clientY).matrixTransform($('canvas').getScreenCTM().inverse());}
function render(){
  if(scope&&!groups()[scope])scope=null;scope=displayScope(scope);
  $('scopeTitle').textContent=scope||doc.id+' / 芯片总览';$('stats').textContent=`${doc.components.length} 组件 · ${Object.keys(groups()).length} 组 · ${portList().length} 带宽端口`;
  $('undo').disabled=!history.length;$('redo').disabled=!future.length;$('up').disabled=!scope;
  const tree=$('tree');tree.replaceChildren(button('◈ 芯片总览',()=>setScope(null),'tree-item'));
  const query=$('search').value.toLowerCase();const list=query?[...doc.components.map(c=>c.id),...Object.keys(groups())].filter(id=>id.toLowerCase().includes(query)):members();
  const linkList=element('details');linkList.append(element('summary','存储连线（展开编辑）'));
  for(const id of list){const g=groups()[id];(components().get(id)?.type==='interconnect'?linkList:tree).append(button((g?'▸ ':'· ')+id,()=>{if(query)scope=displayScope(owners()[id]);pick(g?'group':'component',id);},'tree-item'+(selection?.id===id?' selected':'')));}
  if(linkList.children.length>1){if(query)linkList.open=true;tree.append(linkList);}
  $('bandwidthPorts').replaceChildren(...portList().map(({owner,key,port})=>portButton(owner,key,port)));
  $('showAccess').checked=accessVisibility.get(scope||'$root')??members().some(id=>components().get(id)?.type==='compute');
  draw();renderInspector();
}
async function loadDocument(raw,layout={},persist=true){const next=check(raw),nextLayout=ArchSearchChecks.layout(layout);if(doc)checkpoint();doc=next;positions=nextLayout;draftWritesAllowed=persist;elkCache.clear();manualScopes.clear();for(const key of Object.keys(nextLayout))manualScopes.add(key);accessVisibility.clear();scope=null;selection=null;render();if(persist)saveDraft();message('浏览器基础检查通过。此检查不替代本地 Python 的完整架构校验。',true);}
function download(name,value){const a=element('a');a.href=URL.createObjectURL(new Blob([JSON.stringify(value,null,2)],{type:'application/json'}));a.download=name;a.click();setTimeout(()=>URL.revokeObjectURL(a.href),1000);}
function wire(id,fn){$(id).onclick=()=>Promise.resolve().then(fn).catch(e=>message(e.message));}
wire('load',async()=>{if(doc&&!confirm('打开示例会替换当前画布，可通过撤销恢复。继续？'))return;await loadDocument(ARCHSEARCH_DATA.presets[$('preset').value]);});
wire('new',()=>loadDocument({schema:'archsearch.architecture.v1',id:'new_architecture',components:[{id:'memory0',type:'memory',...clone(catalog.memory.defaults)}],compute_access:{}}));
wire('undo',()=>{if(history.length){future.push(snapshot());restore(history.pop());}});wire('redo',()=>{if(future.length){history.push(snapshot());restore(future.pop());}});
wire('validate',()=>{check(doc);message('组件、连接和层级基础检查通过。策略完整语义请在本地 Python 中校验。',true);});
function exportArchitecture(){const checked=check(doc);download('architecture.json',checked);message('已下载 architecture.json。请在本地运行：\npython -m archsearch generate --architecture architecture.json --output architecture_instances/my_design\n生成器会执行完整校验；随后可用 simulators/run.py 运行负载。',true);}
wire('generate',exportArchitecture);
wire('draftDownload',()=>{const saved=localStorage.getItem(draftKey);if(!saved)throw Error('此浏览器没有已保存的草稿。');download('archsearch-draft.json',JSON.parse(saved));});
wire('export',()=>download(doc.id+'-project.json',{schema:'archsearch.editor.v1',architecture:doc,layout:positions}));wire('dsl',exportArchitecture);
wire('import',()=>$('file').click());$('file').onchange=async()=>{try{const file=$('file').files[0];if(!file)return;if(file.size>8*1024*1024)throw Error('导入文件不能超过 8 MiB');const raw=JSON.parse(await file.text());await loadDocument(raw.schema==='archsearch.editor.v1'?raw.architecture:raw,raw.schema==='archsearch.editor.v1'?raw.layout:{});}catch(e){message(e.message);}finally{$('file').value='';}};
wire('applyRaw',()=>loadDocument(JSON.parse($('raw').value),positions));
wire('up',()=>setScope(groups()[scope]?.parent||null));wire('layout',()=>{checkpoint();delete positions[scope||'$root'];manualScopes.delete(scope||'$root');elkCache.clear();render();saveDraft();});
wire('group',()=>{checkpoint();const id=freshId('group');doc.groups??={};doc.groups[id]={template:'Group',parent:scope,members:[]};appendMember(id);selection={kind:'group',id};changed();});
$('search').oninput=()=>render();
$('showAccess').onchange=()=>{accessVisibility.set(scope||'$root',$('showAccess').checked);draw();};
wire('closeInspector',()=>document.body.classList.remove('inspector-open'));
wire('focus',()=>{document.body.classList.remove('inspector-open');const focused=document.body.classList.toggle('canvas-focus');$('focus').textContent=focused?'显示编辑面板':'专注画布';});
window.addEventListener('keydown',event=>{if(['INPUT','TEXTAREA','SELECT'].includes(document.activeElement.tagName))return;if((event.ctrlKey||event.metaKey)&&event.key==='z'){event.preventDefault();$(event.shiftKey?'redo':'undo').click();}});
(async()=>{try{catalog=ARCHSEARCH_DATA.catalog;for(const type of Object.keys(catalog)){const b=button(labels[type],()=>addComponent(type),'library-item');const swatch=element('span',undefined,'swatch');swatch.style.background=colors[type];b.prepend(swatch);$('library').append(b);}let saved;try{saved=localStorage.getItem(draftKey);}catch(e){$('draftStatus').textContent='浏览器存储不可用，请下载项目保存';}if(saved){try{const draft=JSON.parse(saved);await loadDocument(draft.architecture,draft.layout,false);$('draftStatus').textContent='已恢复此浏览器的草稿';return;}catch(e){await loadDocument(ARCHSEARCH_DATA.presets.ppu15,{},false);message('草稿未能加载：'+e.message+'。原草稿尚未覆盖，可点击“下载已有草稿”备份。');return;}}await loadDocument(ARCHSEARCH_DATA.presets.ppu15,{},false);}catch(e){message(e.message);}})();
