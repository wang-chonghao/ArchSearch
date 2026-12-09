import './vendor/elk.bundled.js';
import './elk-layout.js';
import './routing.js';
import {AvoidLib} from './vendor/libavoid/index.js';
const elk=new globalThis.ELK();
const ready=AvoidLib.load(new URL('./vendor/libavoid/libavoid.wasm',import.meta.url).href).then(()=>AvoidLib.getInstance());
self.onmessage=async({data})=>{
  try{
    const {fixed,visible,bundles,positions}=data;
    const layout=fixed?{positions}:await ArchSearchELK.layout(elk,visible,bundles,positions);
    const routes=ArchSearchRouting.routeAll(await ready,visible,bundles,layout.positions);
    self.postMessage({id:data.id,result:{...layout,routes}});
  }catch(error){self.postMessage({id:data.id,error:error.message});}
};
