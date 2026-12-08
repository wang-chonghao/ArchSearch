# Local microarchitecture editor prototype

Start from PowerShell:

```powershell
python -B E:/ArchSearch/frontend/server.py --port 8766
```

Open http://127.0.0.1:8766. No extra packages or build tools are required. The server only binds
loopback; this is a local development app, not a multi-user hosted service.

Implemented: PPU/synthetic import, architecture/ArchDSL JSON import, hierarchical group navigation,
node dragging and automatic grid layout, component creation/copy/deletion/property editing,
component group membership, directed storage link endpoint selectors, compute access editing,
shared-bandwidth strategy editing, undo/redo, backend validation, and independent JSON generation.
New component defaults are illustrative values, not hardware-calibrated parameters.

The canvas edits expanded architecture.v1, accepted by the existing generator. Importing template
ArchDSL expands it; template relationships are not round-tripped. Source PPU files are never
modified. Group replication/template override editing, drag-to-connect ports, automatic graph
routing, workload execution UI and graphical workload editing are future work.

Export project saves architecture plus separate layout data; export architecture saves only
semantic configuration. Re-import the project to restore layout. State lives in the current tab:
export before closing or refreshing. There is no automatic server-side project save.

Generate writes a unique candidate under architecture_instances/editor/<name>-<suffix>, then
reloads its manifest for verification. JSON backend only; no shell or workload code executes.
Canvas edge endpoints are visual attachment points, not additional physical ports. Actual port
semantics are class-owned and validated by the existing architecture parser. Compute access
appears dashed and is distinct from physical transfer links.

On narrow windows the inspector moves below the canvas. Recommended desktop width is 1200px+.
Validation errors are shown verbatim; location highlighting is not yet implemented.

Service logs for the initial preview: outputs/frontend/server.log and server-error.log; PID in
outputs/frontend/server.pid. Closing the browser does not stop the local Python server.

总览布局按实际连接分层，同层组件分行排列。双向或多条连接仅在画布中聚合，点击 ×N 可选择真实连接；聚合不创建新的互联组件、不改变带宽模型。计算访问虚线默认隐藏，可勾选显示。已有项目布局仍保留，可用“自动排版”重新整理。“专注画布”可隐藏两侧面板。
