'use strict';
(function(root){
  // Fixed-position routing for constrained diagrams and user-dragged layouts.
  // Use one transaction so libavoid sees competing paths together.
  function routeAll(Avoid,visible,bundles,positions){
    const router=new Avoid.Router(Avoid.RouterFlag.OrthogonalRouting);
    try{
      for(const [key,value] of Object.entries({shapeBufferDistance:10,idealNudgingDistance:12,crossingPenalty:150,fixedSharedPathPenalty:300}))router.setRoutingParameter(Avoid.RoutingParameter[key],value);
      for(const key of ['nudgeOrthogonalSegmentsConnectedToShapes','nudgeOrthogonalTouchingColinearSegments','nudgeSharedPathsWithCommonEndPoint'])router.setRoutingOption(Avoid.RoutingOption[key],true);
      const shapes=new Map(visible.map(id=>[id,router.addShape({...positions[id],width:180,height:86})]));
      const pins=new Map(),ends=bundles.map(()=>[]);
      bundles.forEach((edge,i)=>{
        const a=positions[edge.a],b=positions[edge.b],dx=b.x-a.x,dy=b.y-a.y;
        const horizontal=Math.abs(dx)>190||Math.abs(dy)<86;
        const sides=horizontal?(dx>=0?['Right','Left']:['Left','Right']):(dy>=0?['Down','Up']:['Up','Down']);
        [edge.a,edge.b].forEach((id,j)=>{
          const key=JSON.stringify([id,sides[j]]);
          if(!pins.has(key))pins.set(key,[]);
          const other=j?a:b;
          pins.get(key).push({id,side:sides[j],edge:i,end:j,order:horizontal?other.y:other.x});
        });
      });
      let pinId=0;
      for(const items of pins.values()){
        items.sort((a,b)=>a.order-b.order||a.edge-b.edge);
        items.forEach((item,index)=>{
          const fraction=(index+1)/(items.length+1),side=item.side;
          const pin=++pinId,shape=shapes.get(item.id);
          shape.addPin({classId:pin,x:side==='Left'?0:side==='Right'?1:fraction,y:side==='Up'?0:side==='Down'?1:fraction,directions:Avoid.ConnDirFlag['ConnDir'+side]});
          ends[item.edge][item.end]={shape,pin};
        });
      }
      const connectors=ends.map(([a,b])=>router.addConnector(a,b));
      router.processTransaction();
      return connectors.map((c,i)=>{
        const points=c.displayRoute().map(p=>[p.x,p.y]);
        if(points.length<2)throw Error('No route for '+bundles[i].a+' / '+bundles[i].b);
        const last=points.at(-1);
        return {source:bundles[i].a,forward:true,points,route:points.map((p,j)=>(j?'L':'M')+p.join(',')).join(' '),label:{x:last[0]+14,y:last[1]-10}};
      });
    }finally{router.delete();}
  }
  root.ArchSearchRouting={routeAll};
})(typeof window==='undefined'?globalThis:window);
