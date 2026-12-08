"""Compare identical single-tile register-only add->exp->mul in two simulators."""
import argparse
import hashlib
import json
import runpy
import subprocess
import sys
import tempfile
from copy import deepcopy
from pathlib import Path

from archsearch.architecture.instance import ArchitectureInstance
from archsearch.generator import generate
from archsearch.simulation.runtime import Simulator

ROOT = Path(__file__).resolve().parents[1]


def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("--gtsim",type=Path,required=True)
    parser.add_argument("--output",type=Path,required=True)
    args=parser.parse_args()
    out=args.output.resolve()
    out.mkdir(parents=True,exist_ok=True)
    cfg=args.gtsim/"configs/ppu15/device.cfg"
    snapshot=out/"device.cfg"
    snapshot.write_bytes(cfg.read_bytes())
    build=runpy.run_path(str(ROOT/"scripts/build_ppu15_archdsl.py"))["build"]
    dsl,provenance=build(snapshot)
    source=out/"architecture-source.json"
    source.write_text(json.dumps(dsl,indent=2))
    base=json.loads((args.gtsim/"workloads/regions/elementwise.json").read_text())
    rows=[]
    with tempfile.TemporaryDirectory() as temporary:
        instance=Path(temporary)/"instance"
        generate(source,instance)
        simulator=Simulator(ArchitectureInstance.load(instance))
        for elements in (127,128,4096):
            g=deepcopy(base)
            g["provenance"]="Matched register-only single tile: add -> exp -> mul; no chunk streaming"
            g["assumptions"]=["Single CTA/CU, pre-resident registers; no load/store, startup or output drain"]
            g["cta"]["register_bytes"]=4*elements*4
            g["allocations"]["r"].update(bytes=4*elements*4,lane_stride=4*elements*4)
            g["views"]["x"].update(shape=[elements])
            g["views"]["y"].update(shape=[elements],offset=elements*4)
            template=g["templates"][0]
            template.update(chunks=1,execution="dag",evidence="Whole-tile sequential dependencies in both simulators")
            for operation in template["operations"]:
                operation["elements"]=elements
            gp=out/f"gtsim-{elements}.json"
            gp.write_text(json.dumps(g,indent=2))
            gr=out/f"gtsim-{elements}-report.json"
            command=[sys.executable,str(args.gtsim/"scripts/gtsim_region.py"),str(gp),"--profile",str(snapshot),
                     "--model","basic","--python-cache","--report",str(gr),"--trace",str(out/f"gtsim-{elements}-trace.jsonl")]
            process=subprocess.run(command,capture_output=True,text=True)
            (out/f"gtsim-{elements}.log").write_text(process.stdout+process.stderr)
            process.check_returncode()
            w=dict(schema="archsearch.workload.v1",id="register_chain",data=[
                dict(id=k,size_bytes=elements*4,initialized=k=="x") for k in ("x","a","b","y")],tasks=[])
            binding={}
            for i,(operation,src,dst) in enumerate((("add","x","a"),("exp","a","b"),("mul","b","y"))):
                w["tasks"].append(dict(id=operation,kind="compute",stream="main",depends=[] if i==0 else [w["tasks"][-1]["id"]],
                    reads=[src],writes=[dst],operation=operation+".float32",work=elements,work_unit="element_op"))
                binding[operation]={"component":"ce0.cu0."+("sfu" if operation=="exp" else "valu")}
            m=dict(schema="archsearch.mapping.v1",id="match",architecture="ppu15",workload=w["id"],
                   placements={k:"ce0.cu0.register" for k in ("x","a","b","y")},partitions={},routes={},bindings=binding)
            result=simulator.run(w,m)
            for suffix,document in (("workload",w),("mapping",m),("report",result)):
                (out/f"archsearch-{elements}-{suffix}.json").write_text(json.dumps(document,indent=2))
            report=json.loads(gr.read_text())
            rows.append(dict(elements=elements,gtsim_cycles=report["cycles"],gtsim_us=report["microseconds"],
                             archsearch_us=result["microseconds"],difference_us=result["microseconds"]-report["microseconds"],
                             gtsim_service=report.get("accounting",{}).get("physical_service_cycles")))
    summary=dict(profile_sha256=hashlib.sha256(snapshot.read_bytes()).hexdigest(),
                 gtsim_commit=subprocess.check_output(["git","-C",str(args.gtsim),"rev-parse","HEAD"],text=True).strip(),
                 gtsim_worktree_status="Not collected; use implementation hashes below (commit alone does not establish a clean worktree)",
                 implementation_hashes={str(p.relative_to(args.gtsim)):hashlib.sha256(p.read_bytes()).hexdigest() for p in (args.gtsim/"scripts").glob("*.py")},
                 config_import=provenance,rows=rows,
                 scope="No memory traffic, streaming, cache competition or hardware accuracy validation")
    (out/"comparison.json").write_text(json.dumps(summary,indent=2))
    print(json.dumps(rows,indent=2))


if __name__=="__main__":
    main()
