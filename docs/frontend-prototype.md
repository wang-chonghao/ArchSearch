# 浏览器微架构编辑器

在线入口：https://wang-chonghao.github.io/ArchSearch/

网站是纯静态 HTML/JS/CSS，编辑、草稿保存和配置下载均在浏览器执行，不向 Python API 或服务器上传架构数据。网站托管服务仍会接收正常页面访问请求。

## 使用

1. 打开 PPU 1.5 / 合成示例，或新建架构。
2. 添加组件、编辑容量和算力，选择存储连线端点及带宽策略。双击组件组进入内部；点击连线可查看属性。
3. 点击“基础检查”检查组件 ID、属性数值、存储端点、组层级、计算访问和带宽端口引用。选中存储组件后可新建端口并勾选连线，左侧端口列表和连线属性可直接打开端口。
4. 点击“下载配置”保存 `architecture.json`。点击“导出项目”保存架构与布局，供下次导入继续编辑。
5. 在安装了 ArchSearch 的电脑上运行：

```sh
python -m archsearch generate --architecture architecture.json --output architecture_instances/my_design
python simulators/run.py inspect --instance architecture_instances/my_design
```

随后准备匹配的负载与映射，使用 `simulators/run.py run` 仿真。网站不生成架构实例，也不执行仿真。

## 检查与数据格式

浏览器检查是基础检查，不替代 Python 完整校验。具体 cache/token 策略、组件能力和更复杂的模型契约以本地生成器为准。

导入支持展开后的 `archsearch.architecture.v1` 或 `archsearch.editor.v1` 项目，文件上限 8 MiB。模板式 ArchDSL 请先用本地生成器展开，再导入生成实例中的 `architecture.json`。网页导出展开架构，不恢复模板关系。

计算访问虚线不代表物理搬运连线。×N 仅聚合画布显示，点击可选择实际连接。

## 草稿

编辑后自动保存到当前浏览器的 localStorage，刷新会尝试恢复。草稿不是云端项目，不在设备间同步；隐私模式、清理网站数据或容量限制可能导致草稿不可用。请下载项目备份。损坏或不通过基础检查的旧草稿不会在启动时被示例覆盖，可用“下载已有草稿”取回，再重新导入修复。

## 本地预览和部署

```sh
python -B scripts/build_frontend_assets.py
python -m http.server 8766 --directory frontend
node --test tests/frontend/static.test.cjs
```

访问 http://localhost:8766 。也可以直接打开 `frontend/index.html`；浏览器对 file URL 的本地存储支持可能不同。

`data.js` 由 Python 的组件目录和架构解析器生成，只包含公开组件定义与预设，不包含用户草稿。更新组件/预设后重新运行构建脚本。

`.github/workflows/pages.yml` 在推送 main 后生成资源、运行浏览器检查器测试并发布 GitHub Pages。仓库 Settings → Pages 的 Source 使用 GitHub Actions。部署只上传五个静态网页文件，不发布 Python 后端、仓库源码或本地输出目录。

兼容的 `frontend/server.py` 仍可用于旧的本地开发 API，但网页不依赖它；不要将该本地开发服务器直接对公网开放。


## 自动布局与避障布线

前端采用本地随包提供的 elkjs 0.12.2 和 libavoid-js 0.5.0，不依赖 CDN、后端布局服务或用户上传架构。

- 普通小型视图由 ELK 计算组件位置；libavoid 在一次事务中计算所有连接的正交避障路径。
- 内联组件分区保留展示规则，例如 AIV0—AIC—AIV1、L1/UB 同层。超过 16 个可见组件的总览保留分行布局，避免全排成一行后文字过小。这些视图直接用 libavoid 布线。
- 每个可见连接束在组件边界有独立端口，按对端位置排序。真实链路方向由架构数据决定；布局方向不修改真实连接。
- 手动拖动结束后保留所有节点位置，重新进行全图布线。点击“自动排版”恢复当前视图的自动/约束布局。导入项目和恢复草稿时保留已保存的位置。
- 交叉处用背景留白区分经过和连接；悬停连线高亮路径并淡化无关组件。连接束仍可点击查看全部底层链路。
- 布局和 WASM 路由在 Web Worker 中执行，结果缓存；切换视图时忽略过期结果。失败时明确提示并显示临时布局，不宣称已完成避障。

运行需 HTTP(S) 静态服务（包括本地 `python -m http.server`），不能直接双击 `index.html` 使用 file://。部署必须包括 `layout-worker.js`、`elk-layout.js`、`routing.js` 与完整 `vendor/` 目录。供应商版本、来源与许可证在 `frontend/vendor/`。

此实现不保证任意图都无交叉，也不阻止用户把组件手动叠放；它不会为了消除交叉增加架构中不存在的总线。分组边框属于展示区域，不作为硬件障碍物。

回归检查：`node --test tests/frontend/static.test.cjs tests/frontend/routing.test.cjs`，覆盖 PPU SoC/CE/CU、NPU SoC/core、独立端点、正交线段、组件避障、拖动重布线和输入数据不变。
