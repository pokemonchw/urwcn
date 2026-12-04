# 消息继续按钮漏译

2026-12-04，用户截图 `codex-clipboard-cbe5079f-78fb-4ac0-aab5-0e78344d6198.png` 显示 `Press [SPACE] to continue`。本轮按磁盘 Windows x86 3.89.1 PE 的只读反汇编、既有完整反编译与当前源码定位；没有启动游戏、注入验证、模拟输入、运行测试、创建测试脚本或写断言。

## 原生边界与覆盖原因

磁盘 `/home/lulika/.local/share/Steam/steamapps/common/UnRealWorld/urw.exe` 的 SHA-256 为 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`。反汇编见 [原生按钮调用](20261204-message-continue-button.asm)，完整函数已在本地 `build/analysis/requirement-window-helpers-20261204.c::FUN_004f5b00` 提取。以下地址为 VA，源码 Hook 使用 RVA。

`4F5B8C` 比较原生消息计数与100；`4F5B9D` 选择 `005A9DA4` 的完整继续标签，`4F5BA4` 选择 `005A9DCC` 的完整查看更多／跳过标签，两路在 `4F5BA9 → 514680` 共用原生按钮绘制。随后原函数重置计数、呈现、等待输入及处理缓存；空格、ESC及鼠标等原判断保持。

`modules/adapter/windows_message_display.inc:32` 已在该 CALL 中选择 `message.continue`／`message.more`，解析、编码并借给原生按钮。正式词库已有“按 [空格] 继续”及“[空格] 查看后续 -- [ESC] 跳过”，本次不修改词库。`at<char>(1A9D94)` 经 `windows_build::rdata_rva` 和 `windows_3891_rdata.inc::shifted_rvas` 映射为当前 `1A9DA4`，原地址比较正确；不能把它误认成漏译原因。

覆盖路径位于 `modules/adapter/module.cpp::dispatch` 的调用顺序：`native_component_binding::begin_event`（`:480`）先保存本次英文输入，`windows_message_display::dispatch` 再借入中文；存在当前原生根且进入通用组件构建时，最后的 `native_component_binding::finish_event → construct` 在 `:296` 为 `114680` 创建独立 Button，并按先前英文来源重新准备文字。`construct` 在 `:370` 将 `prepared.fragments.front()` 再写回同一个 `event.arguments[0]`，覆盖已借入的中文。因此单独拥有正确词库和翻译钩子不足以让此按钮显示中文。该判断来自静态调用链，没有操作现场来确认截图当次执行轨迹；先前仅从翻译钩子存在就推断该调用已经闭合的记录不成立。

## 修改与所有权

`modules/adapter/native_component_binding.cpp::finish_event` 现在按已确认的 `F5BA9 → 114680` 调用身份，停止为此完整原生按钮创建第二个留存组件。既有翻译借用原样进入原生 CALL；不新增字段、坐标、快照、像素跟踪、延迟绘制、保护或回退分支。原 `plain_button` 作用域继续接入 `native_button.h::width/character/advance` 及即时字形绘制，完整中文编码、按钮尺寸与字符推进沿既有度量边界工作。翻译不可用时仍由该调用既有的、用户授权的完整原文路径处理。

本轮没有主动重建已经绘出的按钮，也没有改变等待输入；Applied 只代表模块交接，当前缓存像素何时更新由原生后续构建决定。

| 现有文件与位置 | 影响与待整改状态 |
| --- | --- |
| `native_component_binding.cpp::construct`、`native_component_model.cpp`、`native_ui_scene.cpp` | 通用路径仍留存其他组件的文字来源与位置并支持独立重建，待整改。本轮仅撤除此原生分页按钮的新组件登记；先前已登记的组件不会据此自动证明清除或合规。 |
| `native_targets.cpp:311` 的 `replace_surface`、`:465` 的 `promote` | 仍由 Mod 替换／放大原生表面，独立的真实原生高清目标接口尚未确认，待整改；本次不新增或宣称解决。 |
| `native_message_flow.cpp::snapshot`、`native_hud_language.inc::rebuild` | 既有消息快照与 HUD 重建仍待整改；本轮不增加或主动触发这些流程。 |

## 交付

源码修改保存后，通过项目根统一队列提交；所属批次结束前没有继续修改产品源码：

```powershell
.toolchains/powershell/pwsh -NoLogo -NoProfile -NonInteractive -File ./build.ps1 -Toolchain MinGW -Module adapter -Reload -TargetPid 368 -WinePrefix '/home/lulika/.local/share/Steam/steamapps/compatdata/2735482958/pfx' -WinePath '/home/lulika/.local/share/Steam/steamapps/common/Proton - Experimental/files/bin/wine'
```

| 项目 | 回执 |
| --- | --- |
| 请求／批次 | `47f8c6ca5a504315b027788ba7e0e233` ／ `519192f4c12b44dfa543c1f60c979d96` |
| 请求结果 | `build/.compile-queue/results/47f8c6ca5a504315b027788ba7e0e233.json`，已完整读取；`Success=true`、`PublishRequested=true`、`ReloadRequested=true`。 |
| 批次日志 | `build/.compile-queue/batches/519192f4c12b44dfa543c1f60c979d96.log`，已完整读取；一次配置、一次增量编译／链接，无本批编译诊断。 |
| 正式发布 | 事务 `e8d161da02964d819a50d44ea9824504`；`build/mingw-x86/stage/e8d161da02964d819a50d44ea9824504/publication-result.json` 已完整读取，`success=true`。 |
| 正式文件 | `package/modules/urwcn_adapter.dll`、`package/release.json`；词库不变。 |
| 旧件回收 | `回收/20261204-155657-e8d161da02964d819a50d44ea9824504/package/`，两件旧文件先移入，再写入新文件；保持原相对路径。 |
| Adapter SHA-256 | `63bb0aeba96b2f7028919656351a2eb5030d3de19a09bd771ae4ba287fc80cbd`；构建输出、正式文件、正式清单和 Applied 回执一致。回收的旧 Adapter 为 `1ec63195f7d275cf8bab6aba01bce027a409838c9944c514444db266fd57f99a`。 |
| 运行中交接 | 当前 Windows PID368 返回 `ReadyToPublish`，随后 Adapter 第5代 `Applied`；没有要求退出、重启或发送界面输入。 |

源码修正、Windows 产物编译、正常 `package/` 正式发布和运行中模块交接均完成；没有建立平行运行包。未启动游戏、运行产物或测试来验证；当前按钮像素及上述既有待整改边界不能由 Applied 回执视为已经验收。
