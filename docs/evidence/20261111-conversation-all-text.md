# NPC 对话界面的完整文本来源与原生接入

2026-11-11 用户后续截图先后确认参数标记、告别／返回及武器回答仍有错误。此前“补齐”的交付结论不充分；调用点数量不能证明动态参数和外部生产者已经闭合。参数／菜单修正见[显示错误修正记录](20261111-conversation-display-correction.md)，本轮全来源追溯见[生产者闭包补正](20261111-conversation-producer-closure.md)。下文首批交接保留为历史回执，不能据其 Applied 认定画面正确。

日期：2026-11-11，Asia/Shanghai。对象：Windows x86《不真实的世界》3.89.1 / Steam Build 26139145，PE SHA-256 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`。本文代码地址为 RVA；提取清单、反汇编及反编译标识使用 VA，基址 `400000h`。

2026-12-04 继续审查旧 Menu 重建发现独立待整改边界：`native_menu_component.cpp::resolve_binding` 在旧绑定的投影返回 `unavailable` 时将该状态交给 `lend/measure_row`，后者设置 `paint_result`；`native_menu_component::paint` 再返回该状态，而 `native_generic_menu_language.inc::menu` 只在状态为 OK 时清除 HUD 重绘待处理标志。由英文状态进入、且随后语言重建时旧绑定才变为不可翻译的 Menu，不能仅凭当次库存构造入口的原文处理认定该重绘已闭合。这是当前源码控制流的静态发现，不声称已经观察到闪烁；旧 Menu 自行保存和恢复页面记录本身也仍违反用户规定，位置与影响见下文。需要在确认的原生显示输入和原生缓存生命周期中处理，不能从旧 Mod 页面快照猜测完整原生行。没有修改该旧重建路径、运行游戏或测试。

补充该旧 Menu 的确切位置与影响：`native_menu_model.cpp::snapshot/capture_into` 复制并持有完整原菜单头、行和文字绑定；`activate` 将保存记录写回游戏的全局菜单数据；`native_menu_component.cpp::paint` 暂存当前菜单，再把保存的页面头和行写入原地址并主动调用 `CFFB0`，随后恢复暂存内容。`native_generic_menu_language.inc::menu` 可调用该重绘。即使随后由原生函数测宽和画行，页面记录、活动实例和重绘时机仍由 Mod 管理，影响菜单显示及输入所有权，待按已确认的原生菜单和缓存生命周期整改；不能将此路径视为原生缓存或因已发布而视为合规。

原生 Menu 正在正常消费时，标题、行及附注调用已有实际文字参数，`D03BB/D07FB/D0A49` 的行测宽也有实际原生记录。现仅在这些非物化调用的投影返回 `unavailable` 时，分别编码该次实际调用参数或原生行作显示和测宽；不使用 Mod 保存的旧页记录。`paint` 物化期间的旧页失败、前置绑定本身失败、页面所有权和重绘待处理状态均不因此解决。此项为静态源码调整，未运行游戏或测试。

请求 `48cc4e6ef745412fa9e87e42c01b675f`、批次 `26da65dcd175433f9477f5eca4878848` 编译 Adapter 成功，事务 `96e1af1361f443448debcc0e385f28f5` 正式发布；旧件在 `回收/20261204-065114-96e1af1361f443448debcc0e385f28f5/`。完整结果、日志及回执已读取，正式与构建 Adapter SHA-256 均为 `b238d724c68ff24ab71afc24a85e17cc15775576e2b005c9e275348f3d96cbae`；未请求 Reload。

用户第二张截图确认：上一批仅补齐名称、标题与聊天方式菜单，NPC 问候正文、台词选项、告别及返回项仍漏译。此前标题批次的 Applied 不能证明正文已经处理。本批沿该页全部完整文本入口追溯来源，不以截图的某一句或一个智者作为词库边界。

全程仅进行原 PE、资源文件与源码的离线反编译和静态审阅；未启动、关闭、重启或操作游戏，未模拟输入，未运行测试、产物或编写测试用例、断言。正式交接仅使用用户已经授权的驻留发布事务。

## 提取闭包与分支

[conversation_AllText.java](conversation_AllText.java) 在既有 Ghidra `inventory3891/urw.exe` 工程上以 `-readOnly -noanalysis` 提取135个完整函数：`1337F0..1471C0` 的聊天代码、四个输入入口的全部调用者，以及资源选择、标签展开和身份辅助函数。真实 fastcall 参数已声明，避免把 ECX/EDX 或栈上 command 错认成可见文字。原始输出位于本地 `build/analysis/conversation-20261111/all-text-ghidra.c`；可提交的 [调用者清单](20261111-conversation-callers.tsv)、[指令文字引用清单](20261111-conversation-source-references.tsv) 保留逐点索引。引用清单包含内部命令、优化复制尾片及浮点数据候选，不将它们等同于独立台词。

另对 PE 代码节逐字节计算 E8/E9 相对目标，所得 [PE 全调用清单](20261111-conversation-pe-calls.tsv) 与 Ghidra 全引用一致：334处 E8、没有到这四个入口的 E9。它们全部进入下表的完整消费边界。

| 原生输入 | 调用点 | 对应显示消费 |
| --- | ---: | --- |
| `1339B0` NPC 整句 | 221 | `1339C6` 完整输入，原 word-flow、`133AC0/133B70` 完整词元绘制 |
| `134350` 玩家整句 | 3 | `134366` 完整输入，原 word-flow、`13443D/134495` 完整词元绘制 |
| `134C70` 台词／反应选项 | 92 | 原 command、条件、去重及编号保留，`142786` 原 Menu 行、`D031F` 完整按钮后缀消费译文 |
| `134D90` 动作结果 | 18 | mode=0 完整原句；mode=1 实际 NPC 描述＋动作；`134E75` 原段落、`134E89` 原继续按钮 |

聊天页还有2个原 Menu 构造、14个 AddMenuRow 调用、8个交易侧栏直接文本 CALL、1个顶部 Heading 和2个人物 Panel。既有名称／标题批次与本批正文、选项、侧栏及按钮共同覆盖这些消费者。空分隔行来自原构造，按键、动作值及条件均不改动。

原生分派与来源按以下族追溯，译文不参与分支选择：

- 问候及身份：一般、晨间、夜间、久别、姓名未知／已知、介绍自己、职业／技艺、文化称谓、声望、拒绝与告别。
- 问路：井、湖、洞穴、村庄、远方文化区域、智者、铁匠、具名人物；在场、背后、屋内、附近、较远及不知道位置的原分支。
- 求助／结伴：治疗、狩猎、工作、探险、护送、借用／归还装备、服务期限、报酬、到期及分开。
- 交付与交易：一般礼物／帮助／伙伴，普通物品、动物、服务、欠债与偿债；接受、拒绝、重谈、物品品质、负重、数量、余款、指定报酬及完成交易。
- 铁匠：八类原产品选项、已有订单、新订单、工期、付款、领取、超期、忙碌及原生错误台词。
- 冲突／指令：抢劫、反抗、拒绝、偷窃、财产侵犯、驱逐、命案嫌疑，NPC／动物命令及工作所需装备、环境不足的实际台词。
- 任务：正文、简介、追问、接受／拒绝／放弃、进度、交付、完成、报酬和原调试选项；包括任务中选择的角色、地点、物品、数值、口信和时间。

任务文本不能只在聊天函数周围找。继续追溯 `hud_map_AllText.java` 已完整提取的15类任务／标题构造和1个记录装载入口：采药、受伤冒险者、老人小舟、偷鸟贼、狼与女人、强盗、森林遮隐、文化护送、迷路者、物资需求、森林少女、水族、森林之灵、石头／树枝、随机标题，以及 `1574B0` 原记录读取。来源覆盖新生成及随后从原任务记录消费的正文和选项；原存档、记录字段及英文控制串保持。

[conversation_Helpers.java](conversation_Helpers.java) 另提取 `15EFF0/15F400` 单复数、`1627A0/162930` 列表、`15DFC0` 玩家完整身份、`52640/51770` 物品名、`199B0/19610` 时间、`138EA0` 选项引号、`162BD0` 冠词及 `161B00` 通用资源构造。原聊天资源选择有38个 CALL；通用资源有18个 CALL，后者包括实际用于正文的 `TIMESPAN_DAY`。`urw_chat.txt` 的79条已选资源、七个情绪槽和原默认槽保持原选择；本批接入它们展开后的完整显示语义，同时纳入 `TIMESPAN_DAY` 与 `FUZZY_NUM` 的全部原分支。

技能等级另从 `15E9F0/15EA60` 的真实 `5E9F50 + index*100` 表提取11级，以及 `skilled expert` 原分支。位置回答的 `%s` 经 `139890` 确认是 He/She 代词，已按代词翻译，不能误当作需保留原样的人名。原资源缺题台词 `1614DB/1616A3` 也是明确存在的显示分支，纳入完整句式；没有在 Mod 中新增缺源回退。

## 完整语义与词库

可审阅的源文／译文／实参类别／原始地址记录在 [conversation.zh-CN.json](../../translations/messages/conversation.zh-CN.json)，共1885条作者记录。生成入口 [generate_conversation_sources.py](../../translations/generate_conversation_sources.py) 物化2275条完整句式与语法产生式、13034个有限词值拼写、56个原生完整追加片段，首批向词库写入2269个去重语义键（后续修正为2272个，见修正记录）。最终资源为 `translations/messages_embedded/values.conversation.zh-CN.tsv` 及 `catalog/zh-CN/messages.tsv`。保存原有词库的顺序与内容，新增本批键；没有运行依赖旧 PE 地址的全量词库生成脚本。

`windows_conversation_sources.inc` 在完整原生输入处识别提取出的有限源语法，生成既有 `native_message_source::Text` 表达式，再由正式词库投影中文。完整句式匹配先确定所有原文分隔与实参，再解析实参；不是在一句英文中逐词搜索替换。实参类型来自对应构造：

- `n` 是明确的人名、村名、地区专名或原资源题名；`a` 仅匹配实际玩家姓名字段。
- `p` 是原生玩家称谓；完整身份来自 `15DFC0` 的实际姓名＋文化字段，中文文化使用原 Profile 文化语义。NPC 描述使用 `c`。
- `v` 对应原数值格式；物品 `i`、地理 `g`、方向 `d`、文化 `k`、时间 `h`、单位 `u`、列表 `l` 分域解析。物品和地理的空格组合只消费各自已知词值，不能作为任意英文句子的逐词翻译通道。
- 完整台词、任务正文和实际追加片段保留原句来源；16条任务格式段落接续、具名强盗整段拼接及 `139890` 的完整位置接续分别列明来源。中文的实参顺序明确写入静态元数据，例如先地点后人名，不把不同 `%s` 混为一类。

原 `TALKLINE`、条件、冒号选择器、任务标记、文件路径及 command 保持英文并由游戏解析。任务的 `label|TALKLINE ...:response]` 仅把实际可见 label 和 response 分别纳入显示语法。没有改变原选项值、去重或输入动作，也没有“未识别则逐词翻译／保留某段英文”的补救分支。

原单复数表的 `/` 两侧与 `15EFF0` 的 `fe/f/tooth/lock of/x/ch/ry/s` 规则只用于离线生成有限词值别名，语义键仍指向原词库条目。原生单复数业务照常执行；Mod 不改物品描述、数量或任务数据。

## 原生 UI、度量和生命周期

逐指令依据见 [完整文字及索引边界](20261111-conversation-native-boundaries.asm)。

**后续审查补正：**本节是当时的实现记录，不代表当前实现符合原生 UI 所有权约束。第 1 项保存并重演整段对话输入的 `native_conversation_language.inc::accepted/rebuild` 属于待整改的独立页面重建；第 5 项 `windows_conversation_text.inc::sidebar_item_width/sidebar_item_index` 自行决定侧栏截断位置，同样待整改。消息面板的 `native_message_flow.cpp::snapshot/paint` 保存整页记录及布局状态并重演文字，`native_parent_cache_language.inc` 参与缓存重建，也均待整改。下文关于“真实输出密度”的表述尚无已确认的原生高清文字目标依据：`native_targets.cpp::promote/replace_surface` 替换及放大目标的现状不满足该要求；视口和输出尺寸调用的实际证据及边界见 [原生渲染复查](20261203-trade-suggestion-native.md)。这些问题均未因先前编译、发布或 Applied 而解决。

`4F9019` 聊天标题的本次原生文字绘制现不再登记独立中心，文字绘制也不再重新按栅格宽度居中；原 `4F9006` 的度量与游戏后续坐标运算保留。此局部变更及正式发布见 [聊天标题审查](20261111-chat-ui-native.md)，不消除上一段的页面重建、缓存或高清目标待整改项。

1. `1339C6/134366` 保存原来已经接受的完整英文／UTF-8 输入；中文只借给本次原 word-flow。既有按 Root、speaker、paragraph 保存的原语义输入继续用于原背景和原双方 Panel 的完整重建，未增加页面中文快照、输出行或绘制贡献。
2. 原 `133A16/1343A6` 标量读取已支持完整 UTF-8。本批在 `133A5D/1343EC` 的原 delimiter 分类结果处，使一个完整非 ASCII 字形也成为合法词元边界。原 `ADD ESP`、`TEST`、下一字符空格判断、宽度比较、换行及行距仍执行；原字宽与游标推进接口继续消费实际完整字形度量。两个原退出点释放当前输入借用。
3. 普通菜单消费在原 `Choose a line / reaction:` 实例的 `button_row` 绑定完整后缀。当前已开菜单在实际 `1427FA` 等待返回边界、原完整重建之前补绑定同一批原行；随后原 Menu 物化、原选择框、命中、键帽和输入循环使用这些来源。
4. `134E75` 在原动作结果段落调用消费完整表达式；`134E89` 翻译继续按钮，保留 `[SPACE]` 原输入标记。沿原组件绘制中文字形、度量和按钮推进。
5. 交易侧栏八个完整文字 CALL 全部消费对应语义。`134A04` 原 `sprintf` 完成后，其仅供侧栏显示的栈上 scratch 获得中文；真实物品、数量和原 producer 不改。`134A1C` 仅把原长度比较的操作数扩展为原8单位文本格的真实字宽，原 `CMP 1Ch / JB` 自己选择是否截断。被选中的原分支在 `134A23` 把原保留26格的索引换算为完整编码字形的字节索引；两条原 `MOV` 仍负责写点号及 NUL。其间临时借用 EBP 作该真实目标索引，`134A32` 根据原 CMP 的 carry 分支状态恢复 EBP，之后原 `MOV EAX,[surface]` 继续。没有独立裁剪回调、侧栏行槽、坐标表或绘制重放。
6. 完整重建按 `141F70` 的真实条件恢复 `134790` 侧栏：`mode=3 && trade=0`，或 `trade=2`，或 `mode∈{2,3,10,11} && trade=1`。它只消费原交易状态，不接受物品、不生成报价、不重新分派选项或等待输入。此前文档将它与 `134B60/134C70` 一并列为业务生成不准确，已在两份原记录更正。

本批新增来源没有 UI 坐标、裁剪矩形、样式或延后绘制身份。原文关于真实输出密度的结论已由上面的后续审查补正。

## 既有待整改项

对截图体感短状态的 HUD 来源再作静态审查：`native_component_binding.cpp` 在 `4F9910` 状态摘要调用处保存 `HudStatusSummaryInputs`，其中包括体温、饥渴、精力、布局及样式字段；`summary_source/summary_reads` 曾在正常调用和组件重建时均替换原生读取。`55F486` 的原指令读取 `0A72BD14` 体温，而 `native_component_model.cpp` 的 `hud_status_summary` 会主动重入 `4F9910`，以 `summary_paint_source` 提供保存值。该机制让 Mod 持有并重建 HUD 摘要，影响截图相关体感短状态及相邻状态的恢复，尚不符合原生 UI 管理缓存和重绘的要求；不能把 `hud.condition` 词库覆盖或成功编译当作已解决。须沿原 HUD 构造、更新及缓存恢复调用确认不依赖 Mod 摘要快照的生命周期，再整体退役相关保存、重绘和原读取替换；目前没有据此修改游戏状态或推测替代入口。该结论仅基于源码和当前 PE 静态指令，没有运行游戏或测试。

该版 `4F9910` 的五处已登记直接调用分别是 `458C77`、`489804`、`4FA744`、`5035CC` 和 `5845F6`；原调用的 `ECX` 分别为 1、0、0、1、1。`5845F6` 位于 `5837B0` 体感／冻伤处理末尾，游戏自行调用状态摘要更新；`4FA744` 位于 HUD 构造过程。现有 `native_component_model.cpp:657 → native_component_calls.cpp:187` 的重建调用则固定将 `ECX` 清零，并非沿上述原调用者选择。五处指令与这些前后关系仅证明已有原生更新机会，不证明任意父缓存恢复或语言切换都能安全重入任意一处；不应把它们当成已经确认的完整重绘接口。

随后仅退役正常调用的状态读取替换：`summary_source` 不再从正在执行的组件调用查找保存值，只有旧 `hud_status_summary` 重建期间才返回 `summary_paint_source`。因此普通 `4F9910` 路径中的原读取指令继续执行，`55F486` 消费游戏当次体温；旧重建仍使用摘要快照，该保存和重建整体仍待整改。此修改不新增 UI 快照、布局或状态分支，不改变游戏数据。统一队列请求 `d02b81957d984934aa5b61df3d983542`、批次 `755af5181f144984bbed2dcf5d877440` 成功编译 Adapter 并以事务 `bfaa353e2d6549e0a6b0b56c54fd0da5` 正式发布；旧件位于 `回收/20261204-044043-bfaa353e2d6549e0a6b0b56c54fd0da5/`，正式与构建 Adapter SHA-256 均为 `421f512b1aa82ef9f99c4d0e32bdcd332929bff95498dbb436cd407d9b102ce6`。已读取完整结果、日志和发布回执；编译有既存警告，未请求 Reload，没有启动游戏、运行产物或测试。

`4F9F70/4FA074/4FA27E` 均是 `4F9910` 内原生状态文字绘制。`hud_native.inc::hud_translate` 对这三个 `hud_condition` 入口现在直接解析词值并借给当次原调用，不再通过 `translate → native_component_binding::note_source` 登记额外的保留文字字段；原生调用、颜色、位置及 `hud.condition` 词库不变。`native_component_binding.cpp` 的文本组件构造仅接受显式来源，因而这些入口不再单独建立对应文本组件。旧的整体 `hud_status_summary` 模型和它的重建仍存在，不能据此认为 HUD 生命周期已完成整改。统一队列请求 `97903f1da44342648bc688642545a8ee`、批次 `0aabd6bf68054d7295e92dda00e65675` 成功编译 Adapter 并以事务 `34f317bfbaed4ccf897f7d98be075aa7` 正式发布；旧件位于 `回收/20261204-044142-34f317bfbaed4ccf897f7d98be075aa7/`，正式与构建 Adapter SHA-256 均为 `6cd0e4d2f4b2e8b4a4fe5d54569419f0b6d5b3e5f4d23f4720f4a6e9b645e1c2`。已读取完整结果、日志和回执，编译有既存警告，未请求 Reload；没有启动游戏或测试。

同一 `4F9910` 的角色身份文字 `4FA3F2/4FA493/4FA4D8/4FA507` 也存在多余的独立组件记录：`hud_native.inc::hud_identity_display` 原先通过 `translate` 保存民族源及姓名前缀，两处绘制钩子再次测量并以当前位置反推出中心，交给 `native_component_binding::note_center`；后者可创建保留文字和位置的 `TextBlock`。现直接解析当次民族文本，不登记身份字段、前缀或中心；宽度仍在原 `4FA493` 度量扩展点返回，由 `4FA49A..4FA4A6` 的原指令完成居中，两处原文字调用只借用当次显示字符串。民族翻译不可用时按授权保留该次完整原生姓名及民族输入；其编码和原生绘制流程继续使用同一输入。这消除了该身份文字单独登记的重建来源，不解决整体 HUD 重建、表面替换或高清目标待确认问题。静态依据见 `20261019-hud-culture-identity.md`；没有运行游戏或测试。

第一批请求 `1bcc7ac5a83343a99409a67bcdc95c1d`、批次 `ac5227cf1eed407f8dfc8facd3c23dbd` 因所用文本转换函数尚未声明而编译失败，没有正式发布；修正为该处已声明的原生文本解码函数后，请求 `e2f1ebb4465e40bcac4556d4f38afe64`、批次 `e8b6cbc0909f410d84d0e60be7d03cdf` 编译 Adapter 成功，事务 `0211fb2433794ad1b219e238cb27e7c6` 正式发布。旧文件保存在 `回收/20261204-055130-0211fb2433794ad1b219e238cb27e7c6/`；构建与正式 Adapter SHA-256 均为 `1f8bacfc2efc29c80ebafe074b34304d308fe29ec1081d365365ac8fee5d039c`，消息词库未变。已读取两个批次结果与完整日志、成功批次的发布回执；有既存编译警告，未请求 Reload，没有启动游戏或测试。

继续核对调用图后更正：`native_component_model::paint` 虽包含摘要重绘代码，但当前项目内没有发现对该函数的调用或地址传递，`cmake/module.def` 导出模块 API 入口与模块描述符，不导出该函数；此前将这个具体摘要绘制描述成当前必然执行的重绘路径，静态依据不足。原先五处 `4F9910` 包装钩子仍会登记摘要组件，即使其绘制代码没有已知调用者，也会保留不应由 Mod 持有的状态。现移除这五处登记、全部 17 处摘要状态读取钩子以及摘要组件的新建入口；后续钩子编号保持不变，原 HUD 直接执行其调用和读取。旧 `HudStatusSummaryInputs` 序列化结构及 `native_component_model::paint` 中的摘要分支仍留在源码，后者未发现项目内调用者，待与其余旧组件代码一并退役；不能将该局部移除推广为其他 HUD、对话或消息重建已合规。

上述移除先由请求 `1f3cd0a497584fc3a34d8db217f50828`、批次 `78cd216cfce544b49370927f2543c5ac` 编译并以事务 `719d174855454d83bed970b89254e7f4` 发布；随后去掉因此产生的未使用参数警告，请求 `c1c874e39b864012878cc98fc5f2556c`、批次 `d781e0f4621c4c4d9e53c4f2e6e2111e` 成功编译并以事务 `35dd3a08e205408fa73b92ea708b0ce7` 发布。旧件分别在 `回收/20261204-044352-719d174855454d83bed970b89254e7f4/` 和 `回收/20261204-044407-35dd3a08e205408fa73b92ea708b0ce7/`；当时正式与构建 Adapter SHA-256 均为 `c4aed25e79e3cb5acb7a5bc8437836e1c834c89adb1b504b60d749b1e546886c`。完整结果、日志和发布回执均已读取，未请求 Reload；没有启动游戏、运行产物或测试。

进一步从全部项目源码核对 `native_component_model::paint`：除定义与声明外没有调用或取址；同名的 `native_renderer_component_model::paint` 属于另一套仍在使用的实现，不可混同。现移除前者的整个未调用重绘函数、仅供它使用的坐标求值及动作按钮重绘辅助，以及只在该函数中置真的技能帮助重绘标志和 `E0D22` 结束钩子。技能帮助的原指令继续执行；保留仍在使用的组件准备、原解析器、状态序列化，以及另一套 renderer、消息和菜单代码。`HudStatusSummaryInputs` 的旧序列化类型仍留在源码，其他实际在用的缓存与重建仍待整改，不因删除这段未调用代码视为完成。请求 `c0e470a0d94c4b14a076fc439a3c02ff`、批次 `e19ad43fdd5747158da8fff39184f5ea` 成功编译 Adapter，并以事务 `439f5d56af7544ffa13055245b708f2a` 正式发布；旧件在 `回收/20261204-044539-439f5d56af7544ffa13055245b708f2a/`，当前正式与构建 Adapter SHA-256 均为 `64c0db36ac1621d936ebc406c688f6b4a0e023e257139aa8c4da06d3c0fe7bf1`。已读取完整结果、日志及回执，编译有既存警告；未请求 Reload，没有运行游戏或测试。

这些项目仍不符合当前原生 UI 所有权要求，不能因以前编译／发布完成就视为合规：

| 文件与位置 | 影响 | 状态 |
| --- | --- | --- |
| `native_footer_component.cpp:88` 起 | Mod 计算主菜单署名间隔及 x | 待整改，本批聊天不调用 |
| `module.cpp::enter_component_paint`，About 按钮中心例外 | 原实现由 Mod 从 Panel 输入计算中心并改写按钮左坐标 | 已撤销，原生坐标恢复；详情见 `20261110-about-button-position.md` |
| `native_ui_scene.cpp:12` 起 | 历史 Child/Container 集合、序列化尚未完全退役 | 待整改，本批不据其恢复对话页面 |
| `native_renderer_component_binding.cpp:39` 起 | Owner children 及历史物化代码仍保留 | 待整改，本批不新增 renderer 子项 |
| `windows_inventory.inc:7` 的 `native_text_limit` 及其 inventory／HUD／持用装备调用 | 在投影／消费者侧自行截取前缀并加点号，尚未把该索引放回对应原生截断指令 | 待整改；侧栏不调用它。百科 `43CC8A` 的既有预览作用域已移除此调用，按原生显示输入查词；其他页面不因此合规，见 [预览来源记录](20261203-history-observation.md) |

本次再按调用关系补充父缓存审查：`native_parent_cache_language.inc:214` 起的 `culture/command/positioned_command/injuries/armour/inventory` 主动重入对应页面构造，`family` 根据保存的菜单及页面输入选择这些重建；`quantity_page` 还重建数量页并恢复选择和输入提示。另有 `restore_named_parent` 在原缓存恢复前触发 HUD 或对话重建。其影响不限于对话：文化、命令、伤情、防具、物品和数量页面也有被 Mod 重建的路径，不能仅以调用了原生函数就视为由原生 UI 管理生命周期。上述实现及相关页面状态仍待整体整改；现有证据尚不能证明任意被重入的构造函数可充当原生刷新接口，也不能通过增加快照补齐旧内容。这里只记录已发现的文件、位置和影响，没有运行游戏或测试。

## 交付状态

本批源码、完整源文记录、生成资源及静态证据已保存；根统一队列完成一次配置、一次增量编译及正式兼容热发布。Adapter 完成重新编译、链接；Catalog 目标完成，Catalog DLL 内容沿用，正式词库文件已更新。日志只有既有函数指针转换、extern 初始化、未使用项及缩进警告，没有编译错误。提交请求后至批次结束，没有修改该批源码。

```text
.toolchains/powershell/pwsh -NoLogo -NoProfile -NonInteractive -File ./build.ps1 -Toolchain MinGW -Module adapter,catalog -Reload -TargetPid 468 -WinePrefix '/home/lulika/.local/share/Steam/steamapps/compatdata/2517506103/pfx' -WinePath '/home/lulika/.local/share/Steam/steamapps/common/Proton - Experimental/files/bin/wine'
```

| 项目 | 本批回执 |
| --- | --- |
| 请求 ID | `34b9c39b4e33473c931fa0463222c803` |
| 批次 ID | `39034ef70ab94ea49839107bdb8e2f42` |
| 请求结果 | `build/.compile-queue/results/34b9c39b4e33473c931fa0463222c803.json`，`Success=true`、`PublishRequested=true`、`ReloadRequested=true` |
| 完整批次日志 | `build/.compile-queue/batches/39034ef70ab94ea49839107bdb8e2f42.log` |
| 正式事务 | `841e5394478c4e9baf03bd6d72ecdf1f`，2026-11-11 10:31:59（Asia/Shanghai）完成 |
| 正式发布结果 | `build/mingw-x86/stage/841e5394478c4e9baf03bd6d72ecdf1f/publication-result.json`，`success=true`、当前进程 `applied=true` |
| 已替换正式文件 | `package/modules/urwcn_adapter.dll`、`package/catalog/zh-CN/messages.tsv`、`package/release.json` |
| 旧件归档 | `回收/20261111-103157-841e5394478c4e9baf03bd6d72ecdf1f/package/`，先归档三件，再替换，保持原相对路径 |
| 当前进程 | 只读进程表为宿主 PID `3145474`，既有 Proton Mono 只读枚举为 Windows PID `468` |
| 兼容交接 | 先收到 `ReadyToPublish`，提交后 Catalog 第3代、Adapter 第3代均返回 `Applied` |

已完整读取请求 JSON、批次日志、正式发布 JSON 与清单，正式文件及构建件哈希如下：

| 文件身份 | SHA-256 |
| --- | --- |
| Adapter，正式件／构建件／清单／Applied 一致 | `49b7bcb4ece44d05a0e8b8106b02780cd525a21eb684c99e1d02c612118f8113` |
| messages.tsv，源词库／正式件／清单一致 | `e2d572743984c6ba94406f2c1e1be8fcaf0d9ca553b7f1de16b3ce430244d5b3` |
| Catalog DLL，正式件／Applied 一致 | `cd5ea4f63e239691176f6bf1e38a1b4c232a0c9c5f8182eb80aacefbfa8e6719` |
| 已归档旧 Adapter | `1a28446a9c072657223e7979074bc3b4b81a9f0aa9974b6b01f39ffbbee3f8bd` |
| 已归档旧 messages.tsv | `c8b670d7fc349fd346ef323da6e8d3be09a67af78f56e8e87fe537549aec6d53` |

源码修改、产物编译、正式发布与当前进程兼容交接均完成。根 `urwcn_launcher.exe` 仍使用同一份正式包；无需重启，也没有建立平行修复目录。Applied 只证明兼容交接完成，未运行测试或自行验收画面。上一批标题修正的回执单独保留在 [原记录](20261111-chat-ui-native.md)。

继续审阅源码时，`native_message_flow.h::Record` 的旧注释称记录不含位置，但该结构实际包含带原光标坐标的 `PaginationSeed`，且 `native_message_flow.cpp::snapshot/paint` 仍保存并重演这些记录。`native_parent_cache_language.inc` 的旧注释也未指出它会调用 Mod 管理的 HUD／对话重建，`native_footer_component.h` 未指出 `native_footer_component.cpp::paint_text` 自行计算位置，`native_targets.cpp::promote/replace_surface` 仍替换和放大原生目标。现只修正这四处源码注释，明确文件、影响及待整改状态；没有删除这些实现或宣称原生所有权、高清目标问题已经解决。注释和本审查记录不改变运行行为，本轮没有编译、发布、运行游戏或测试。

继续按当前项目的实际调用图回查 renderer 旧组件：`native_renderer_component_binding::paint` 除定义和声明外没有项目调用或取址；它单独调用的 `paint_hud`、`paint_heading_copy`、`native_renderer_component_model::paint` 和 `native_hud_icons::paint` 也没有其他调用者。`cmake/module.def` 与当前正式 DLL 的导出表均只暴露模块 API 和描述符。此前将 `native_renderer_component_model::paint` 笼统称为“仍在使用”缺少调用证据，现予更正：它只由上述无已知调用者的旧入口引用。

现退役该 renderer 组件重绘入口、其专用 HUD／heading 复制、图标重演、组件坐标求值和专用 marked-button 重绘钩子，以及只供这些路径使用的资源事务和调用包装；普通原生 HUD 构造、图标事件、组件文字准备和原菜单行提交仍保留。`CFE08` 和 `116EA3` 的专用钩子不再安装，原指令继续执行，其他 Hook 编号和旧状态载荷结构不变。`native_renderer_component_binding::construct_known_map` 仍有 `native_generic_menu_language` 调用，其原生地图工厂路径予以保留；`urwcn_renderer_section` 仍由原生界面调用，也予以保留。

此删除仅覆盖静态调用图中没有调用者的旧重绘路径，不表示此前整页对话／消息重建、Scene 与 renderer 子项快照、主菜单页脚布局或高清目标问题已经整改；上述实际保留路径仍待处理。依据是当前源码、构建导出清单及正式 DLL 的只读导出表；没有启动游戏、注入、运行测试或创建断言。

补充定位已存在的段落来源重放：`native_component_binding.cpp::observe_parser` 在通用 `562300` 入口把片段及原生构词操作写入 `builder.fragments` 和 `builder_nodes`，`restore_native_builder/parse_prepared` 随后再次调用原生重置、追加和语法操作重建段落。此状态由 Mod 而非原 UI 生命周期管理，人物查看页等调用也会经过该入口；它与本文件所列页面快照、重建和缓存问题相关，待迁回已确认的原生文本构建与缓存生命周期。当前没有删除或宣称其合规，也不以编译或正式发布代替整改；没有运行游戏或测试。

源码保存后，统一队列请求 `39f38ead293b43c08d21e3c57d4572c8`、批次 `eef477a50bce4acaa4f11b338b943c92` 编译 Adapter 成功，事务 `7b2eedccfb764a319b4de00b8769a83d` 已正式发布；旧件位于 `回收/20261204-052637-7b2eedccfb764a319b4de00b8769a83d/`。正式与构建 Adapter SHA-256 均为 `f8505f05ce5198725072eefe6d20001f92825fb478ba4720153671761b307b05`，词库未改变、正式与生成词库均为 `15ee608d528b0ffc08efd5c1cf46a2b71742d3d3d3b9765088158bbd60d56fbd`。已读取请求结果、完整日志及发布回执；编译有既存警告，未请求 Reload，没有启动游戏、运行产物或测试。

发布后的只读导出表仍仅有 `urwcn_get_module_api` 与 `urwcn_module_descriptor`；源码再次核对未发现已删除入口或调用包装的引用，独立地图构造及两个 `urwcn_renderer_section` 调用仍在。这是静态交付核对，不等同于运行验证或界面问题全部解决。

上述 renderer 重绘入口退役后再次核对目标资源调用图：`native_targets::create_component_texture`、`create_component_surface`、`create_component_hud_target`、`destroy_component_hud_target`、`copy_hud_component` 和 `copy_cache_component` 均只由该旧链调用或互相调用，现在没有其他项目调用或取址，也不是 DLL 导出。现移除这组孤立入口及 HUD 目标结构；`make_component_texture` 的其他原生创建调用、`hud_image` 的现存 HUD 路径、地图使用的 `destroy_component_texture` 和键盘界面使用的 `destroy_component_surface` 均仍保留。原有 `promote/replace_surface` 等实际资源替换仍待整改，此删除不代表高清目标已确认或页面缓存已交还原生 UI。

此项源码保存后，统一队列请求 `f1e6818b6d0e48e199af4759743aa4cd`、批次 `5a91bb1fa9ba4c5ea410dec27155cf05` 编译 Adapter 成功，事务 `f5daf942ba574a1f8e0a6c8c9f2d0c3c` 已正式发布；旧件位于 `回收/20261204-052752-f5daf942ba574a1f8e0a6c8c9f2d0c3c/`。正式和构建 Adapter SHA-256 均为 `d3890bb01ffeeaa91e11b2d26218b1ef29672dc39326cf8cb106b69c8674b6bd`，正式与生成词库均为 `15ee608d528b0ffc08efd5c1cf46a2b71742d3d3d3b9765088158bbd60d56fbd`，本次词库未变。请求结果、批次日志和发布回执记录成功，编译有既存警告；未请求 Reload，没有启动游戏、运行产物或测试。
# 2026-12-04 HUD 速度标题与数字的独立调用

当前 Windows PE 的 `4FADBB..4FAE38` 按单位设置选出完整原始标题 `Speed:   mi/h` 或 `Speed:   km/h` 并交给 `511560`；`4FAD59/4FADB6` 构造数字，`4FAEFF` 将数字单独交给 `50E260`。现有 `modules/adapter/hud_native.inc::hud_speed` 截取冒号前标题并请求翻译，`hud_speed_number` 又在数字末尾自行追加单位，改变了两次原生文字调用各自的文本内容和单位所在的原生调用。其影响是原生标题、数字的文字边界被 Mod 重组；翻译不可用时前者直接返回，不能简单借回完整原始标题，否则后者仍会再次追加单位。该实现及此失败路径待整改，需在已确认的两个原生调用中保留完整语义和原生布局，不能用新的页面快照或额外布局补救。此为静态指令和源码审查，未运行游戏。

后续源码已将完整标题交给语义层：翻译 `Speed:` 后保留该原生标题自冒号后的空格与实际单位，`4FAEFF` 的数字消费者使用其自己的原始数字，不再追加单位。标题投影不可用时借回该次完整原生标题。两次调用、原数据和原生坐标仍各归游戏；现有 HUD 表面替换和页面重建问题不因此消失。未运行游戏或测试。

该整改仍有待确认的排版边界：`511560:511676..511682` 使标题文字的原 `EDX=5` 变为绘制横坐标 8，`4FAEFF` 的数字横坐标是 58；原 ASCII 标题以三个空格给数字预留位置，单位随完整标题文字继续推进。中文标题及比例字体空格的实际度量可能使单位与单独绘制的数字相交；不能仅因原始空格保留便断言两次绘制在所有原生目标密度下不重叠。尚未确认能让游戏自行处理该间距的接口，不补造 Mod 坐标或空格槽；该排版风险待继续静态追踪，未运行游戏或测试。

请求 `dd8d4edc57344a7f845ff71b236d36e7`、批次 `6b8b4ed6f68945cea1c929d60c0b409c` 编译 Adapter 与 Semantic，事务 `7ff95890c3524b78addc03f93820e556` 正式发布，旧件移入 `回收/20261204-064721-7ff95890c3524b78addc03f93820e556/`。完整结果、日志和回执已读取；正式与构建 Adapter SHA-256 均为 `d27e63b84a6c58410ae7b6219e5927e6c5a3255cbc7be955850cd3cde90f43cc`，Semantic 均为 `ffb4eeef97889c8e5e342078a9b7d2dff54039c23553e94cc55403b6dc19ce30`。编译有警告，包括本次改动后不再使用的 `display_units`；未请求 Reload。

已移除不再使用的 `display_units` 声明与函数；原生单位字段仍供 HUD 原业务选择使用。请求 `76ed01ef1c454c7e9043af53dc069977`、批次 `ee44579f2570480b831e71f75e372a47` 编译 Adapter 成功，事务 `f73de1c8228942a1ac111e6ecce544c9` 正式发布，旧件位于 `回收/20261204-064746-f73de1c8228942a1ac111e6ecce544c9/`。完整结果、日志与回执已读取，正式／构建 Adapter SHA-256 均为 `e529326e923fc00d0cc023ad3cc898433b566e1f7f043110561b7c8198f3e6cd`；有既存警告，未请求 Reload。

另有 `modules/adapter/windows_hud_map_text.inc::lend_hud_command` 和 `repeat_draw` 调用 `native_text_limit` 在 Mod 中截断文本；原调用本身已有截断条件，但当前实现仍由 Mod 计算截断，影响原生文字宽度和处理边界，待按已确认的原生接口整改。此项不因现有实现可编译而视为符合原生 UI 所有权要求。


2026-12-04 对 `4AECB0` 人物查看页的既有刷新路径补充具体待整改项：`native_component_binding.cpp::observe_parser` 保存整页词流片段及语法操作；`native_parent_cache_language.inc::paragraph` 在 `item_wait` 收到语言切换结果后复制 `current_paragraph_source()`，调用 `replace_paragraph_builder` 重演，再重入 `4B04E5` 原页面片段及可选 `4B0698` 预览。该路径使 Mod 保存整页内容并发起重建，尽管后续调用原生测高、面板和绘制，也不符合用户指定的原生 UI 生命周期。`native_parent_cache_language.inc::paragraph` 原注释称其不含 UI 快照，现已更正；代码仍待整改，当前未确认能够代替它的游戏原生文字重建边界。问题不因词条、来源关联、编译或发布而解决。没有运行游戏或测试。
