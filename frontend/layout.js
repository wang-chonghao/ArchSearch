/* Presentation-only routing. Source/destination semantics stay in the document. */
'use strict';
(function(root){
  function route(a,b,positions,visible,roots,width){
    const pa=positions[a],pb=positions[b];
    const forward=pa.y<pb.y||(pa.y===pb.y&&pa.x<=pb.x);
    const source=forward?a:b,target=forward?b:a;
    const start=positions[source],end=positions[target];
    let points;
    const rootIndex=roots.indexOf(source);
    const x1=start.x+90,y1=start.y+86,x2=end.x+90,y2=end.y;
    const shortRoute=[[x1,y1],[x1,(y1+y2)/2],[x2,(y1+y2)/2],[x2,y2]];
    function clearRoute(candidate){
      return !visible.some(id=>{
        if(id===a||id===b)return false;
        const r=positions[id],margin=8;
        return candidate.slice(1).some((q,i)=>{
          const p=candidate[i];
          if(p[0]===q[0])return p[0]>r.x-margin&&p[0]<r.x+180+margin&&Math.max(p[1],q[1])>r.y-margin&&Math.min(p[1],q[1])<r.y+86+margin;
          return p[1]>r.y-margin&&p[1]<r.y+86+margin&&Math.max(p[0],q[0])>r.x-margin&&Math.min(p[0],q[0])<r.x+180+margin;
        });
      });
    }
    // Diagonal connections between columns use facing side ports. Search the
    // free corridor between cards before falling back to top/bottom routing;
    // this keeps result-to-peer transfers distinct from vertical compute paths.
    let sideRoute;
    if(Math.abs(start.x-end.x)>180&&end.y-start.y>=86){
      const right=end.x>start.x;
      const sx=start.x+(right?180:0),ex=end.x+(right?0:180);
      const low=Math.min(sx,ex),high=Math.max(sx,ex);
      const lanes=[sx+(right?24:-24),(sx+ex)/2,ex+(right?-24:24),
        ...visible.flatMap(id=>[positions[id].x-18,positions[id].x+198])];
      for(const x of lanes){
        if(x<=low+8||x>=high-8)continue;
        const candidate=[[sx,start.y+63],[x,start.y+63],[x,end.y+63],[ex,end.y+63]];
        if(clearRoute(candidate)){sideRoute=candidate;break;}
      }
    }
    if(Math.abs(start.y-end.y)<86){
      // Same-row neighbors use facing side ports, never bottom-to-top loops.
      const left=start.x<=end.x?start:end,right=start.x<=end.x?end:start;
      const blocked=visible.some(id=>id!==a&&id!==b&&positions[id].x>left.x&&positions[id].x<right.x&&Math.abs(positions[id].y-left.y)<86);
      points=blocked?[[left.x+90,left.y],[left.x+90,Math.min(left.y,right.y)-20],[right.x+90,Math.min(left.y,right.y)-20],[right.x+90,right.y]]:[[left.x+180,left.y+43],[right.x,left.y+43],[right.x,right.y+43]];
      if(start!==left)points.reverse();
    }else if(sideRoute){
      points=sideRoute;
    }else if(clearRoute(shortRoute)){
      // Use a shortest Manhattan path whenever the intervening space is free.
      // Being a shared-store endpoint alone does not justify a perimeter detour.
      points=shortRoute;
    }else if(rootIndex>=0&&roots.length>1){
      // Separate shared-store trunks: connections to the same source may share
      // a rail, but GM and cache traffic must not merge into one anonymous line.
      const left=rootIndex%2===0,rail=left?18+Math.floor(rootIndex/2)*9:width-18-Math.floor(rootIndex/2)*9;
      const lane=end.y-18-(rootIndex%3)*10,port=end.x+45+(rootIndex%3)*45;
      points=[[start.x+90,start.y+86],[start.x+90,start.y+100+rootIndex*4],[rail,start.y+100+rootIndex*4],[rail,lane],[port,lane],[port,end.y]];
    }else{
      const x1=start.x+90,y1=start.y+86,x2=end.x+90,y2=end.y,lane=y2-25;
      if(y2-y1>120){
        const rail=(x1+x2)/2<width/2?18:width-18;
        points=[[x1,y1],[x1,y1+18],[rail,y1+18],[rail,lane],[x2,lane],[x2,y2]];
      }else points=[[x1,y1],[x1,lane],[x2,lane],[x2,y2]];
    }
    const last=points[points.length-1],prev=points[points.length-2];
    return {route:points.map((p,i)=>(i?'L':'M')+p.join(',')).join(' '),points,source,forward,label:{x:last[0]+(last[0]===prev[0]?16:-20),y:last[1]-9}};
  }
  // Flatten presentation only. Components, group ownership and simulator
  // resource identities remain unchanged in exported architecture documents.
  function members(document, scope, inlineTemplates=[]){
    const groups=document.groups||{},inline=new Set(inlineTemplates);
    function expand(ids){return ids.flatMap(id=>groups[id]&&inline.has(groups[id].template)?expand(groups[id].members):[id]);}
    if(scope)return expand(groups[scope]?.members||[]);
    const owned=new Set(Object.values(groups).flatMap(g=>g.members));
    return expand([...document.components.map(c=>c.id),...Object.keys(groups)].filter(id=>!owned.has(id)));
  }
  function scopeFor(document, scope, inlineTemplates=[]){
    const groups=document.groups||{},inline=new Set(inlineTemplates);
    while(scope&&groups[scope]&&inline.has(groups[scope].template))scope=groups[scope].parent;
    return scope||null;
  }
  // Inline peer groups receive independent flow layouts. Cross-group transfer
  // edges do not assign a hierarchy between their local stores.
  function partitions(document,scope,inlineTemplates=[],groupOrder={}){
    const gs=document.groups||{},cs=new Map(document.components.map(c=>[c.id,c]));
    const result=[],positions={},inline=new Set(inlineTemplates);let offset=45;
    function resolve(ref){const seen=new Set();while(document.port_aliases?.[ref]&&!seen.has(ref)){seen.add(ref);ref=document.port_aliases[ref];}return ref.split(':')[0];}
    // Presentation order is configurable independently of architecture IDs and
    // membership. Repeated template names consume successive peer instances.
    const remaining=[...(gs[scope]?.members||[])],ordered=[];
    for(const template of groupOrder[gs[scope]?.template]||[]){
      const index=remaining.findIndex(id=>gs[id]?.template===template);
      if(index>=0)ordered.push(...remaining.splice(index,1));
    }
    for(const gid of [...ordered,...remaining]){
      const g=gs[gid];if(!g||!inline.has(g.template))continue;
      const ids=members(document,gid,inlineTemplates).filter(id=>cs.get(id)?.type!=='interconnect'&&!gs[id]);
      if(!ids.length)continue;
      const set=new Set(ids),neighbors=new Map(ids.map(id=>[id,new Set()])),incoming=new Set(),outputs=new Set(),records=[];
      for(const [ref,stores] of Object.entries(document.compute_access||{})){
        const unit=resolve(ref);if(!set.has(unit))continue;
        const port=ref.split(':')[1];
        for(const store of stores){const id=resolve(store);if(!set.has(id))continue;
          records.push({unit,id,read:port!=='outputs',write:port!=='inputs'});
          if(port!=='inputs')outputs.add(id);
          neighbors.get(unit).add(id);neighbors.get(id).add(unit);
        }
      }
      for(const c of document.components)if(c.type==='interconnect'){
        const a=resolve(c.src),b=resolve(c.dst);if(!set.has(a)||!set.has(b))continue;
        neighbors.get(a).add(b);neighbors.get(b).add(a);if(!outputs.has(a))incoming.add(b);
      }
      const stores=ids.filter(id=>cs.get(id).type!=='compute');
      let roots=stores.filter(id=>!incoming.has(id)&&!outputs.has(id));
      if(!roots.length)roots=stores.slice(0,1);
      const ranks=new Map(roots.map(id=>[id,0])),queue=[...roots];
      while(queue.length){const id=queue.shift();for(const next of neighbors.get(id))if(!ranks.has(next)){ranks.set(next,ranks.get(id)+1);queue.push(next);}}
      for(const id of ids)if(!ranks.has(id))ranks.set(id,0);
      for(const unit of ids.filter(id=>cs.get(id).type==='compute')){
        const rs=records.filter(r=>r.unit===unit),writes=new Set(rs.filter(r=>r.write).map(r=>r.id));
        if(rs.some(r=>r.read&&!writes.has(r.id)))for(const id of writes)ranks.set(id,ranks.get(unit)+1);
      }
      const rows=new Map();for(const id of ids){const r=ranks.get(id);if(!rows.has(r))rows.set(r,[]);rows.get(r).push(id);}
      const columns=Math.max(...[...rows.values()].map(row=>row.length)),width=columns*220+30;
      for(const [rank,row] of rows){row.sort((a,b)=>a.localeCompare(b,undefined,{numeric:true}));row.forEach((id,i)=>positions[id]={x:offset+(width-row.length*220)/2+20+i*220,y:75+rank*150});}
      result.push({id:gid,label:gid.split('.').at(-1).toUpperCase(),members:ids,x:offset,y:30,width,height:Math.max(...ranks.values())*150+155});
      offset+=width+70;
    }
    return {positions,regions:result,width:offset};
  }
  root.ArchSearchLayout={route,members,scopeFor,partitions};
})(typeof window==='undefined'?globalThis:window);
