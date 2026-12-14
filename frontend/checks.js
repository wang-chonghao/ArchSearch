/* Browser checks are deliberately a subset of the canonical Python validation. */
(function(root){
'use strict';
const object=x=>x!==null&&typeof x==='object'&&!Array.isArray(x);
const assert=(ok,msg)=>{if(!ok)throw Error(msg);};
const name=x=>typeof x==='string'&&x.trim().length>0&&!['__proto__','constructor','prototype'].includes(x);
function number(x,where,positive=false,integer=false){assert(typeof x==='number'&&Number.isFinite(x)&&(positive?x>0:x>=0)&&(!integer||Number.isSafeInteger(x)),where+'：需要'+(positive?'正':'非负')+(integer?'安全整数':'有限数值'));}
function bandwidth(b,where){assert(object(b),where+'：缺少带宽对象');number(b.read,where+'.read');number(b.write,where+'.write');assert(typeof b.shared==='boolean',where+'.shared 必须是布尔值');if(b.shared)number(b.total,where+'.total',true);}
function validate(raw,catalog){
 assert(object(raw)&&raw.schema==='archsearch.architecture.v1','请导入展开后的 architecture.v1 JSON；模板 ArchDSL 请先在本地运行 archsearch generate。');
 const d=structuredClone(raw);assert(name(d.id),'架构 ID 不能为空');assert(Array.isArray(d.components),'components 必须是数组');
 d.compute_access??={};d.shared_bandwidth??=[];d.groups??={};d.port_aliases??={};
 assert(object(d.compute_access)&&object(d.groups)&&object(d.port_aliases)&&Array.isArray(d.shared_bandwidth),'架构属性格式错误');
 const cs=new Map();
 for(const c of d.components){assert(object(c)&&name(c.id)&&!cs.has(c.id), '组件 ID 为空、重复或无效');assert(Object.hasOwn(catalog,c.type),'未知组件类型 '+c.type);cs.set(c.id,c);
  if(c.type==='compute'){assert(object(c.operations)&&Object.keys(c.operations).length,'计算单元需要 operations');for(const [op,v] of Object.entries(c.operations)){assert(name(op)&&object(v),'无效计算能力');number(v.rate,c.id+'.'+op+'.rate',true);assert(['FLOP/s','element_op/s'].includes(v.unit),'算力单位应为 FLOP/s 或 element_op/s');}}
  else if(c.type!=='interconnect'){number(c.capacity_bytes,c.id+'.capacity_bytes',true,true);if(c.type==='buffer_cache'){for(const part of ['buffer','cache']){const range=c[part+'_range'];assert(Array.isArray(range)&&range.length===2,c.id+'：需要容量范围');range.forEach(v=>number(v,c.id+' range',false,true));assert(range[0]<=range[1]&&range[1]<=c.capacity_bytes,c.id+'：容量范围不合法');bandwidth(c[part+'_bandwidth'],c.id+'.'+part);}if(c.shared_bandwidth)bandwidth(c.shared_bandwidth,c.id+'.shared');}else if(c.type!=='register'||c.bandwidth!=null)bandwidth(c.bandwidth,c.id);}
  if(c.type==='interconnect'){bandwidth(c.bandwidth,c.id);number(c.latency_seconds,c.id+'.latency_seconds');}
  else if(c.latency_seconds!=null)number(c.latency_seconds,c.id+'.latency_seconds');
  if(c.type==='register')for(const key of ['word_bytes','allocation_granularity_bytes'])if(c[key]!=null)number(c[key],c.id+'.'+key,true,true);
  if(['cache','buffer_cache'].includes(c.type)){for(const key of ['hit_policy','miss_policy','replacement_policy'])if(key!=='replacement_policy'||c[key]!==undefined)assert(name(c[key]),c.id+'：缺少 '+key);}
 }
 const owner=new Map();
 for(const [id,g] of Object.entries(d.groups)){assert(name(id)&&!cs.has(id)&&object(g)&&Array.isArray(g.members),'组件组无效 '+id);if(g.max_resident_tasks!==undefined)number(g.max_resident_tasks,id+'.max_resident_tasks',true,true);for(const member of g.members){assert(cs.has(member)||Object.hasOwn(d.groups,member),'组成员不存在 '+member);assert(!owner.has(member),'成员属于多个组 '+member);owner.set(member,id);}}
 for(const [id,g] of Object.entries(d.groups)){assert((g.parent??null)===(owner.get(id)??null),'组 parent 与 members 不一致 '+id);const seen=new Set();let p=id;while(p!==undefined){assert(!seen.has(p),'组件组存在环 '+id);seen.add(p);p=owner.get(p);}}
 function resolve(ref){assert(typeof ref==='string','端点必须是字符串');const seen=new Set();while(Object.hasOwn(d.port_aliases,ref)){assert(!seen.has(ref),'端口别名存在环');seen.add(ref);ref=d.port_aliases[ref];assert(typeof ref==='string','端口别名目标无效');}return ref;}
 function endpoint(ref){ref=resolve(ref);const exact=cs.get(ref);if(exact&&['memory','buffer','cache','register'].includes(exact.type))return ref;let [id,port]=ref.split(':');let c=cs.get(id);if(c&&['memory','buffer','cache','register'].includes(c.type)&&port==='data')return id;if(c?.type==='buffer_cache'&&['buffer','cache'].includes(port))return id+'.'+port;const match=ref.match(/^(.*)\.(buffer|cache)$/);if(match&&cs.get(match[1])?.type==='buffer_cache')return ref;throw Error('存储端点不存在：'+ref);}
 for(const [alias,target] of Object.entries(d.port_aliases)){assert(name(alias),'无效别名');const resolved=resolve(target),[id,port]=resolved.split(':');if(cs.get(id)?.type==='compute')assert(['inputs','outputs'].includes(port),'无效计算端口');else endpoint(resolved);}
 for(const c of cs.values())if(c.type==='interconnect'){const a=endpoint(c.src),b=endpoint(c.dst);assert(a!==b,c.id+'：连线起点和终点相同');}
 for(const [ref,stores] of Object.entries(d.compute_access)){const [id,port]=resolve(ref).split(':');assert(cs.get(id)?.type==='compute'&&(port===undefined||['inputs','outputs'].includes(port)),'计算访问引用无效 '+ref);assert(Array.isArray(stores),'计算访问必须是数组');stores.forEach(endpoint);}
 const pools=new Set();for(const pool of d.shared_bandwidth){assert(object(pool)&&name(pool.id)&&!pools.has(pool.id),'带宽组 ID 无效或重复');pools.add(pool.id);assert(Array.isArray(pool.links)&&pool.links.length&&new Set(pool.links).size===pool.links.length,'带宽组需要不重复的连线');for(const link of pool.links)assert(cs.get(link)?.type==='interconnect','带宽组引用未知连线 '+link);bandwidth(pool.bandwidth,pool.id);if(pool.model){assert(['static','dynamic','token_bucket'].includes(pool.model.kind),'未知带宽策略');assert(object(pool.model.units)&&Object.keys(pool.model.units).length===pool.links.length&&pool.links.every(k=>name(pool.model.units[k])),'每条连线必须指定下级单元');}}
 for(const c of cs.values())if(c.ports!==undefined){
  assert(!['compute','interconnect'].includes(c.type)&&object(c.ports),'带宽端口只能属于存储组件');
  const claimed=new Set();
  for(const [key,p] of Object.entries(c.ports)){
   assert(name(key)&&!key.includes(':')&&object(p),'无效带宽端口');number(p.bandwidth,c.id+'.'+key+'.bandwidth',true);
   assert(['static','dynamic','token_bucket'].includes(p.policy),'未知端口策略');
   assert(Array.isArray(p.links)&&p.links.length&&new Set(p.links).size===p.links.length,'端口需要不重复的连接');
   const portId=c.id+':'+key;assert(!pools.has(portId),'带宽资源 ID 重复 '+portId);pools.add(portId);
   assert(!d.shared_bandwidth.some(pool=>pool.links.length===p.links.length&&pool.links.every(ref=>p.links.includes(ref))),'不能在端口和旧带宽组中重复定义同一组连线');
   for(const ref of p.links){const link=cs.get(ref);assert(link?.type==='interconnect','端口引用未知连线 '+ref);
    assert([endpoint(link.src),endpoint(link.dst)].some(id=>id===c.id||['.buffer','.cache'].some(part=>id===c.id+part)),'端口连线未连接所属存储 '+ref);
    assert(!claimed.has(ref),'同一存储上的连线不能属于多个带宽端口');claimed.add(ref);
   }
   if(p.parameters!==undefined){assert(object(p.parameters)&&!Object.hasOwn(p.parameters,'kind'),'端口参数无效');if(p.parameters.units)assert(object(p.parameters.units)&&Object.keys(p.parameters.units).length===p.links.length&&p.links.every(id=>name(p.parameters.units[id])),'units 必须覆盖端口所有连线');}
   if(p.policy==='token_bucket')number(p.parameters?.burst_bytes,'burst_bytes',true);
  }
 }
 return d;
}
function layout(raw){assert(object(raw),'布局必须是对象');const out={};for(const [scope,items] of Object.entries(raw)){assert(name(scope)&&object(items),'布局层级无效');out[scope]={};for(const [id,p] of Object.entries(items)){assert(name(id)&&object(p),'布局节点无效');number(p.x,'布局 x');number(p.y,'布局 y');assert(p.x<=1e7&&p.y<=1e7,'布局坐标过大');out[scope][id]={x:p.x,y:p.y};}}return out;}
root.ArchSearchChecks={validate,layout};
})(globalThis);
