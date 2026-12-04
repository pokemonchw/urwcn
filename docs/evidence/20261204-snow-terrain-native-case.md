# 实时地形消息的积雪漏译与完整分支提取

2026-12-04，用户截图 `codex-clipboard-e2aafb23-3a6c-467c-9cc4-b07f185225be.png` 中的 `Waist deep snow` 未翻译。本轮针对 Windows x86《不真实的世界》3.89.1 / Steam Build 26139145。磁盘 `urw.exe` 的 SHA-256 为 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`；下文为 VA，源码 Hook 使用减去 `00400000` 的 RVA。

仅离线读取磁盘 PE、源码、原生资源和反编译／反汇编。没有启动、关闭、重启或操作游戏，没有注入验证、模拟输入、运行游戏产物或测试，没有创建测试、测试脚本或断言。

## 根因与修正

这不是缺少“齐腰的积雪”译文。`55E5F0` 在原雪深值满足 `600 <= n < 800` 时返回小写 `waist deep snow`，现有 `geography.snow` 词库已有对应中文。

`494BC0` 在雪深至少80时用积雪描述覆盖地表描述；最终 `4951C6` 调用 `_strlwr`，`4951D4` 调用 `toupper` 转换首字节，再于 `4951E2..4951F1` 复制到原返回缓冲 `33883E8`。因此没有雪壳时，最终原文是 `Waist deep snow`。旧 `windows_message_geography.inc::dispatch` 把这个最终原文直接写回单个 lookup 节点的 `original`；`message_value_key` 又用该字段生成大小写敏感的查词键，把本应保留的小写雪深身份改掉，导致已有词条失配。

`modules/adapter/windows_message_geography.inc` 的 `Kind::terrain_description` 现在以既有 concat 节点承载最终原文，再绑定原返回值。内层各词源保留自身已确认的原文与查词域；外层保留完整原生显示输入。此修正共用于该生产者的全部分支，包括雪深独立显示、雪壳组合、地表前缀、树木状态和冰面，没有改写游戏业务字符串或选择条件。

旧 Adapter 已接受并保留的单节点雪深来源仍持有大写词键，重新加载模块不会重新执行已经发生的业务。新增 `translations/messages_embedded/values.snow-native-case.zh-CN.tsv`，明确登记原 `snow_overwrite` 分支实际可生成的9个首字母大写雪深来源。它们与对应小写词源使用相同译文，由既有原生消息重建消费；没有增加来源修复分支或新的缓存机制。原生只有雪深至少80时才独立覆盖地表，因此没有为前四档浅雪补造独立大写来源。

词库经既有 `translations/build-message-catalog.ps1 -ExistingLiterals` 生成，原103776项保持，新增9项，总计103785项。生成文件的源码差异只有这9行新增。

## 完整反编译范围与原生消费者

使用已有 `handcraft_Decompile.java`，以 Ghidra `-process urw.exe -readOnly -noanalysis` 完整反编译以下12个函数，同时导出输入引用及常量操作数。原分析工程和磁盘 PE 不写入修改。

| 函数 | 本轮静态来源 | 作用 |
| --- | --- | --- |
| `494BC0`、`55E5F0`、`55E810` | `build/analysis/snow-terrain-20261204.c` | 完整地表描述、全部雪深、全部雪壳分支 |
| `508110`、`566190`、`403D90` | 同上 | `494BC0` 的全部三个直接调用者 |
| `407730`、`4076C0`、`407520` | `build/analysis/snow-terrain-base-20261204.c` | 地形名、树苗、观察调用者的地形标题 |
| `491CC0`、`491F50`、`492A30` | 同上 | 原地表类型、原冰深、原雪深选择；仍由游戏计算 |

相邻 `*-refs.tsv` 和 `*-operands.tsv` 保存原引用及实参；`build/analysis/snow-terrain-20261204.asm` 保存本次相关完整生产者和调用链原指令。Ghidra 对 `494BC0`／`407730` 的既有返回类型推断为 void，实际返回缓冲以原指令中的 EAX 为准，不据此补造新参数。

| 原调用 | 已确认的来源／消费者 | 本轮处理 |
| --- | --- | --- |
| `5085FD → 494BC0` | 传入空选项；`508602..50861B` 复制至 `EBP-40C`，`508627 → 4F6510` | 既有 terrain_copy 传递完整来源；采用修正后的组成根 |
| `5662EB → 494BC0` | 传入 `[skip snow]`；`5662F5 → 4D4020` 小写化后进入 `566307` 的地面拒绝句及 `566315 → 4F6510` | 保留原跳过积雪选项及已有格式实参来源 |
| `403FBB → 494BC0` | 同样传入 `[skip snow]`；`403FC4` 小写化后进入 `403FDA` 的地面拒绝句及 `40400C → 4F6510` | 共用修正后的完整地表来源，原业务不变 |

实时正文继续进入 `4F6510` 的原生消息循环；中文编码、字宽、换行、词元推进及即时文字消费者沿现有 `windows_message_display.inc` 路径。旧 `msglog.txt` 的雪深／雪壳语法继续使用已有 `windows_message_history.inc` 及其原文词源，不读取当前积雪、地图或树木状态重建历史业务。没有新增 Hook、持久状态字段、ABI、坐标、行槽、整页中文快照、DisplayPlan、像素跟踪或延后重放。

## 全部雪深、雪壳及地表组合分支

[逐项提取表](20261204-snow-terrain-branches.tsv)共38行，包含原分支地址、条件、文本地址、语义域、实际英文和中文。

- `55E5F0` 的14档雪深：小于10为空；`10/30/40/60/80/130/150/200/300/400/600/800/1000` 为各非空档起点，依次为 very faint、faint、very thin、thin、fist deep、less than ankle deep、ankle deep、calf deep、knee deep、thigh deep、waist deep、more than waist deep、chest deep snow。阈值直接取原有符号整数比较，Mod 不重新计算雪深或单位。
- `55E810` 的6档雪壳：小于10为空；`10/40/70/90/150` 为 faint、thin、mediocre、hard、solid crust 的起点。`494EA1..494EC2` 由游戏决定是否使用原雪壳值；没有雪壳的分支不插入 ` with `。
- `494E58..494E9B` 只有原雪深大于0、原最终冰深为0、原局部坐标范围及 Ground 类型检查通过，才构造雪描述。其它原分支不构造雪文本，Mod 不增补它们的显示或业务状态。
- `494F89..494FBC` 使用真实选项决定是否清空雪描述；`[skip snow]` 是内部原值，保持英文。`495117..495133` 只在非空雪描述且雪深至少80时覆盖地表；浅雪由 `495135..495194` 用 `, and ` 追加。
- `494C23 → 407730` 获取原地图格的基底名。`407730` 由原地形记录 flag `40h` 和 `4192D0` 结果决定是否用最后一个树种词加 ` sapling`；普通名称继续来自 `4076C0` 的原地形表。现有[地形初始化文本表](settlement-terrain-name-atoms.tsv)和[当前版名称候选](20261204-terrain-observation-name-candidates.tsv)记录完整名称来源，不读取磁盘 BSS 空表补造词项。
- `494C86..494DD5` 的树木状态为空、partially felled、bark harvested 或两者以 `, ` 连接；非空时加入括号。三个非空完整状态均已有实际 `geography.tree-condition` 译文。
- `494DEF..494E51` 由游戏完成普通冰、特殊地形记录及室内判断；最终原冰深大于0才用 `Ice` 覆盖基底并清空前缀。
- `494FCA..495042` 的局部 Ground 按表面低三位选择空前缀、Lichen covered 或 Moss covered；`495048..495107` 按 `491CC0` 返回的原类别选择 Base rock、Crag、Marshland 或原基底名称。前缀和基底都进入现有语义表达式，原生仍负责实际字节组合。
- `495196..4951C0` 在完整地表原缓冲为空时复制原基底；之后全部结果共用原大小写处理和返回缓冲。此次组成根修正同样覆盖这个原分支。

## 既有所有权问题与状态

| 文件与位置 | 影响 | 状态 |
| --- | --- | --- |
| `modules/adapter/native_renderer_component_binding.cpp:47 / 138 / 490` | `Owner.children` 继续保留组件集合并生成快照，违反原生组件／缓存生命周期所有权 | 待整改；本轮不扩展该集合 |
| `modules/adapter/native_ui_scene.cpp:12..20` | 既有 Child／Container 继续保留页面组件集合 | 待退役；不作为本轮新增来源 |
| `modules/adapter/native_targets.cpp:312 / 466` | Mod 替换原生目标并缩放原有像素，不能据此宣称已确认原生高清目标 | 待整改；本轮没有修改目标或新增高清路径 |
| `modules/adapter/native_footer_component.cpp:58 / 79..87` | Mod 计算主菜单署名宽度及坐标 | 待整改；本轮不使用此布局 |
| `docs/design.md:196` 及历史 Present 叠字建议 | 仍保留与当前规则冲突的历史方案 | 待清理，文件开头已有否定说明；本轮不采用 |

这些现有问题不因本次编译或发布而视为合规。翻译失败后的原文显示继续使用用户已经授权的既有路径，没有增加其他保护、回退或兜底。

## 交付状态

源码及词库修改、产物编译、正式文件发布与兼容业务热交接均已完成。提交后至本批结束没有继续修改请求范围的源码或词库，也没有重复提交编译请求。统一入口：

```text
.toolchains/powershell/pwsh -NoLogo -NoProfile -NonInteractive -File ./build.ps1 -Toolchain MinGW -Module adapter,catalog -Reload -TargetPid 364 -WinePrefix '/home/lulika/.local/share/Steam/steamapps/compatdata/2735482958/pfx' -WinePath '/home/lulika/.local/share/Steam/steamapps/common/Proton - Experimental/files/bin/wine'
```

| 项目 | 已读取的实际结果 |
| --- | --- |
| 请求ID | `4a03c8473b424264abb13eb217d3984c` |
| 批次ID | `675b1b243c3741c390d86640719f7ae9` |
| 请求回执 | `build/.compile-queue/results/4a03c8473b424264abb13eb217d3984c.json`；Success、PublishRequested、ReloadRequested均为true |
| 完整批次日志 | `build/.compile-queue/batches/675b1b243c3741c390d86640719f7ae9.log`，已完整读取；一次配置及一次增量构建，Adapter重新编译链接，Catalog目标完成 |
| 正式发布事务 | `a0b19532ba8b4c5ab58c6ce2c557bf9b`，2026-12-04 14:56:34（Asia/Shanghai）完成 |
| 发布回执 | `build/mingw-x86/stage/a0b19532ba8b4c5ab58c6ce2c557bf9b/publication-result.json`；success=true，runtime_requested=true，PID364 applied=true |
| 正式替换文件 | `package/modules/urwcn_adapter.dll`、`package/catalog/zh-CN/messages.tsv`、`package/metadata/build-hour.txt`、`package/release.json` |
| 旧文件回收 | `回收/20261204-145632-a0b19532ba8b4c5ab58c6ce2c557bf9b/package/`；四件按原相对路径先移入再替换，未覆盖或删除旧件 |
| 兼容交接 | Windows PID364，宿主PID17589；原驻留桥ReadyToPublish后，Catalog／Adapter均第2代Applied |
| Adapter SHA-256 | `bb676fb0e8f154e93f3beaa3c6c107edba0342c0f5748b0441cff47db0362ddc`；构建件、正式件、清单和Applied回执一致 |
| 消息词库 SHA-256 | `2cc59320028143412ccdfb269038cd985eeeb77199de67fc2f2af06484fc9b82`；源码生成件、正式件和清单一致 |

```text
Applied a0b19532ba8b4c5ab58c6ce2c557bf9b catalog:bc6de1c9635327dd1de51326318d28f798f62970b822c25723237bf84185f336:2 adapter:bb676fb0e8f154e93f3beaa3c6c107edba0342c0f5748b0441cff47db0362ddc:2
```

Catalog DLL二进制未变化，本批由其第2代加载新增词库。构建保留既有函数指针转换、extern初始化、缩进及未使用函数警告，没有编译错误。根正常启动路径与当前游戏使用同一正式 `package/`，没有建立独立修复包、备用启动目录或平行运行副本。

Applied仅证明已授权的兼容业务交接完成，不代替实际画面验收。没有运行产物来验证，没有启动或操作游戏，没有运行测试；既有UI所有权及高清目标待整改状态保持如上。
