/* General placement only; fixed-position routing is owned by libavoid. */
'use strict';
(function(root){
  async function layout(engine,visible,bundles,seed){
    // Orient the layout graph by the presentation levels. This direction never
    // replaces src/dst or access direction in the architecture document.
    const before=(a,b)=>seed[a].y-seed[b].y||seed[a].x-seed[b].x;
    const input={id:'layout-root',layoutOptions:{
      'elk.algorithm':'layered','elk.direction':'DOWN',
      'elk.spacing.nodeNode':'60','elk.layered.spacing.nodeNodeBetweenLayers':'80',
      'elk.layered.considerModelOrder.strategy':'NODES_AND_EDGES',
      'elk.layered.crossingMinimization.forceNodeModelOrder':'true',
      'elk.padding':'[top=45,left=45,bottom=45,right=45]'
    },children:[...visible].sort(before).map(id=>({id,width:180,height:86})),
      edges:bundles.map((b,i)=>{const forward=before(b.a,b.b)<=0;return {id:'edge'+i,sources:[forward?b.a:b.b],targets:[forward?b.b:b.a]};})};
    const output=await engine.layout(input);
    return {positions:Object.fromEntries(output.children.map(n=>[n.id,{x:n.x,y:n.y}])),width:output.width,height:output.height};
  }
  root.ArchSearchELK={layout};
})(typeof window==='undefined'?globalThis:window);
