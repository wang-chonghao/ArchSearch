const {test}=require('node:test');const assert=require('node:assert/strict');const fs=require('node:fs');const vm=require('node:vm');const path=require('node:path');
const root=path.resolve(__dirname,'../..');const context=vm.createContext({structuredClone});context.window=context;for(const file of ['data.js','checks.js'])vm.runInContext(fs.readFileSync(path.join(root,'frontend',file),'utf8'),context);
const {catalog,presets}=context.ARCHSEARCH_DATA;const check=d=>context.ArchSearchChecks.validate(d,catalog);
test('both generated presets pass browser checks without mutation',()=>{for(const d of Object.values(presets)){const before=JSON.stringify(d);check(d);assert.equal(JSON.stringify(d),before);}});
test('invalid references and values are rejected',()=>{for(const mutate of [d=>d.components.push(structuredClone(d.components[0])),d=>d.components.find(x=>x.type==='interconnect').dst='missing',d=>d.components.find(x=>x.type==='memory').capacity_bytes=-1,d=>d.port_aliases={'x':'y','y':'x'},d=>d.groups={'g':{parent:'g',members:['g']}},d=>d.compute_access={'missing':[]},d=>d.components.find(x=>x.type==='compute').operations={'bad':{rate:Infinity,unit:'FLOP/s'}}]){const d=structuredClone(presets.synthetic);mutate(d);assert.throws(()=>check(d));}});
test('template imports are explicitly redirected to local generation',()=>assert.throws(()=>check({schema:'archsearch.archdsl.v1'}),/本地/));
test('layout validation rejects invalid coordinates and prototype keys',()=>{assert.throws(()=>context.ArchSearchChecks.layout({root:{x:{x:Infinity,y:0}}}));assert.throws(()=>context.ArchSearchChecks.layout(JSON.parse('{"__proto__":{}}')));});
test('static editor uses relative scripts and no backend fetch',()=>{const html=fs.readFileSync(path.join(root,'frontend/index.html'),'utf8');const js=fs.readFileSync(path.join(root,'frontend/app.js'),'utf8');assert(!/\bfetch\s*\(|\/api\//.test(js));assert(!/(src|href)="\//.test(html));for(const file of ['data.js','checks.js','app.js','style.css'])assert(html.includes('./'+file));assert(js.includes('localStorage.setItem'));});

vm.runInContext(fs.readFileSync(path.join(root,'frontend/layout.js'),'utf8'),context);
test('same-row routing uses side ports and retains semantic direction',()=>{
  const pos={a:{x:50,y:35},b:{x:280,y:35}};
  const route=context.ArchSearchLayout.route('b','a',pos,Object.keys(pos),[],650);
  assert.equal(route.forward,false);
  assert.deepEqual(Array.from(route.points[0]),[230,78]);
  assert.deepEqual(Array.from(route.points.at(-1)),[280,78]);
});
test('shared stores use distinct rails and do not cross intervening cards',()=>{
  const pos={gm:{x:295,y:35},l2:{x:525,y:35}};
  for(let i=0;i<32;i++)pos['cluster'+i]={x:65+(i%4)*230,y:205+Math.floor(i/4)*145};
  const intersect=(a,b,r)=>a[0]===b[0]?a[0]>r.x&&a[0]<r.x+180&&Math.max(a[1],b[1])>r.y&&Math.min(a[1],b[1])<r.y+86:a[1]>r.y&&a[1]<r.y+86&&Math.max(a[0],b[0])>r.x&&Math.min(a[0],b[0])<r.x+180;
  for(const source of ['gm','l2'])for(let i=0;i<32;i++){
    const target='cluster'+i,route=context.ArchSearchLayout.route(source,target,pos,Object.keys(pos),['gm','l2'],1000);

    for(let j=1;j<route.points.length;j++)for(const [id,r] of Object.entries(pos)){
      if(id!==source&&id!==target)assert(!intersect(route.points[j-1],route.points[j],r),`${source}->${target} crosses ${id}`);
    }
  }
});

test('nearby shared stores take a short route instead of perimeter rails',()=>{
  const pos={gm:{x:295,y:35},l2:{x:295,y:205}};
  const r=context.ArchSearchLayout.route('gm','l2',pos,Object.keys(pos),['gm','l2'],1000);
  assert(r.points.every(p=>p[0]===385));
  const length=r.points.slice(1).reduce((sum,p,i)=>sum+Math.abs(p[0]-r.points[i][0])+Math.abs(p[1]-r.points[i][1]),0);
  assert.equal(length,84);
});
test('NPU core expands 1C2V components without changing model groups',()=>{
  const d=presets.npu950dt_9582,before=JSON.stringify(d),inline=context.ARCHSEARCH_DATA.presentation.inlineGroupTemplates;
  const ids=Array.from(context.ArchSearchLayout.members(d,'core0',inline));
  for(const id of ['aic.L1','aic.L0A','aic.L0B','aic.L0C','aic.cube','aiv0.UB','aiv0.valu','aiv1.UB','aiv1.valu'])assert(ids.includes('core0.'+id));
  assert(!ids.some(id=>d.groups[id]));
  assert(ids.includes('core0.fixpipe0'));
  assert(ids.includes('core0.aic.L1_to_L0A'));
  assert.equal(context.ArchSearchLayout.scopeFor(d,'core0.aiv0',inline),'core0');
  assert.equal(JSON.stringify(d),before);
});
test('PPU CE and CU remain explicit navigation levels',()=>{
  const d=presets.ppu15,inline=context.ARCHSEARCH_DATA.presentation.inlineGroupTemplates;
  for(const [id,g] of Object.entries(d.groups))if(['CE','CU'].includes(g.template)){
    assert.equal(context.ArchSearchLayout.scopeFor(d,id,inline),id);
    assert.deepEqual(Array.from(context.ArchSearchLayout.members(d,id,inline)),Array.from(g.members));
  }
});
test('inline peer stores align while AIC flow stays inside its partition',()=>{
  const d=presets.npu950dt_9582,before=JSON.stringify(d),inline=context.ARCHSEARCH_DATA.presentation.inlineGroupTemplates;
  const layout=context.ArchSearchLayout.partitions(d,'core0',inline),p=layout.positions;
  assert.equal(layout.regions.length,3);
  assert.equal(p['core0.aic.L1'].y,p['core0.aiv0.UB'].y);
  assert.equal(p['core0.aic.L1'].y,p['core0.aiv1.UB'].y);
  assert(p['core0.aic.L1'].y<p['core0.aic.L0A'].y);
  assert(p['core0.aic.L0A'].y<p['core0.aic.cube'].y);
  assert(p['core0.aic.cube'].y<p['core0.aic.L0C'].y);
  assert(p['core0.aiv0.UB'].y<p['core0.aiv0.valu'].y);
  for(let i=1;i<layout.regions.length;i++)assert(layout.regions[i].x>layout.regions[i-1].x+layout.regions[i-1].width);
  assert.equal(JSON.stringify(d),before);
  assert.equal(context.ArchSearchLayout.partitions(presets.ppu15,'ce0.cu0',inline).regions.length,0);
});

test('NPU partitions place AIC between AIV peers without changing connections',()=>{
  const d=presets.npu950dt_9582,before=JSON.stringify(d),presentation=context.ARCHSEARCH_DATA.presentation;
  const layout=context.ArchSearchLayout.partitions(d,'core0',presentation.inlineGroupTemplates,presentation.inlineGroupOrder);
  assert.deepEqual(Array.from(layout.regions,r=>r.id),['core0.aiv0','core0.aic','core0.aiv1']);
  const p=layout.positions;
  assert(p['core0.aiv0.UB'].x<p['core0.aic.L1'].x);
  assert(p['core0.aic.L1'].x<p['core0.aiv1.UB'].x);
  assert.equal(p['core0.aiv0.UB'].y,p['core0.aic.L1'].y);
  assert.equal(p['core0.aiv1.UB'].y,p['core0.aic.L1'].y);
  assert.equal(JSON.stringify(d),before);
});

test('L0C transfers terminate on UB side ports in separate left and right corridors',()=>{
  const d=presets.npu950dt_9582,view=context.ARCHSEARCH_DATA.presentation;
  const p=context.ArchSearchLayout.partitions(d,'core0',view.inlineGroupTemplates,view.inlineGroupOrder).positions;
  const c=p['core0.aic.L0C'];
  for(const [id,left] of [['core0.aiv0.UB',true],['core0.aiv1.UB',false]]){
    const ub=p[id],r=context.ArchSearchLayout.route('core0.aic.L0C',id,p,Object.keys(p),[],1225);
    assert.equal(r.forward,false);
    assert.deepEqual(Array.from(r.points[0]),[ub.x+(left?180:0),ub.y+63]);
    assert.deepEqual(Array.from(r.points.at(-1)),[c.x+(left?0:180),c.y+63]);
    const lane=r.points[1][0];
    assert(left?lane>ub.x+180&&lane<c.x:lane<ub.x&&lane>c.x+180);
    assert.equal(r.points.length,4);
    for(let j=1;j<r.points.length;j++)for(const [other,box] of Object.entries(p)){
      if(other===id||other==='core0.aic.L0C')continue;
      const a=r.points[j-1],b=r.points[j];
      const hit=a[0]===b[0]?a[0]>box.x&&a[0]<box.x+180&&Math.max(a[1],b[1])>box.y&&Math.min(a[1],b[1])<box.y+86:a[1]>box.y&&a[1]<box.y+86&&Math.max(a[0],b[0])>box.x&&Math.min(a[0],b[0])<box.x+180;
      assert(!hit,other);
    }
  }
});

test('storage bandwidth ports validate membership and a single allocation policy',()=>{
 const d=structuredClone(presets.synthetic);
 const link=d.components.find(c=>c.type==='interconnect');
 const store=d.components.find(c=>c.id===link.src||c.id+':data'===link.src);
 assert(store);
 store.ports={peers:{bandwidth:1e9,policy:'dynamic',links:[link.id]}};
 const before=JSON.stringify(d);check(d);assert.equal(JSON.stringify(d),before);
 for(const change of [p=>p.bandwidth=0,p=>p.policy='invalid',p=>p.links=['missing'],p=>p.links=[link.id,link.id],p=>p.parameters={kind:'static'},p=>p.parameters={units:{}}]){
  const bad=structuredClone(d);change(bad.components.find(c=>c.id===store.id).ports.peers);assert.throws(()=>check(bad));
 }
 const duplicate=structuredClone(d);duplicate.components.find(c=>c.id===store.id).ports.another=structuredClone(store.ports.peers);assert.throws(()=>check(duplicate));
});

test('group residency is optional and must be a positive integer',()=>{
 const d=structuredClone(presets.ppu15);
 const group=Object.values(d.groups)[0];
 group.max_resident_tasks=2;
 check(d);
 for(const n of [0,-1,1.5,true,'2']){group.max_resident_tasks=n;assert.throws(()=>check(d));}
});

test('cache editor validates write and allocation policy combinations',()=>{
 const d=structuredClone(presets.synthetic);
 const cache=d.components.find(c=>c.type==='cache');
 delete cache.hit_policy;delete cache.miss_policy;
 Object.assign(cache,{replacement_policy:'lru',write_policy:'write_back',write_allocate_policy:'fetch_on_write'});
 check(d);
 for(const bad of [{write_policy:'write_evict'},{write_policy:null},{replacement_policy:'always_miss'},
                   {write_allocate_policy:'lazy_fetch_on_read'}]){
   const copy=structuredClone(d);
   Object.assign(copy.components.find(c=>c.id===cache.id),bad);
   assert.throws(()=>check(copy));
 }
});

test('browser presets expose storage ports without legacy budget groups',()=>{
 for(const [key,count] of [['ppu15',1],['synthetic',1],['npu950dt_9582',35]]){
  const d=check(presets[key]);
  assert.equal(d.shared_bandwidth,undefined);
  assert.throws(()=>check({...d,shared_bandwidth:[]}),/shared_bandwidth/);
  assert.equal(d.components.flatMap(c=>Object.keys(c.ports||{})).length,count);
 }
 const doc=structuredClone(presets.ppu15);
 const fabric=doc.components.find(c=>c.id==='llc').ports.fabric;
 assert.equal(fabric.policy,'per_request');
 assert.equal(fabric.links.length,20);
 fabric.parameters={units:{}};
 assert.throws(()=>check(doc));
});
