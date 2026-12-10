# 本地改动说明（KIDult2226/quickshell）

上游基线：`StatIndet/quickshell`（本机 `clavis-src` 的 origin；不是 `quickshell-mirror/quickshell`）  
工作分支：`dms-preview-local`（`d74f6a5`）  
完整汇总：<https://github.com/KIDult2226/desktop-env-forks>

## 目标

降低 DMS 窗口预览的开销：缩放和纹理渲染不要阻塞主线程，也不要在每次预览时重新分配。

## 已实现

`dms-preview-local`（1 个提交，7 个文件，+220/-57）：

- `windowpreview` 异步缩放并渲染自有纹理。
- `capture_image`、`window_capture_probe`、`window_preview_cache` 相应调整。
- 新增 `dms-build/CMakeLists.txt` 与 `dms-build/build.sh`，便于单独构建该分支。

## 验证

- 未在本机运行验证；当前安装的 `quickshell-git 0.3.2.r11.g9b0f339` 不是该分支。
- 需要 DMS/Quickshell 实际打开窗口预览、多显示器、频繁开关窗口来验证。

## TODO

- 在 DMS 中实测预览缩放、纹理释放和帧率。
- 判断哪些改动可上游到 `quickshell-mirror/quickshell`；`dms-build/` 是本机辅助，不应上游。
- 与上游 `main` 的 17 个提交差异需要 rebase。

## 复现

```bash
git clone -b dms-preview-local https://github.com/KIDult2226/quickshell.git
```
