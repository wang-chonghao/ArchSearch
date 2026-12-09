# 浏览器微架构编辑器

在线入口：https://wang-chonghao.github.io/ArchSearch/

网站是纯静态 HTML/JS/CSS，编辑、草稿保存和配置下载均在浏览器执行，不向 Python API 或服务器上传架构数据。网站托管服务仍会接收正常页面访问请求。

## 使用

1. 打开 PPU 1.5 / 合成示例，或新建架构。
2. 添加组件、编辑容量和算力，选择存储连线端点及带宽策略。双击组件组进入内部；点击连线可查看属性。
3. 点击“基础检查”检查组件 ID、属性数值、存储端点、组层级、计算访问和带宽组引用。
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
