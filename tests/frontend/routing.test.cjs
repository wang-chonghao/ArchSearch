const {test}=require('node:test'),assert=require('node:assert/strict'),fs=require('node:fs'),vm=require('node:vm'),path=require('node:path');
const {pathToFileURL}=require('node:url');
const root=path.resolve(__dirname,'../..'),ctx=vm.createContext({structuredClone});ctx.window=ctx;
for(const f of ['data.js','layout.js','elk-layout.js','routing.js'])vm.runInContext(fs.readFileSync(path.join(root,'frontend',f),'utf8'),ctx);
const ELK=require('../../frontend/vendor/elk.bundled.js');
const ready=import(pathToFileURL(path.join(root,'frontend/vendor/libavoid/index-node.mjs')).href).then(async({AvoidLib})=>{await AvoidLib.load();return AvoidLib.getInstance();});
function fixture(name,scope){
 const doc=ctx.ARCHSEARCH_DATA.presets[name],presentation=ctx.ARCHSEARCH_DATA.presentation,cs=new Map(doc.components.map(c=>[c.id,c]));
 const visible=Array.from(ctx.ArchSearchLayout.members(doc,scope,presentation.inlineGroupTemplates)).filter(id=>doc.groups?.[id]||cs.get(id)?.type!=='interconnect');
 const owners={};for(const [id,g] of Object.entries(doc.groups||{}))for(const m of g.members)owners[m]=id;
 function resolve(ref){while(doc.port_aliases?.[ref])ref=doc.port_aliases[ref];let id=ref.split(':')[0];if(!cs.has(id))id=id.replace(/\.(buffer|cache)$/,'');while(id&&!visible.includes(id))id=owners[id];return id;}
 const bundles=[];function add(a,b){a=resolve(a);b=resolve(b);if(!a||!b||a===b)return;if(!bundles.some(e=>e.a===a&&e.b===b||e.a===b&&e.b===a))bundles.push({a,b});}
 for(const c of doc.components)if(c.type==='interconnect')add(c.src,c.dst);
 for(const [u,refs] of Object.entries(doc.compute_access))for(const ref of refs)add(u,ref);
 const positions={};visible.forEach((id,i)=>positions[id]={x:50+i%4*280,y:60+Math.floor(i/4)*180});
 Object.assign(positions,ctx.ArchSearchLayout.partitions(doc,scope,presentation.inlineGroupTemplates,presentation.inlineGroupOrder).positions);
 return {visible,bundles,positions,doc};
}
function verify(f,routes){
 assert.equal(routes.length,f.bundles.length);
 const on=(p,id)=>{const r=f.positions[id],eps=1e-5;return ((Math.abs(p[0]-r.x)<eps||Math.abs(p[0]-r.x-180)<eps)&&p[1]>=r.y-eps&&p[1]<=r.y+86+eps)||((Math.abs(p[1]-r.y)<eps||Math.abs(p[1]-r.y-86)<eps)&&p[0]>=r.x-eps&&p[0]<=r.x+180+eps);};
 const endpoints=new Set();
 routes.forEach((r,i)=>{
  const edge=f.bundles[i];assert.equal(r.source,edge.a);assert.equal(r.forward,true);
  assert(on(r.points[0],edge.a));assert(on(r.points.at(-1),edge.b));
  for(const [id,p] of [[edge.a,r.points[0]],[edge.b,r.points.at(-1)]]){const key=JSON.stringify([id,p]);assert(!endpoints.has(key),'connections share endpoint '+key);endpoints.add(key);}
  r.points.slice(1).forEach((q,j)=>{const p=r.points[j];assert(Math.abs(p[0]-q[0])<1e-5||Math.abs(p[1]-q[1])<1e-5,'non-orthogonal segment');
   for(const id of f.visible){const b=f.positions[id],e=.01;
    const cross=Math.abs(p[0]-q[0])<1e-5?p[0]>b.x+e&&p[0]<b.x+180-e&&Math.max(p[1],q[1])>b.y+e&&Math.min(p[1],q[1])<b.y+86-e:p[1]>b.y+e&&p[1]<b.y+86-e&&Math.max(p[0],q[0])>b.x+e&&Math.min(p[0],q[0])<b.x+180-e;
    assert(!cross,edge.a+' -> '+edge.b+' crosses '+id);
   }
  });
 });
}
for(const [name,scope] of [['npu950dt_9582','core0'],['npu950dt_9582',null],['ppu15',null],['ppu15','ce0'],['ppu15','ce0.cu0']])test(name+' '+scope+' routes terminate on distinct ports and avoid cards',async()=>{
 const f=fixture(name,scope);assert(f.visible.length);const before=JSON.stringify(f);const routes=ctx.ArchSearchRouting.routeAll(await ready,f.visible,f.bundles,f.positions);verify(f,routes);assert.equal(JSON.stringify(f),before);
});
test('moving a component reroutes all affected connections without relocating it',async()=>{
 const f=fixture('npu950dt_9582','core0'),avoid=await ready;
 const before=ctx.ArchSearchRouting.routeAll(avoid,f.visible,f.bundles,f.positions);
 f.positions['core0.aiv0.UB'].x+=25;f.positions['core0.aiv0.UB'].y+=30;
 const after=ctx.ArchSearchRouting.routeAll(avoid,f.visible,f.bundles,f.positions);verify(f,after);assert.notEqual(JSON.stringify(before),JSON.stringify(after));
});
test('ELK places a general graph without mutating input, then libavoid routes it',async()=>{
 const f=fixture('ppu15','ce0.cu0'),before=JSON.stringify(f);
 const result=await ctx.ArchSearchELK.layout({layout:input=>new ELK().layout(JSON.parse(JSON.stringify(input)))},f.visible,f.bundles,f.positions);
 assert.equal(JSON.stringify(f),before);f.positions=result.positions;
 verify(f,ctx.ArchSearchRouting.routeAll(await ready,f.visible,f.bundles,f.positions));
});
