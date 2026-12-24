> [!IMPORTANT]
> **Y900 / 8E (SM8750) fork modifications** — maintained by [KIDult2226](https://github.com/KIDult2226) · part of the [Y900 / TB522FU Linux porting hub](https://github.com/KIDult2226/y900-porting).
>
> **通用 / Universal**
> - DMS window-preview optimization: asynchronous scaling and owned-texture rendering, avoiding main-thread blocking and per-preview reallocations (`dms-preview-local`, legacy ClavisShell 1.x).
>
> **Y900 / 8E (SM8750) 专用 / specific**
> - Legacy preview path was profiled on the Y900 Dux desktop; the current Dux Shell 2.0 stack uses `quickshell-mirror/quickshell` (`quickshell-git` package included in this release).
>
> **Branch**: `main` (`0e8b6515`) · **Release**: [`desktop-2026.12.24.1`](https://github.com/KIDult2226/desktop-env-forks/releases/tag/desktop-2026.12.24.1) (`quickshell-git-0.3.2.r11.g9b0f339b-1` for both aarch64 and x86_64; old aarch64-only standalone release removed). Fork branch `dms-preview-local` is legacy ClavisShell 1.x.

---

## 总览 / Overview

![Y900 Dux Settings（Quickshell 运行时）](docs/assets/y900/overview.png)

实机：Lenovo Y900 13"（TB522FU / SM8750）· Arch Linux ARM64 · Dux Shell 2.0（`dms qs`，Quickshell 0.3.2 / `quickshell-git`）· 3840×2560 @120Hz 3× HiDPI。

### 一眼看懂有什么改变 / At a glance

| 方面 | 上游原版 | 本 fork |
| --- | --- | --- |
| 窗口预览缩放（legacy ClavisShell 1.x） | 同步缩放、每次重建纹理 | `dms-preview-local`：异步缩放 + 自有纹理缓存，避免主线程阻塞与重复分配 |
| 当前 Dux 2.0 栈 | — | 使用 `quickshell-mirror/quickshell` 的 `quickshell-git` 包；Dux Shell 的控制中心、设置与桌面部件由 Quickshell 渲染 |
| 设备验证 | — | Y900 Dux 桌面预览路径实测（legacy）；当前栈随 `desktop-env-stack-aarch64` 发布 |

### GIF 演示 / Demos

| 功能 | 演示 |
| --- | --- |
| Dux Shell 控制中心（Quickshell 运行时；用户/网络等隐私区域已模糊） | ![Quickshell control center](docs/assets/y900/demo-quickshell-shell.gif) |

---

> [!NOTE]
> This project is under active development.

A desktop shell for [niri](https://github.com/YaLTeR/niri), built with [Quickshell](https://quickshell.org/), QML, Qt 6 and native C++ modules.

<table>
  <tr>
    <td width="25%"><a href="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/Screenshot%20from%202026-09-12%2015-20-21.png"><img src="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/Screenshot%20from%202026-09-12%2015-20-21.png" alt="Clavis Shell screenshot 1" width="100%" /></a></td>
    <td width="25%"><a href="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/Screenshot%20from%202026-09-12%2015-23-30.png"><img src="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/Screenshot%20from%202026-09-12%2015-23-30.png" alt="Clavis Shell screenshot 2" width="100%" /></a></td>
    <td width="25%"><a href="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/Screenshot%20from%202026-09-12%2015-32-08.png"><img src="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/Screenshot%20from%202026-09-12%2015-32-08.png" alt="Clavis Shell screenshot 3" width="100%" /></a></td>
    <td width="25%"><a href="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/Screenshot%20from%202026-09-12%2015-33-40.png"><img src="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/Screenshot%20from%202026-09-12%2015-33-40.png" alt="Clavis Shell screenshot 4" width="100%" /></a></td>
  </tr>
  <tr>
    <td width="25%"><a href="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/Screenshot%20from%202026-09-12%2015-43-18.png"><img src="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/Screenshot%20from%202026-09-12%2015-43-18.png" alt="Clavis Shell screenshot 5" width="100%" /></a></td>
    <td width="25%"><a href="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/Screenshot%20from%202026-09-12%2021-42-49.png"><img src="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/Screenshot%20from%202026-09-12%2021-42-49.png" alt="Clavis Shell screenshot 6" width="100%" /></a></td>
    <td width="25%"><a href="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/recording_20260912_15-36-29_194021.gif"><img src="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/recording_20260912_15-36-29_194021.gif" alt="Clavis Shell animation 1" width="100%" /></a></td>
    <td width="25%"><a href="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/recording_20260912_22-20-48_544529.gif"><img src="https://raw.githubusercontent.com/StatIndet/picture/main/clavis-shell/recording_20260912_22-20-48_544529.gif" alt="Clavis Shell animation 2" width="100%" /></a></td>
  </tr>
</table>

## Acknowledgements

Clavis takes inspiration from and integrates ideas or components from projects including:

- [end-4/dots-hyprland](https://github.com/end-4/dots-hyprland)
- [Zen Browser](https://github.com/zen-browser/desktop) — palette algorithms and editor; see [source and license mapping](licenses/README.md).
- [DankMaterialShell](https://github.com/AvengeMedia/DankMaterialShell)
- [Caelestia Shell](https://github.com/caelestia-dots/shell)
- [qml-niri](https://github.com/imiric/qml-niri)
- [Breezy Weather](https://github.com/breezy-weather/breezy-weather)
- [Animated Weather Cards](https://codepen.io/ste-vg/pen/GqaZbo) by Steve Gardner — the current-weather animation at the top of the sidebar weather view is a Qt/QML recreation of this web project. The original is licensed under MIT; see the [full license and copyright notice](licenses/AnimatedWeatherCards-MIT.txt).
- [m3shapes](https://github.com/soramanew/m3shapes)

Third-party license notices are kept in [`licenses/`](licenses/).
# License

See [LICENSE](LICENSE).
