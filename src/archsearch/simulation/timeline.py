"""Self-contained, offline HTML resource timeline from actual simulator events."""

import json
from pathlib import Path

from archsearch.validation import number, require


def timeline_html(result):
    require(result.get("trace_retained") is not False, "timeline requires retain_trace=True")
    require(isinstance(result.get("trace"), list), "timeline requires an event trace")
    number(result["seconds"], "simulation seconds", zero=True)
    for event in result["trace"]:
        start = number(event["start"], "event start", zero=True)
        end = number(event["end"], "event end", zero=True)
        require(end >= start, "event end precedes start")
    # Escape HTML delimiters in the embedded JSON, including untrusted task names.
    payload = (
        json.dumps(result, ensure_ascii=True, allow_nan=False)
        .replace("&", "\\u0026")
        .replace("<", "\\u003c")
        .replace(">", "\\u003e")
    )
    return TEMPLATE.replace("__TRACE_PAYLOAD__", payload)


def write_timeline(result, path):
    document = timeline_html(result)
    destination = Path(path)
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_text(document, encoding="utf-8")
    return destination


TEMPLATE = r"""<!doctype html>
<html lang="zh-CN"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>ArchSearch 仿真流水图</title>
<style>
*{box-sizing:border-box}body{margin:0;font:14px system-ui,"Microsoft YaHei",sans-serif;color:#253c52;background:#f3f6fa}header{background:#11263c;color:white;padding:24px 30px}h1{font-size:22px;margin:0 0 10px}.summary{color:#c4d4e4}nav{display:flex;gap:18px;flex-wrap:wrap;padding:16px 24px;background:white;border-bottom:1px solid #dde4ed;align-items:center}input,select,button{font:inherit;padding:6px;border:1px solid #ccd8e3;border-radius:5px;background:white}main{display:grid;grid-template-columns:minmax(0,1fr) 300px;gap:16px;padding:20px}.chart{overflow:auto;background:white;border:1px solid #dbe4ed;border-radius:8px;max-height:75vh}svg{display:block}.detail{background:white;padding:16px;border-radius:8px;overflow-wrap:anywhere;max-height:75vh;overflow:auto}.detail h2{font-size:16px}.detail pre{font:12px/1.7 Consolas,monospace;white-space:pre-wrap}footer{padding:0 24px 24px;color:#667d92;line-height:1.8}.legend span{display:inline-block;margin-right:18px}.bar{cursor:pointer;stroke:white;stroke-width:1}.bar:hover{stroke:#162d45;stroke-width:2}.selected{stroke:#182b42;stroke-width:3}.dim{opacity:.18}.dep{stroke:#e89a23;stroke-width:3}.detail button{display:block;margin:5px 0;text-align:left;width:100%}.zero{cursor:pointer}.muted{fill:#73889a;font-size:11px}@media(max-width:900px){main{grid-template-columns:1fr}.detail{max-height:none}}
</style>
<header><h1>ArchSearch · 仿真流水图</h1><div class="summary" id="summary"></div></header>
<nav><label>缩放 <select id="zoom"><option value="1">1×</option><option value="2">2×</option><option value="4">4×</option><option value="8">8×</option></select></label><label>搜索 <input id="filter" placeholder="资源 / 任务 / 操作"></label><label><input id="control" type="checkbox"> 显示提交事件（调试）</label><button id="expand">展开全部实例</button><button id="collapse">折叠全部</button><button id="reset">清除选择</button><span id="counts"></span></nav>
<main><div class="chart" id="chart"><svg id="plot" aria-label="仿真资源流水图"></svg></div><aside class="detail"><h2 id="selection">点击事件查看详情</h2><pre id="detail">横轴为仿真时间，纵轴按 load / store / compute / barrier 分组。点击分类名称展开资源实例。悬停查看起止时间，点击查看任务、工作量与完成依赖。</pre><div id="dependencies"></div></aside></main>
<footer><div class="legend"><span style="color:#6475d7">■ 计算</span><span style="color:#2b9f91">■ load</span><span style="color:#dc9947">■ store</span><span style="color:#aa80b5">◆ barrier</span></div>
分类汇总行每个事件只出现一次；点击分类名称展开对应资源实例。load/store 按搬运任务的读/写语义分类，不按组件名称猜测。barrier 对应 wait 任务，按 stream 展开；当前模型只记录其完成标记，不将其画成占用硬件的等待区间。同一事件占用多个资源时会显示在多行，不能将这些行的时长相加。重叠事件分子行显示；占用时间不等同于带宽利用率。零时长事件为时间标记。依赖面板显示任务的完成依赖，资源竞争等待不额外伪造为 DAG 边。所有数据与脚本均嵌入本文件，可离线打开。</footer>
<script id="trace-data" type="application/json">__TRACE_PAYLOAD__</script>
<script>
'use strict';
const result=JSON.parse(document.getElementById('trace-data').textContent),tasks=result.tasks||{},$=id=>document.getElementById(id);
const expanded=new Set();
let selected=null;const ns='http://www.w3.org/2000/svg';
const maxTime=result.trace.reduce((maximum,e)=>Math.max(maximum,e.end),result.seconds),unit=maxTime<1e-6?'ns':maxTime<1e-3?'µs':'ms',scale=unit==='ns'?1e9:unit==='µs'?1e6:1e3;
const fmt=t=>(t*scale).toLocaleString(undefined,{maximumFractionDigits:4})+' '+unit;
function svg(tag,attrs,text){const e=document.createElementNS(ns,tag);for(const [k,v] of Object.entries(attrs))e.setAttribute(k,v);if(text!==undefined)e.textContent=text;return e;}
function taskLabel(key){const t=tasks[key];return t?.operation||t?.route||t?.kind||key;}
function show(event){selected=event.task;const t=tasks[selected]||{};$('selection').textContent=event.id;
$('detail').textContent=[`任务：${selected}`,`类型 / 操作：${taskLabel(selected)}`,t.dispatch_unit?`实际派发 CU：${t.dispatch_unit}`:'',t.dispatch_group?`派发 Task：${t.dispatch_group}`:'',t.dispatch_dependencies?.length?`跨 Task 依赖：${t.dispatch_dependencies.join(', ')}`:'',`资源：${(event.resources||[]).join(', ')||'无（提交 / 同步）'}`,`开始：${fmt(event.start)}`,`结束：${fmt(event.end)}`,`持续：${fmt(event.end-event.start)}`,t.stream?`Stream：${t.stream}`:'',t.bytes!==undefined?`搬运：${t.bytes} B`:'',t.work!==undefined?`工作量：${t.work} ${t.work_unit}`:'',t.mode?`搬运模式：${t.mode}`:'',t.submit_after?`提交顺序前驱：${t.submit_after}`:'',...((t.source_context||[]).map(c=>`${c.kind} ${c.name}：${c.indices.join(', ')}`))].filter(Boolean).join('\n');
const deps=$('dependencies');deps.replaceChildren();const label=document.createElement('p');label.textContent=tasks[selected]?'完成依赖（橙色高亮）：':'旧 trace 未包含任务依赖元数据。';deps.append(label);
for(const key of t.completion_dependencies||[]){const b=document.createElement('button');b.textContent=key+' · '+taskLabel(key);b.onclick=()=>{const e=result.trace.find(x=>x.task===key&&x.end>x.start)||result.trace.find(x=>x.task===key);if(e)show(e);};deps.append(b);}draw();}
const categoryOrder=['load','store','compute','barrier','other'];
const categoryColors={load:'#2b9f91',store:'#dc9947',compute:'#6475d7',barrier:'#aa80b5',other:'#8396a7'};
function categoryOf(event){const t=tasks[event.task]||{};
if(event.cache_action==='writeback')return 'store';
if(event.cache_action==='fetch_on_write')return 'load';
if(t.kind==='wait')return 'barrier';if(t.kind==='compute')return 'compute';
if(t.kind==='transfer')return t.access==='read'?'load':t.access==='write'?'store':'other';
if((event.resources||[]).some(r=>r.startsWith('compute:')))return 'compute';return 'other';}
function timelineGroups(trace,search,control){const groups=new Map(categoryOrder.map(key=>[key,{events:[],instances:new Map()}]));
for(const e of trace){const t=tasks[e.task]||{},category=categoryOf(e);
if(!e.resources?.length&&category!=='barrier'&&!control)continue;
const resources=e.resources?.length?e.resources:[category==='barrier'?`stream: ${t.stream||'unknown'}`:`提交 / ${t.stream||'unknown'}`];
if(search&&!`${category} ${resources.join(' ')} ${e.task} ${e.id} ${taskLabel(e.task)}`.toLowerCase().includes(search))continue;
const group=groups.get(category);group.events.push(e);
for(const resource of resources){if(!group.instances.has(resource))group.instances.set(resource,[]);group.instances.get(resource).push(e);}}
return groups;}
function draw(){const plot=$('plot');plot.replaceChildren();const search=$('filter').value.toLowerCase(),control=$('control').checked;
const groups=timelineGroups(result.trace,search,control);
const left=235,width=Math.max(900,$('chart').clientWidth)*Number($('zoom').value),span=width-left-30,duration=maxTime||1;
let y=55;const rows=[];
function row(name,events,category,header=false,instanceCount=0){const ends=[],entries=[];
for(const event of [...events].sort((a,b)=>a.start-b.start||a.end-b.end)){let lane=ends.findIndex(end=>end<=event.start);if(lane<0)lane=ends.length;ends[lane]=event.end;entries.push({event,lane});}
const height=Math.max(1,ends.length)*30+22;rows.push({name,entries,y,height,category,header,instanceCount});y+=height;}
for(const [category,group] of groups){if(category==='other'&&!group.events.length)continue;
row(category,group.events,category,true,group.instances.size);
if(expanded.has(category))for(const [instance,events] of [...group.instances].sort((a,b)=>a[0].localeCompare(b[0])))row(instance,events,category);}
plot.setAttribute('width',width);plot.setAttribute('height',Math.max(180,y+24));
for(let i=0;i<=10;i++){const x=left+span*i/10;plot.append(svg('line',{x1:x,x2:x,y1:36,y2:y,stroke:'#e3eaf1'}),svg('text',{x,y:23,'text-anchor':'middle',class:'muted'},fmt(maxTime*i/10)));}
const deps=new Set(tasks[selected]?.completion_dependencies||[]);
for(const row of rows){const background=svg('rect',{x:0,y:row.y-7,width:left-10,height:row.height,fill:row.header?'#eaf0f7':'#f8fafc'});
const label=row.header?`${expanded.has(row.category)?'▾':'▸'} ${row.name} (${row.instanceCount})`:'  '+row.name;
const text=svg('text',{x:12,y:row.y+16,'font-size':row.header?14:12,'font-weight':row.header?600:400,fill:'#304b65'},label.length>31?label.slice(0,28)+'…':label);
text.append(svg('title',{},row.header?'点击展开 / 折叠对应实例':row.name));plot.append(background,text);
if(row.header){for(const el of [background,text]){el.setAttribute('role','button');el.setAttribute('tabindex','0');el.setAttribute('aria-label',`切换 ${row.category} 实例`);el.setAttribute('aria-expanded',expanded.has(row.category));el.style.cursor='pointer';el.onclick=()=>{if(expanded.has(row.category))expanded.delete(row.category);else expanded.add(row.category);draw();};el.onkeydown=e=>{if(e.key==='Enter'||e.key===' '){e.preventDefault();el.onclick();}};}}
if(!row.entries.length)plot.append(svg('text',{x:left+8,y:row.y+15,class:'muted'},'无事件'));
for(const {event:e,lane} of row.entries){const x=left+span*e.start/duration,w=span*(e.end-e.start)/duration,ey=row.y+lane*30;const color=categoryColors[row.category];let shape;
const cls='bar'+(selected?(e.task===selected?' selected':deps.has(e.task)?' dep':' dim'):'');
if(e.end===e.start)shape=svg('path',{d:`M${x},${ey} l5,10 l-5,10 l-5,-10 Z`,fill:color,class:cls});else shape=svg('rect',{x,y:ey,width:Math.max(.6,w),height:21,rx:3,fill:color,class:cls});
shape.append(svg('title',{},`${e.id} · ${taskLabel(e.task)}\n${row.name}\n${fmt(e.start)} → ${fmt(e.end)} (${fmt(e.end-e.start)})`));shape.onclick=()=>show(e);plot.append(shape);if(w>38)plot.append(svg('text',{x:x+5,y:ey+14,fill:'white','font-size':10,'pointer-events':'none'},e.task));}}
if(!rows.length)plot.append(svg('text',{x:30,y:80,fill:'#768a9d'},'没有匹配的事件；可开启提交 / 同步事件。'));
$('counts').textContent=`4 类操作 · ${rows.filter(r=>!r.header).length} 条展开实例行 · ${result.trace.length} 个原始事件`;}
$('summary').textContent=`${result.architecture||''} / ${result.workload||''}　总时间 ${fmt(result.seconds)}`;
for(const id of ['zoom','filter','control'])$(id).addEventListener('input',draw);
$('expand').onclick=()=>{categoryOrder.forEach(key=>expanded.add(key));draw();};
$('collapse').onclick=()=>{expanded.clear();draw();};
$('reset').onclick=()=>{selected=null;$('selection').textContent='点击事件查看详情';$('detail').textContent='';$('dependencies').replaceChildren();draw();};
window.addEventListener('resize',draw);draw();
</script></html>"""
