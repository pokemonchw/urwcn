# 地名第二行释义被原英文覆盖

2026-12-04，用户截图 `codex-clipboard-36a209f9-e4f8-4047-8a0a-5899ea3b8e37.png` 与局部图 `codex-clipboard-cd093644-6318-46e3-a867-fb602043aa2e.png` 显示顶部 `Aitokolkka` 下的第二行仍为 `"True corner"`，底部同一地点已显示“真角”。本轮使用磁盘 PE、既有原生反编译记录与当前源码作静态定位；没有启动或操作游戏、注入验证、运行测试、创建测试或写断言。

## 原生输入及覆盖路径

当前 Windows x86 3.89.1 `/home/lulika/.local/share/Steam/steamapps/common/UnRealWorld/urw.exe` SHA-256 为 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`。下述地址为 VA，Hook 使用 RVA；本轮只读指令提取见 [释义调用反汇编](20261204-hud-place-gloss-overwrite.asm)，原生函数和语义来源见 [HUD 地点静态记录](20261204-hud-location-native-branches.md) 及 [居中段落度量边界](world-hud-static.txt)。

`49018B → 48E3D0` 以语言参数1获取当次地点释义，`490190..4901AB` 将返回值复制到 `[EBP-1A8h]`；`490209` 依据它的实际长度决定是否显示。非空时，`49021E` 使用原格式加双引号，写入 `[EBP-D8h]`，`490270 → 50E910` 消费这个完整输入。原生坐标、颜色、宽度、无描边样式、空值判断与缓存构建流程保持。第一行原地名由另一处 `4901EA → 50E910` 消费。

正式 `package/catalog/zh-CN/messages.tsv` 已有 `message.value.conversation.place.5472756520636f726e6572` 及其小写开头键，值均为“真角”；此次无需新增词条。`windows_message_geography.inc` 已在当次 `4A8F50` 分支区分生成释义和原生具名地点，`windows_message_transfers.inc::hud_place_gloss_copy` 在原复制边界传递该语义来源。`module.cpp::bind_hud_place_gloss` 在 `490270` 投影此来源、保留完整引号并编码，借给原生段落；翻译不可用时保留该次原生完整显示输入，沿用用户授权的原文显示路径。

遗漏发生在其后的重复组件构建：`module.cpp::dispatch` 先执行 `native_component_binding::begin_event`，保存英文调用输入，再执行 `dispatch_native → dispatch_hud → bind_hud_place_gloss` 借入中文。该专用入口没有登记留存字段语义；随后 `native_component_binding::finish_event` 在存在当前原生根时进入 `construct`，按 `10E910` 分支创建 `CenteredTextInputs`，用先前英文来源重新 `prepare`，最终将 `prepared.fragments.front()` 写回 `event.arguments[1]`，覆盖已借入的中文。此为源码调用顺序及静态指令结论，不宣称已跟踪截图当次执行。

## 修改与所有权

`modules/adapter/native_component_binding.cpp::finish_event` 对 Windows 3.89.1 已确认的 `90270 → 10E910` 停止独立留存组件登记，让专用入口的完整译文直接进入原生 CALL。没有添加页面字段、位置、行槽、绘制快照、像素扫描、延迟重放、保护或回退逻辑，也没有改动第一行地名或内部英文数据。

原 `hud_centered` 作用域继续覆盖 `10E9FB` 的换行宽度、`10EA74/10EAF8` 的居中度量以及 `10EA95/10EB19 → 10E5A0` 的即时字形绘制。游戏段落据中文度量完成分行、居中和行推进，已有编码及 Mod 字形路径消费相同输入。原生管理已经绘出的像素及后续缓存；本轮不主动重建面板，模块 Applied 不能作为当前像素已刷新的证明。

| 既有文件与位置 | 影响及待整改状态 |
| --- | --- |
| `native_component_binding.cpp::construct`、`native_component_model.cpp`、`native_ui_scene.cpp` | 其他调用仍留存文字和位置并支持独立重建，违反原生 UI 所有权要求，待整改。本次只撤销此释义调用的新组件登记，不证明先前留存组件已自动清除。 |
| `native_targets.cpp::replace_surface/promote`、`hud_native.inc::hud_target_entry` | 仍由 Mod 替换或放大原生表面，真实原生高清目标接口尚未确认，待整改；本次没有补造高清路径。 |
| `native_hud_language.inc::rebuild/location_cache` | 既有 HUD 状态留存与重建流程仍待整改；本次不主动触发重建。 |
| `hud_native.inc::hud_center_calls` 未接入 `4901EA` | 第一行原地名的独立完整 Unicode 度量／绘制仍待确认；本次仅修正用户指出的第二行。 |

## 交付状态

源码保存后提交根统一队列，所属批次完成前没有继续修改本请求产品源码。当前游戏的 Windows PID364 来自 `package/launcher.log` 的 `20261204-080853` 启动记录，与只读进程枚举的宿主 PID78276、16:08:52 启动时间及同一 Wine prefix 对应；没有代理启动游戏。命令为：

```powershell
.toolchains/powershell/pwsh -NoLogo -NoProfile -NonInteractive -File ./build.ps1 -Toolchain MinGW -Module adapter -Reload -TargetPid 364 -WinePrefix '/home/lulika/.local/share/Steam/steamapps/compatdata/2735482958/pfx' -WinePath '/home/lulika/.local/share/Steam/steamapps/common/Proton - Experimental/files/bin/wine'
```

| 项目 | 回执 |
| --- | --- |
| 请求／批次 | `ff81714294704877bc8eca9fae198422` ／ `5a4c2d83ac22461e9283e1be6dcc1835`。 |
| 请求结果 | `build/.compile-queue/results/ff81714294704877bc8eca9fae198422.json` 已完整读取，`Success=true`、`PublishRequested=true`、`ReloadRequested=true`。 |
| 批次日志 | `build/.compile-queue/batches/5a4c2d83ac22461e9283e1be6dcc1835.log` 已完整读取；一次配置、一次增量构建，仅重编 `native_component_binding.cpp` 并链接 Adapter，无本批编译警告。 |
| 正式发布 | 事务 `29a917063971423aadd3a07c079964f2`；`build/mingw-x86/stage/29a917063971423aadd3a07c079964f2/publication-result.json` 已完整读取，`success=true`。 |
| 正式文件 | `package/modules/urwcn_adapter.dll`、`package/metadata/build-hour.txt`、`package/release.json`；词库没有变化。 |
| 旧件回收 | 旧三件先移入 `回收/20261204-161349-29a917063971423aadd3a07c079964f2/package/`，保留原相对路径，再写入新件；已只读确认。 |
| Adapter SHA-256 | 构建产物、正式文件、发布清单及 Applied 回执均为 `9f6f9034511bf95bac656c52b8ad923a7dd63c26deac21f28c60f091cdbebbee`；回收的旧 Adapter 为 `63bb0aeba96b2f7028919656351a2eb5030d3de19a09bd771ae4ba287fc80cbd`。 |
| 运行中交接 | Windows PID364 先返回 `ReadyToPublish`，提交后返回 Adapter 第2代 `Applied`，`applied=true`；无需退出或重启，没有代理发送界面输入。 |

源码修正、Windows 编译、正常 `package/` 正式发布与兼容模块交接均已完成，没有平行运行包。未运行游戏或测试来验证；当前已缓存画面等待原生后续重绘，Applied 只证明模块交接，不代表画面验收或上述待整改边界已完成。
