# 装备防护页整屏变棕色：调色板图片缩放遗漏

2026-12-04，Asia/Shanghai。用户提供整屏棕色、仅有选择框与少量暗点的截图，并确认停在本机当前游戏。对象为 Windows x86《不真实的世界》3.89.1。本次采用已有文件、原 PE 反汇编、当前进程的只读现场及 SDL 对应版本源码定位；没有启动、关闭或重启游戏，没有注入验证、发送输入、运行测试、测试脚本或断言。

## 当前现场

Windows PID `368`，Linux 宿主 PID `29869`，游戏基址 `00400000`，Adapter 基址 `77470000`。加载的旧正式 Adapter 为 `9b52deb4fe68fcbb38edad761e89b5ba5b823eb9b4c90fa1e66326c7966fd6cc`，与本轮替换前磁盘文件一致。

原生等待栈包含 `D12B4`，外层为 `FC8D0` 装备防护统计页、`48EF0` 的调用返回 `48FF9`、装备检查入口 `58E30` 的返回 `58EA5` 及主循环返回 `17DAFF`。`FC8D0` 的实际返回地址已被既有 CALL Hook 的驻留 After 桥替换，未把桥地址当作原生调用者；依据保留的原生 EBP 链及外层返回识别页面。

| 原生对象 | 只读现场 |
| --- | --- |
| 主画布 `61BBB10` | 地址 `0BD64878`；1920×1440，pitch 7680，32 位 RGB888，未锁定，完整裁剪区。 |
| 首背景 `A1C2014` | 地址 `0BD64C68`；相同尺寸与格式，仍保留 HUD、消息与地图加载进度框。 |
| 第二背景 `A1BBD24` | 地址 `0BD64EE8`；相同尺寸与格式，仍保留 HUD。 |
| 菜单缓存 `A1C1CE0` | 地址 `0BD6CBD8`；相同尺寸与格式，已保存棕色损坏页面。 |
| 菜单状态 | 原生 9 条 `TEXTSPOT` 动作记录，当前选择 0；没有把这些内部标识翻译。 |
| 原生绘制状态 | `61BBA5C=0`、`61BBCD8=0`；语言重建 pending/rebuilding 均为 0。 |
| 防护图边界色 `619F95C` | `00342A21`；这是原页面在 `FC9CD` 写入的值。 |

为区分上传故障与已有画布损坏，在代理进程外部只读导出了一次主画布及四个相关原生表面的诊断图，位于本地 `build/analysis/blank-screen-20261204/native-*.png`。主画布与用户截图一致，菜单缓存同样损坏，而首、第二背景仍有原生 HUD。这是本次故障现场取证，没有向 Mod 添加 SDL/逐像素观察器、扫描循环、绘制贡献记录或像素重放，也没有在发布后采图验收。截图和缓存不能证明存档数据已经丢失，本轮不改写存档。

## 静态原因

原 `FC8D0` 的完整构建在 `FC936`、`FC94A` 调用 `112980`，先绘制 `armour_black.png`，再绘制 `armour.png`。两者均为 200×302 的调色板 PNG，各自带透明索引；不是普通真彩色图片。`112260` 读取原生图片、位置和尺寸，在 `11234A` 通过原 `SDL_UpperBlit` 复制到主画布，并在 `112354` 释放图片。

本机 `SDL2_image.dll` 文件版本为2.0.0.0，SHA-256 为 `89f73cfd0df29edb8e92420311f4abaaa14a5f96cf82ca2df2f4169996ec7079`，导入 libpng16 的 PLTE、tRNS 等接口。对应官方 [`IMG_png.c`](https://github.com/libsdl-org/SDL_image/blob/release-2.0.0/IMG_png.c#L399-L468) 对单一透明索引保留调色板并设置色键，只有多透明索引或半透明才展开为完整 alpha；因此不能仅因 PNG 支持透明就把这两个输入当成 RGBA 表面。两张资源 SHA-256 分别为 `889eb912ff12e7517f047d67759e8a66328eee329f8ee196e7223e27ba142f11`、`f86970ce840e51a0c20e1cb434757a9029a15b3e93d0fd1ff95e9033ee1da2ac`。

旧 `modules/adapter/scoped_api.cpp::blit` 在目标密度变化时直接把这次复制交给 `SDL_UpperBlitScaled`。本机 `SDL2.dll` 文件版本为 **2.30.0.0**，SHA-256 为 `3078a42c9b672a970a30a9bf070617a2dd676a94798ec6d5bd221caadc28a397`。对应官方实现的路径为：

1. [`SDL_surface.c::SDL_PrivateLowerBlitScaled`](https://github.com/libsdl-org/SDL/blob/release-2.30.0/src/video/SDL_surface.c#L901-L923) 设置 `SDL_COPY_NEAREST`；调色板来源进入普通 LowerBlit。
2. [`SDL_blit_1.c::SDL_CalculateBlit1`](https://github.com/libsdl-org/SDL/blob/release-2.30.0/src/video/SDL_blit_1.c#L487-L514) 不接受该缩放标志，无法选出 8 位调色板复制函数。
3. [`SDL_blit.c::SDL_CalculateBlit`](https://github.com/libsdl-org/SDL/blob/release-2.30.0/src/video/SDL_blit.c#L219-L262) 的通用慢路径排除调色板格式，最终返回不支持的复制组合。

因此，旧适配没有把人体图片画入高清主画布。之后 `FC98F` 读取原生边界色，`FC5A0` 根据原身体部位和防护等级调用 `1144A0`。原填色依靠已经绘入的轮廓与颜色封闭区域；轮廓缺失后，其邻域扩展可进入背景、文字与其它面板，最后 `D1120` 又把损坏内容保存到真实菜单缓存。这解释了整屏覆盖及旧信息消失，超出了单条文字漏译的范围。

该链由原 PE、实际资源格式、SDL 对应版本源码和损坏的原生缓存共同确定。本次没有保存故障发生当刻每次 SDL 调用的返回值，不把官方错误分支的返回码说成运行时已采集结果；没有运行修正版来复现或测量。

## 源码修正

`modules/adapter/scoped_api.cpp:174` 保留本次原生复制已经计算的源／目标矩形。尺寸相同时仍执行原普通复制；确实需要缩放且来源为调色板时，先调用游戏已有 SDL 的 `SDL_ConvertSurfaceFormat(..., RGBA32, 0)`，再立即执行同一次缩放复制，随后释放转换结果。调色板、透明键、透明度与调制由 SDL 的格式转换接口处理，原始图片及其释放仍归原调用者。

这是确定来源格式所需的转换步骤，不是复制失败后的重试或备用绘制。转换失败直接返回 SDL 错误含义，没有添加跳过填色、替代图片、裁剪填色区域、限制遍历深度、原文字形回退或另一套 UI。临时转换面仅用于当次复制，不保存文本、布局、UI 位置或页面缓存，不进入持久元数据或热交接状态。

`scoped_api.h::NativeSdl` 提供转换和释放入口，Windows `native_targets.cpp:405` 绑定实际导出。共用接口的 Linux 绑定 `src/linux/native_targets.cpp:386` 同步调整；本批只编译、发布 Windows Adapter，没有交付 Linux ELF。

原生资源、动作、统计计算、身体部位、防护分级及菜单输入保持原值。原生填色调用、菜单保存、上传和呈现仍走既有原入口。本轮未新增 Hook，也未改变驻留 ABI、HDA8 或 NGT2 状态格式。当前页面沿已有装备页完整原生重建入口消费新模块；没有代理发送刷新按键或直接改写画布。

编译后的 `scoped::blit` 只读反汇编位于本地 `build/analysis/blank-screen-20261204/scoped-blit-compiled.asm`：`669A03F5..669A0783`。新增分支从 `669A06DD` 检查 palette，`669A0706` 调用转换，成功后调用同一次 scaled blit 和 FreeSurface；没有运行此产物作验证。

## 既有所有权待整改

| 文件、位置 | 影响与状态 |
| --- | --- |
| `modules/adapter/native_targets.cpp:30`、`promote/replace_surface` | 仍替换、放大原生目标，真实原生高清文字接口尚未确认；本轮格式转换修正不使整条目标管理路径合规，待整改。 |
| `modules/adapter/native_parent_cache_language.inc:1`、`native_hud_language.inc::rebuild` | 既有父页重建仍依赖 Mod 留存页面状态；本轮未新建页面内容或重放序列，原问题仍待整改。 |
| `modules/adapter/native_footer_component.cpp:58` | 既有署名位置由 Mod 自行计算，待整改。 |

## 编译与正式发布

四个产品源码文件保存后，通过根统一队列提交一次配置、一次增量构建与兼容热发布；所属批次结束前未继续修改这四个源码文件：

```powershell
.toolchains/powershell/pwsh -NoLogo -NoProfile -NonInteractive -File ./build.ps1 -Toolchain MinGW -Module adapter -Reload -TargetPid 368 -WinePrefix '/home/lulika/.local/share/Steam/steamapps/compatdata/2735482958/pfx' -WinePath '/home/lulika/.local/share/Steam/steamapps/common/Proton - Experimental/files/bin/wine'
```

| 项目 | 正式回执 |
| --- | --- |
| 请求 | `b20783ceb9cd40cfa1e54cfdd894e3c2` |
| 批次 | `eaf082b81429494fb1b3424e902d2368` |
| 请求结果 | `build/.compile-queue/results/b20783ceb9cd40cfa1e54cfdd894e3c2.json`，`Success=true`、`PublishRequested=true`、`ReloadRequested=true`。 |
| 完整日志 | `build/.compile-queue/batches/eaf082b81429494fb1b3424e902d2368.log`，共257行，已读取；只重编 scoped_api、native_targets 并链接 Adapter。 |
| 编译诊断 | `GetProcAddress` 到具体函数类型转换的既有警告类别，本次新增转换入口同类；无编译错误。 |
| 发布事务 | `fbee36771f4d4ce9a0503317ebd111eb`，本地15:33:51完成。 |
| 发布结果 | `build/mingw-x86/stage/fbee36771f4d4ce9a0503317ebd111eb/publication-result.json`，`success=true`、`runtime_requested=true`、`applied=true`。 |
| 正式替换 | `package/modules/urwcn_adapter.dll` 与 `package/release.json`，构建时间仍为同小时 `2026.12.04.15`。 |
| 旧件回收 | `回收/20261204-153350-fbee36771f4d4ce9a0503317ebd111eb/package/`，旧两件先归档并保留原相对路径。 |
| 新 Adapter SHA-256 | `99ff8480c705dd1f8e8bf954a57aa3e9b72c051624fb73465492866acf995123`，构建输出、正式文件、清单及 Applied 回执一致。 |
| 旧 Adapter SHA-256 | `9b52deb4fe68fcbb38edad761e89b5ba5b823eb9b4c90fa1e66326c7966fd6cc`，与故障现场加载文件一致。 |
| 运行中交接 | Windows PID368，先 `ReadyToPublish`，再 `Applied ... adapter:99ff8480c705dd1f8e8bf954a57aa3e9b72c051624fb73465492866acf995123:2`。 |

源码修改、Windows 产物编译、正常 `package/` 正式发布及当前进程兼容交接均完成，无需重启。未更新既有分发 ZIP，未改写玩家存档；Applied 证明模块交接，不代表代理完成画面验收。用户现场视觉结果仍待用户确认。
