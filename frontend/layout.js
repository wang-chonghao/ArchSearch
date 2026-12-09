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
    if(Math.abs(start.y-end.y)<86){
      // Same-row neighbors use facing side ports, never bottom-to-top loops.
      const left=start.x<=end.x?start:end,right=start.x<=end.x?end:start;
      const blocked=visible.some(id=>id!==a&&id!==b&&positions[id].x>left.x&&positions[id].x<right.x&&Math.abs(positions[id].y-left.y)<86);
      points=blocked?[[left.x+90,left.y],[left.x+90,Math.min(left.y,right.y)-20],[right.x+90,Math.min(left.y,right.y)-20],[right.x+90,right.y]]:[[left.x+180,left.y+43],[right.x,left.y+43],[right.x,right.y+43]];
      if(start!==left)points.reverse();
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
  root.ArchSearchLayout={route};
})(typeof window==='undefined'?globalThis:window);
