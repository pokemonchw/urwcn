# 消息日志页漏译

## 2026-12-09 后台翻译

参照本机 dfcn 的 `src/native_announcement_log_translation_service.inc`，使用常驻翻译线程、按完整原文去重的任务队列以及已完成译文缓存。工作线程复用历史语法和消息词库键规则，对 Catalog 导出的同代词条快照查询。它们只读取已经复制的文本和词条。原生输入等待期间检查当前环形记录的翻译进度。词库换代清理旧结果，Adapter 退役时等待工作线程退出。

`4FEB77` 进入原生菜单等待时提交现有环形记录，队列优先取靠近日志页末端的记录。`4FE320` 固定本次原生构建可用的译文版本，`4FE5F8` 和 `4FE86E` 使用同一版本度量和绘制。第一遍可直接显示原文。当前批次完成且实际有译文变化时，`4D1D69 → 4D2083` 返回原生无按键结果，`4D12B4 → 4D19B3` 经原菜单退出路径回到 `4FEB94 → 4FE320`。原生日志按当前页码和按钮选择重新读入并测量，继续负责换行、分页和显示缓存。词库无译文的记录保留原文，并且不会单独触发重绘。

既有问题仍待整改。`modules/adapter/native_text_edit_language.inc::history` 在备注编辑器的语言切换中借用另一个原生帧重建，影响编辑界面当前页的原生所有权。`modules/adapter/native_targets.cpp::promote/replace_surface` 仍涉及未经确认的高清输出目标和表面放大。

源码修改后，统一队列成功编译 Adapter、Catalog 和 Semantic。请求 `4ad53bf139df4b2fa18bfb7cf9e28e0e`，批次 `a55dd055aa904c1fb3465b68e44470e1`。事务 `0f514e72cc004346aafd103cd04a448b` 正式替换 Adapter、Semantic 和发布清单，旧件归档至 `回收/20261209-184811-0f514e72cc004346aafd103cd04a448b/`。Windows PID 368 返回 `Applied`，模块代数为 Adapter 4、Catalog 3、Semantic 2。编译保留既有警告，未启动或操作游戏、未运行测试，画面与响应时间未作运行验收。[请求结果](../../build/.compile-queue/results/4ad53bf139df4b2fa18bfb7cf9e28e0e.json) · [批次日志](../../build/.compile-queue/batches/a55dd055aa904c1fb3465b68e44470e1.log) · [发布回执](../../build/mingw-x86/stage/0f514e72cc004346aafd103cd04a448b/publication-result.json)

## 原始修订记录

2026-11-11，用户截图 `codex-clipboard-84ecae4d-7545-4d7d-a377-369ef6ac1c0a.png`。对象为 Windows x86《不真实的世界》3.89.1 / Steam Build 26139145；原 PE SHA-256 为 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`。下文地址为 RVA，附带指令和调用清单使用 VA，基址 `00400000`。

后续审查补正：下文“实际输出密度”只是当时的实现描述，不证明游戏提供了可供中文字形使用的原生高清目标；`native_targets.cpp::promote/replace_surface` 替换并放大软件表面的现状仍待整改。消息界面相关的 `native_message_flow.cpp::append/snapshot/paint` 保存页面文字与分页状态并重放，以及 `native_parent_cache_language.inc` 管理缓存重建，也不符合当前原生 UI 所有权要求。日志页自身的语言重建与一／二行缓存限制仍须依据当前代码及原生生命周期继续核查，不能因为下文编译或发布回执认定这些问题已解决。具体位置及反编译证据见 `20261111-conversation-all-text.md` 与 `20261203-trade-suggestion-native.md`。

## 原生来源与缺口

- [页面与文件读取原指令](20261111-message-log-native.asm)、[调用指令清单](20261111-message-log-calls.tsv)均从磁盘 PE 提取，没有运行游戏。复用只读 `GameTaskDecompile.java`，在既有 `inventory3891/urw.exe` 工程以 `-readOnly -noanalysis` 提取完整 `FE2B0` 与段落组件；完整 C 和 Ghidra 日志在 `build/analysis/message-log-20261111/`，退出码0，数据库修改已丢弃。
- `F6280` 将英文消息写入角色自己的 `msglog.txt`。既有 `windows_messages.inc` 在写入边界保持英文，并按原 `F6510` 规则去除首字节颜色标记、全部 `@` 和原循环跳过的第二个空格。历史文件未持有原消息的结构化格式实参。
- `FE2B0` 自己读文件、拆分 `| ` 两侧元数据和正文，维护70条原生环形记录；`D4280` 明确去掉 CR/LF。正文数组为 `61A9DB0`，记录步长1024；这些是原生英文数据，不是 Mod 行槽。
- 旧 `native_generic_menu_language.inc` 已安装 `FE5F8/FE86E/FE9BB/FEA3C` 四个接入点，但正文解析、段落和计数分派直接返回，宽度只度量原英文，因此屏幕消息汉化没有覆盖历史查看器。
- 截图中的五种不同正文均有静态来源：聚落发现句已有带颜色标记的字面量译文；图块重载前后已有完整字面量译文；两种帮助菜单回显为原 `1002B0` 的标题、分隔符及选项组合。六行中“设置选项”重复两次。

## 源码与词库

`windows_message_log.inc` 接入原组件：

| 原生位置 | 目标与用途 |
| --- | --- |
| `FE478` | `116270`，标题“消息日志” |
| `FE86E` | `162300`，当前原生记录完整正文 |
| `FE9BB` | `10EB40`，原段落绘制 |
| `FE5F8` | 原 `strlen*8` 度量操作数，后续原 `FE601` 比较与一/二行标志不变 |
| `FEA0B` | 原 `sprintf` 的计数格式，三个原整数实参不变 |
| `FEA3C` | 原完整计数字符串绘制 |
| `FEB38/FEB66` | 原 `CFAF0` 的退出、添加备注按钮，键帽与动作不变 |
| `FEC95` | 原备注输入说明 |

前述四个既有 Hook 保留原 ID、安装位置及字节；generic_menu 交给新消费者处理两个阶段，没有重复安装。其余新增文字接入点均为完整 CALL。标题、正文、计数和提示由原组件同步绘入原目标，使用既有双字节传输、完整字符分词、中文字宽、游标推进及实际输出密度接口。原控件、换行、行距、翻页、背景和缓存仍由游戏管理。新增绘制调用以同步 `begin_native_owner/end_native_owner` 避免登记为另一套位置组件集合。

`translations/build-message-catalog.ps1 -ExistingLiterals` 从已核实的中性 `message.literal.*` 来源派生历史正文身份；其处理与原 `F6510` 的确切正文规则一致，不解析或猜测动态句式。新增 `values.message-log.zh-CN.tsv` 提供5项界面资源和两项完整菜单回显。主词库由96113项增至96768项，新增655项，原键没有删除或改值。历史域共650项，其中648项从既有字面量派生、2项为截图中的完整回显。

`-ExistingLiterals` 是显式数据生成方式，不读取 PE 的旧地址。旧脚本的 `-GameBinary` 模式仍以3.89字面量地址清单读取；当前3.89.1不能直接套用该模式。本轮首次本地生成发现此差异后，已在提交编译前恢复原词库，以显式中性来源方式重新生成；没有把错误生成文件发布或提交编译。此旧模式对新版 PE 的直接读取限制仍待整改。

## 当前页重建

旧重建在 `FEA44` 停止，然后调用空标题 kind-100 Menu 的 `CFFB0`；该路径不会重画此类按钮。现让原生 `FE2B0` 继续完成 `CF790` 和六次 `CFAF0`，在 `FEB77` 的原输入 CALL 前返回。普通输入通过原 `FEB7C` 返回地址及 `D1120` 目标继续，未复制相对 CALL 到异址 trampoline。原局部容量仍在原边界交还真实等待帧。

借用构建跳过文件重读，消费原70条英文记录，不增加页面中文快照或像素跟踪。全构建已拥有按钮，不再恢复旧 Menu 并以通用消费者重画页脚。没有驻留桥或持久状态格式变更，可用既有兼容事务交接。

## 明确限制与待整改

- 本轮涵盖截图全文、页面文字及已有固定消息字面量的历史显示，不代表整个历史文件的所有动态句式都已汉化。已写入文件的动态消息只剩英文结果，其格式实参没有持久身份；本轮不按英文前缀猜测或补造业务字段。
- 已打开页的语言重建复用原生缓存的一/二行选择标志；它在文件读取时按当前语言实测，但纯语言重建未重新计算此前语言的全部缓存标志。长记录切换语言后的页选取精度仍待整改，原段落本身会按当前中文度量换行。未运行画面验收。
- `native_renderer_component_binding.cpp:47` 的历史 `Owner.children`，以及`:570`、`:672` 遍历重画组件，仍违反原生 UI 生命周期所有权要求，影响旧渲染器所有者的组件集合重建；待整改。本轮新日志调用不加入该集合。
- `docs/design.md:19` 仍保留固定署名坐标和 DisplayPlan 行槽等历史建议；正文清理仍待完成，不能作为本次实现依据。

另保留并合并手工制作菜单任务在 `module.cpp` 的 `HANDCRAFT OPTIONS` 绑定修改。两任务统一使用同一次 `adapter,catalog` 编译和兼容发布。

未启动、关闭、重启或操作游戏，未注入或模拟输入，未运行产物或测试，未编写测试用例、测试脚本、断言、保护、回退或兜底。只读进程身份为宿主PID3385055、Windows PID360，Wine prefix 为 `compatdata/2735482958/pfx`。

## 编译与正式发布

源码修改、产物编译、正式文件发布与兼容运行时交接均已完成；画面尚未自行验收。

```text
.toolchains/powershell/pwsh -NoLogo -NoProfile -NonInteractive -File ./build.ps1 -Toolchain MinGW -Module adapter,catalog -Reload -TargetPid 360 -WinePrefix /home/lulika/.local/share/Steam/steamapps/compatdata/2735482958/pfx -WinePath '/home/lulika/.local/share/Steam/steamapps/common/Proton - Experimental/files/bin/wine'
```

| 项目 | 回执 |
| --- | --- |
| 请求 ID | `4098da4a293140d8b9697622da12481c` |
| 批次 ID | `6927a43e04494e73a3aa30a86d71ac7c` |
| 请求结果 | `build/.compile-queue/results/4098da4a293140d8b9697622da12481c.json`，`Success=true`，发布及Reload均为true，已读取 |
| 完整批次日志 | `build/.compile-queue/batches/6927a43e04494e73a3aa30a86d71ac7c.log`，已完整读取 |
| 发布事务 | `c3b60885ec374109a26c208eac78d4ac`，2026-11-11 17:09:58（Asia/Shanghai）完成 |
| 发布结果 | `build/mingw-x86/stage/c3b60885ec374109a26c208eac78d4ac/publication-result.json`，`success=true`、`runtime_requested=true`、`applied=true`，已读取 |
| 当前运行代数 | Windows PID360，Catalog第3代、Adapter第3代，`ReadyToPublish`后取得`Applied`，模块SHA与正式清单一致 |
| 旧文件归档 | `回收/20261111-170956-c3b60885ec374109a26c208eac78d4ac/package/`，五件旧正式文件先归档，保留原相对路径 |

一次配置、一次增量构建，沿用 `build/mingw-x86`。Adapter重新编译链接，Catalog目标完成、二进制内容不变。原函数指针转换、extern初始化、缩进及未使用项警告仍存在；本轮新文件无编译警告。从请求入队至批次结束没有修改编译范围文件，没有重复请求。

正式替换五件文件为 `package/modules/urwcn_adapter.dll`、`package/catalog/zh-CN/messages.tsv`、`package/profiles/urw-3.89.1-steam-26139145.json`、`package/metadata/build-hour.txt`、`package/release.json`。Adapter SHA-256 为 `00b30991882a1138d31c71b5877ca4cd2fde9e6b64a37b536eb9db48ac39d383`，词库为 `4cd0ad16e1551303adf89685c003335d71feb96d312a3bec7b0964113e195eb7`，适配为 `c2601ed2a4132d84446a006a3edc0f98ea4a76724dd049c5005c4d1f52591041`。编译小时更新为 `2026.11.11.17`。根 `urwcn_launcher.exe` 继续使用同一正式包，没有平行修复包。

已通过现有驻留事务更新当前进程，无需重启。`Applied`证明兼容模块交接完成，不代替日志页的视觉验收，也不消除上节明确记录的待整改项。全过程未操作游戏、运行产物或测试。

2026-12-04 继续核对日志界面的翻译失败边界：`4FE478` 的标题、`4FEA0B` 的页码格式、`4FEAF1/4FEB0A` 的翻页按钮、`4FEB38/4FEB66` 的退出和备注按钮，以及 `4FEC95` 的备注提示均进入 `windows_message_log.inc::display`。这个入口先前在词库投影确实返回 `unavailable` 时直接返回该状态；它与历史正文已经在 `windows_message_history::source` 处理翻译失败是两条不同路径。现按用户明确授权，仅对该状态解码并借用该次完整原生显示输入；带按键前缀的退出和备注按钮也保留整个原字符串，页码格式仍由原 `4010D0` 及原参数格式化。原有组件和按钮关联使用同一完整原文，不保留不可用的语义来源；分页、按钮动作、测量和绘制继续由原流程决定。其他错误状态不改变。本项没有新增页面快照或绘制重放；既有消息面板和其他界面的重建、原生高清目标仍待整改。静态依据为当前 PE 指令和源码，没有启动游戏或运行测试；编译与正式发布另记。

源码保存后，统一队列请求 `921489b4ff6240a783d837e382566ae1`、批次 `5d58e3a37341468e8557530f69822868` 成功编译 Adapter，事务 `58dfd8e5dcd34d0e9d947933430daef1` 已正式发布；完整请求结果、批次日志及发布回执均已读取。旧 DLL 和发布清单位于 `回收/20261204-083345-58dfd8e5dcd34d0e9d947933430daef1/`，正式与构建 Adapter 的 SHA-256 均为 `07748021bd97808ad02d063c056c53d749e2ca2a2bfef023ce46f78a3adb4c05`。编译有既存警告，未请求 Reload；没有启动游戏或运行测试。该批只发布 Windows Adapter，不代表游戏运行中已应用，也不解决此前记录的 UI 所有权及高清目标待确认问题。

再对照 `4CFAF0` 反编译及 `4FEAF1/4FEB0A` 实参：两处分别使用固定标签 `PgUp/PgDn`，动作值在 `ECX` 中分别为 `431h/439h`；该构造器先以标签调用原 `514680`，之后把动作值、位置、宽度和原 `TEXTSPOT/NOTEXTSPOT` 类型写入按钮记录。该标签没有 `.`，本次词条不可用时直接保留完整标签；退出和备注标签分别带 `ESC.`、`ENTER.`。这只说明上述构造器及两个翻页调用的静态数据流，不声称已执行输入动作或消除已有菜单／页面重建问题。

## 2026-12-08 备注中文输入

Windows 3.89.1 的 `4FECD1 → 50F5B0` 以 `EDX=5Fh` 调用原生 getst。此前调用未进入系统文本输入作用域，SDL 提交继续走原单字节按键路径。`native_text_edit_language.inc` 现在通过 getst 帧的真实返回地址 `4FECD6`，在既有 `50F5C5` 入口和 `50F719` 输入调用启用中文，并在既有 `50F924` 完成点关闭。沿用百科搜索的两个状态字、完整 UTF-8 写入与退格、原生字宽及系统候选区域。`50F71E` 只把无真实文本提交的 `-2` 交给既有语言重建路径。

`4FECD6..4FECEB` 把编辑结果复制给原备注流程，`4FED00` 仍要求内容超过 3 字节，最多 95 字节。`4FED1E` 使用原 `-- %s` 格式，`4FED39 → 4F6280` 将备注写入原 `msglog.txt`，后者通过 `58C4B8` 的 `fputs` 写正文。历史解析将该格式的玩家原文直接交给原生段落。`4FE9BB` 在英文界面下从本次原生段落的页首索引和行索引读取原环形记录，需要时启用本次调用的 Unicode 度量与字形绘制。没有新增备注缓冲区、页快照或保存格式。

`native_text_edit_language.inc::history/redraw` 仍主动借用暂停帧构建整页并重画菜单，影响备注输入时的语言切换和原生重建所有权，待整改。`native_targets.cpp::promote/replace_surface` 涉及的原生高清目标仍待确认。本轮依据磁盘 PE 与源码，不运行游戏或测试。

统一队列请求 `78c669591a9b4789a49aa0b090f70fb2`、批次 `e7e9905fcd564f54833c5b17509990b0` 已完成 Adapter 增量编译。事务 `96bfe6adc6f3498e9a7a4c0d2abf2856` 已更新正式 `package/modules/urwcn_adapter.dll`、编译小时和发布清单，旧件归档至 `回收/20261208-170301-96bfe6adc6f3498e9a7a4c0d2abf2856/`。已读取请求结果、完整批次日志与事务回执。Windows PID 364 返回 Adapter 第 4 代 `Applied`，构建产物、正式清单与热发布回执的 Adapter SHA-256 均为 `1a363f58baaa9a8ad80c2147550627c6db8dc3bdcf9b821ec2df81c447485ae9`。
