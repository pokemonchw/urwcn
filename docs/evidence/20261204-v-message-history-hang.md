# V 打开消息日志时卡死：历史语法重复解析

2026-12-04，Asia/Shanghai。用户最初提供玩家电脑 Alt+Tab 后无响应的截图，随后明确补充“按 v 直接卡死，本机已复现”。本次采用用户复现后已经写入磁盘的完整转储、原 PE 反汇编、对应正式 DLL 符号表和源码进行离线定位。没有再次复现、按键、启动或重启游戏、注入运行进程、运行测试或新增测试用例、断言。

## 现场与已确认边界

- 完整转储：`package/crashes/20261204-070216-627-p364-t368-1/process.dmp`，本地时间 15:02:16，Windows PID 364、主线程 368。外部报告记录 `exception_code=0x80000101`、退出码 1；本记录不把该退出事件本身解释为原始卡死原因。
- 游戏 SHA-256：`c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`，Windows x86 3.89.1。
- 当时 Adapter SHA-256：`bb676fb0e8f154e93f3beaa3c6c107edba0342c0f5748b0441cff47db0362ddc`，与转储附带清单、当前磁盘 DLL 一致。加载基址 `77470000`，首选基址 `66880000`。
- 主线程当前 PC 为 `775B7D36`，对应 Adapter RVA `147D36`、`std::string::_M_data()+0xE`。不能单凭这一条字符串指令断言锁等待或字符串内存损坏。
- 完整 EBP 链及实参摘要保存于本地分析产物 `build/analysis/v-history-hang-20261204.json`。C++ 函数有栈对齐序言；实参从序言保存的原始参数指针读取，未把对齐后 `EBP+8` 直接当作实参。

以下均为本次主线程实际栈帧，地址是当时加载 VA；原游戏指令使用基址 `400000`：

| 现场地址 | 已确认函数或输入 |
| --- | --- |
| `57DA6C` | `57DA67 CALL 4FE2B0` 的返回地址，原生消息日志页 |
| `7750C68B` | `windows_message_log::dispatch + 114`，日志记录宽度分支 |
| `774EDC71` | `windows_message_history::source + AF` |
| `774ED538` | 历史 `h` 规则 `{0}`，槽类型 `w` |
| `774ED538` | 历史 `w` 规则 `{0}`，槽类型 `i` |
| `774ECF68` | `parse_history(..., 'i', ...)` 转入记录物品词法 |
| `774EEB4B` | `windows_combat_declarations::lexical + 49A` |
| `7751812B / 77518365` | `windows_conversation_sources::match` 解析及回溯 |

原生 Hook `native_generic_menu_language::history_line_width` 位于 RVA `FE5F8`；`windows_message_log::dispatch` 读取当次 `ESP+950` 的原文，解析之后才返回原生宽度比较。转储实际原文为：

```text
As you explore the wilderness a settlement comes into view up ahead!
```

同一栈继续出现这一整句及以下前缀的 `item / i` 解析：`As you explore the wilderness a settlement comes into view`、`As you explore the wilderness a settlement comes`、`As you explore the wilderness a settlement`、`As you explore the wilderness`、`As you explore the`、`As you explore`、`As you`。各层反复尝试 `{0} {1}`、槽类型 `ii`；最内层正在尝试 `dead big {0} the {1}`。

## 根因与修改

`windows_conversation_forms.inc:1844,2061,2451,2463` 有四条 `{0} {1}`、`ii` 的物品组合规则，分别属于原记录中已经提取的组合词域。`windows_combat_declarations::lexical` 将各条规则交给同一递归匹配器，匹配器在完整结构候选产生后才逐项解析实参。普通历史整句经过 `h → w → i` 的既有宽泛候选后，会在不同规则、不同分割位置重复解析相同且不匹配的前缀。没有任何子问题结果复用，失败输入的分支数量随词数产生组合式增长，主线程因而长时间不能回到原生事件循环。该结论来自实际栈中原文、产生式、重复前缀与源码调用关系，不是运行修正版所得。

本次保留规则顺序、原文与词域、变量重用约束、中文参数次序、完整匹配条件和原有成功／失败含义，修改两处算法：

1. `windows_message_history.inc` 为一次同步解析建立临时结果表，以**解析域、槽类型、完整原文片段**作为键，记录已经计算完成的成功和失败结果。历史消息、历史对话／地理、历史物品三个域分别登记；嵌套调用共享当次结果表。失败不再重复展开相同子问题，成功结果继续使用同一个中性来源表达式。根调用结束立即释放全部结果，不跨记录、页面、语言切换或热交接保存。
2. `windows_conversation_sources.inc::match` 对“最后一个变量、后缀为空”的结构直接取完整剩余输入。较短终点必然无法满足后续 `position == input.size()`，因此原先逐字枚举这些失败终点没有语义作用；中间变量和非空分隔符仍保持原匹配顺序。

`windows_combat_declarations.inc::lexical` 及声明解析入口接入同一次会话。只缓存完成的语义计算，没有新增正在计算标记、递归深度上限、超时、跳句、原文替代分支或其他保护／回退逻辑；既有翻译失败显示原文的授权路径保持原义。成功文本按值复制离开临时结果表，不借用表内存。

该结果表不是 UI 或绘制缓存：不保存译文、像素、位置、剪裁、样式、窗口、行槽或显示贡献序列。没有新增 Hook、重放、原生字段、保存格式或 ABI/schema 字段；原生输入、记录顺序、宽度比较、换行、分页、绘制、表面及纹理生命周期继续使用原入口。此次对共享匹配器的终点修改仅消去不可能成功的结构候选，不改变其接受的完整文本。

## 范围与既有待整改项

本次证据直接确认 V 消息日志的阻塞路径。最初玩家的 Alt+Tab 卡死尚无该现场转储，不能据此次相同外观认定同根或宣称已经修复全部焦点切换问题。没有对修正版进行计时、运行或画面验收。

按根 `AGENTS.md` 继续明确记录既有 UI 所有权问题：

| 文件、位置 | 影响与状态 |
| --- | --- |
| `modules/adapter/native_targets.cpp:30` 及 `promote/replace_surface` | 仍有未经原生高清文字边界确认的目标替换／放大路径，源码已标记，待整改；本次语义解析修正不使其合规。 |
| `modules/adapter/native_footer_component.cpp:58` | `paint_text` 自行测量署名并计算新增文字／图案位置，属于既有 Mod 布局，待整改。 |
| `docs/design.md:196` | 历史 `DisplayPlan` 段落仍在，文件开头已撤销其指导效力，文档残留待清理。 |

## 源码、编译与正式发布

三处产品源码已完成修改并静态阅读。通过根统一队列仅构建 Adapter 并显式发布到正常 `package/modules/urwcn_adapter.dll`：

```powershell
.toolchains/powershell/pwsh -NoProfile -File ./build.ps1 -Toolchain MinGW -Module adapter -Publish
```

提交时本机没有运行中的 `urw.exe`，因此本批不使用 Reload、不启动游戏。一次配置、一次增量构建完成，编译诊断为既有函数指针转换、extern 初始化、未使用函数和缩进警告，本次新增代码没有编译诊断。以下请求结果、完整批次日志、发布结果与旧文件归档均已读取：

| 项目 | 实际结果 |
| --- | --- |
| 请求 | `c2b2a19866914ee5b8cb9b01f2bdac7a` |
| 批次 | `7922ac1abeec451ab92c81b06b3c1ffc` |
| 请求结果 | `build/.compile-queue/results/c2b2a19866914ee5b8cb9b01f2bdac7a.json`：`Success=true`、`PublishRequested=true`、`ReloadRequested=false` |
| 完整日志 | `build/.compile-queue/batches/7922ac1abeec451ab92c81b06b3c1ffc.log` |
| 发布事务 | `78ffdac5de2343e2897628d8418478b9`，15:08:48 完成 |
| 发布结果 | `build/mingw-x86/stage/78ffdac5de2343e2897628d8418478b9/publication-result.json`：`success=true`、`runtime_requested=false` |
| 正式替换 | `package/modules/urwcn_adapter.dll`、`package/metadata/build-hour.txt`、`package/release.json` |
| 旧件回收 | `回收/20261204-150848-78ffdac5de2343e2897628d8418478b9/package/`，三件均保留原相对路径 |
| 构建时间标识 | `2026.12.04.15` |
| 正式 Adapter SHA-256 | `9b52deb4fe68fcbb38edad761e89b5ba5b823eb9b4c90fa1e66326c7966fd6cc`，与构建产物一致 |
| 归档旧 Adapter SHA-256 | `bb676fb0e8f154e93f3beaa3c6c107edba0342c0f5748b0441cff47db0362ddc`，与故障现场一致 |

源码修改、产物编译和本机正式文件发布均已完成。没有运行中 Applied 回执，也没有更新玩家电脑或重打此前的分发 ZIP。正常根 `urwcn_launcher.exe` 后续使用这份正式包；本次没有运行启动器、游戏、解析器或测试，没有实际计时或画面验收。
