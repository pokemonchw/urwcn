# 聊天界面的标题、NPC 称谓与聊天菜单漏译

2026-12-04 对标题绘制的所有权补正：原 `4F9006..4F9019` 在度量入口取得完整文字宽度后，由游戏减半并计算传给 `50E5A0` 的左坐标。此前 `module.cpp::centered_text` 把该左坐标和测量宽度换算成中心，而 `draw` 又让渲染层按栅格宽度重新计算左坐标；因此下文“原生管理中心”的描述不完整。现移除 `draw` 中这一额外中心换算，当前文字调用及其描边偏移直接使用原生传入坐标；资料页标题也不再为该绘制作用域单独保存中心。原宽度扩展仍在原调用处提供文字度量，原减半和坐标计算不变。

这只撤销本次文字绘制中的二次定位：`centered_text` 仍向现有 `native_component_binding` 提供中心信息，组件模型、对话整段重建、父缓存、其他 renderer 路径和原生高清目标仍有已记录的待整改问题，不能将这一改动概括为完整 UI 所有权或高清目标已解决。旧 `Active` 结构字段仍保留供兼容状态交接，但本绘制路径不再读取它们调整位置。

随后单独收窄聊天标题使用的 `4F9019` 入口：`windows_skills_spells.inc::ws_heading_text` 不再调用 `centered_text` 测量整段文字或登记中心，仅建立本次原生文字绘制所需的作用域。`4F9006` 的中文度量及原 `4F9013..4F9019` 的减半、坐标与描边调用保持；其他 `centered_text` 调用及组件中心记录仍待继续审查。源码保存后统一队列请求 `5f161d80d78244ee88c74198bddf3b03`、批次 `a7d66ddce64d4c839945667161c5a327` 编译 Adapter 成功，并以事务 `20895a55d0a9451b859f3c89be7af775` 正式发布；旧件在 `回收/20261204-050911-20895a55d0a9451b859f3c89be7af775/`。已读取结果、完整日志及回执，正式与构建 Adapter SHA-256 均为 `cc0444b7f566b8e595bd5681cdbba70e33fedb421044c55866f7a9e78a47a57e`，词库未变。编译有既存警告，未请求 Reload；没有启动游戏或测试。

源码保存后，统一队列请求 `f1977cb07c4d4519b6df3820d3daeb41`、批次 `ba7773eed3444e1791c708050c0f969d` 成功编译 Adapter，并以事务 `8c991355004c424aac76dec1b318302c` 正式发布；旧件位于 `回收/20261204-050633-8c991355004c424aac76dec1b318302c/`。正式与构建 Adapter SHA-256 均为 `1c809769a3db0aedf90cfb8886a08f80a9563b3baf06446247bfb28e765306c2`；词库未变。已读取请求结果、完整日志和发布回执，编译有既存警告，未请求 Reload；没有启动游戏、运行产物或测试。

日期：2026-11-11，Asia/Shanghai。用户截图显示顶部 `Chatting with Kaumolais sage`、NPC 面板的 `Kaumolais sage`，以及右侧 `Chat mode` 菜单仍为英文。本次对象为 Windows x86《不真实的世界》3.89.1 / Steam Build 26139145；原 PE SHA-256 为 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`。以下地址均为 RVA，反汇编文件保留 VA，基址 `400000h`。

仅阅读用户截图、磁盘 PE、Ghidra 反编译及源码，不启动或操作游戏，不注入、模拟输入、运行产物或测试，不写测试用例、测试脚本或断言。兼容业务交接使用用户已经授权的驻留发布事务。

## 原因和完整可见来源

此前 `native_conversation_language.inc` 已支持双方原生对话构造、UTF-8 姓名和语言重建，但名称消费者只做 Unicode 原文转换，没有消费已经存在的 NPC 中性语义来源。右侧 `Chat mode` 的真实 Menu 也没有绑定译文。已有原生构造和重建支持不能证明这些文字已经汉化。

完整函数提取由 [chat_ui_Decompile.java](chat_ui_Decompile.java) 在已有 3.89.1 Ghidra 工程中以 `-readOnly -noanalysis` 执行，声明真实 fastcall 参数后提取 `134150/134200/1342C0/146200/AD4F0/F8F80`；结果保留于本地 `build/analysis/chat-ui-3891-ghidra.c` 和忽略提交的同目录 C 文件。逐指令依据为 [人物面板和标题构造](20261111-chat-ui-panels.asm)、[聊天菜单构造和动作](20261111-chat-ui-menu.asm)、[标题带度量与绘制](20261111-chat-ui-heading.asm)。

| 原生边界 | 已确认语义与本次处理 |
| --- | --- |
| `1342E5 → 1127C0` | 原生对话背景，沿用既有完整 owner 生命周期 |
| `134174 → AD4F0` | 实际 NPC 索引、flags=4，已有语义观察器保留描述、文化与已知姓名的组合 |
| `13418E → 116270` | 原 NPC Panel 的完整名称参数，接入上述原表达式；`Kaumolais sage` 复用已有“考莫智者” |
| `134242 → 116270` | 玩家姓名，沿用既有 Unicode 显示，姓名不改写 |
| `1342F8 → AD4F0` | 顶部标题所用的同一命名函数和 flags=4 |
| `134307 → 10D0` | 原格式 `Chatting with %s`，新增 Hook `18800`，原 sprintf 完成后只绑定原格式与真实 NPC 实参的中性表达式 |
| `134312 → F8F80` | 完整顶部标题消费该表达式，显示“正在与考莫智者交谈”；原栈缓冲保持英文 |
| `F9006`、`F9019 → 10E5A0` | 复用既有完整字宽扩展及标题文字接口，原减半、中心坐标、标题带和描边由原生管理 |
| `146F80 → CF790` | `Chat mode`，kind=6，绑定“交谈方式” |
| `146FAA/146FB9/146FC8/146FD7/146FE6/146FF5 → CF990` | 原 G/A/C/H/D/T 六项，分别绑定“打招呼／问路／下达命令／请求帮助或结伴／交付物品／交易物品” |
| `14702B → CF990` | 原条件出现的 B 项“购买动物”；原动物可交易条件保持 |
| `147037/147046 → CF990` | 原空分隔行保留，`ESC.Exit` 只翻译后缀“退出” |
| `147050 → CFFB0`、`147055 → D1120` | 原完整菜单绘制、等待和动作分派，按键与动作值保持 |

`AD4F0` 的原描述、姓名是否已知、flags=4 的 `%s the %s`／`%s called %s` 组合继续由既有 `windows_message_values::npc_source` 产生完整语义；不是只对截图中的一个英文名字替换。NPC 正式词库的 `Kaumolais sage → 考莫智者` 已存在，本次不新增或猜测 NPC 字段。

继续按 `4AD57A..4AD5A4` 和 `4ADA31..4ADB17` 分开标题所用 `flags=4` 的名称选择：角色参数为 `-1` 时返回 `human`；其他情况先按记录类别及原标志构造描述 `D`，再依据 `+1DCh` 的第 0、1 位以及原调试字段决定直接使用 `D`、`N the D` 或 `D called N`。第二位分支在第一位分支之后执行，若置位则使用后者的组合；原生姓名 `N` 不翻译，`D` 使用该次实际描述的 `npc` 词值。条件、原文及已有中文格式见 [人物标题名称分支](20261204-npc-heading-name-branches.tsv)。`-1` 是该函数本身的分支，不据此断言聊天标题会传入它；描述生成、人物状态、原字段及语序选择不变。没有启动游戏或测试。

2026-12-04 继续从当前 PE 只读反编译标题相关角色的生产者：`4CECB0` 根据原条件将 `58E38C` 族属表项或坐标字段为零分支的 `wandering` 写入 `634C930`；`4CEDEC → 4C55F0` 和 `4CEDF6 → 4C5810` 分别用该值构造 `%s craftsman` 和 `%s blacksmith`，并由原生 `toupper` 将首字母大写。`4AD4F0(flags=4)` 使用实际角色记录的描述和姓名；原游戏仍决定角色生成、是否知道名字以及显示何种组合。由 14 个族属表项和 `wandering` 构成的 30 个候选称谓及正式 `npc` 词值列于 [铁匠与工匠称谓表](20261204-native-smith-craftsman-names.tsv)，均有非空中文；该枚举不声称每个组合都能由当前地图生成，也不包含自定义人物描述。提取器为只读 `conversation_Operands.java`，函数结果保存在 `build/analysis/npc-label-20261204/`；没有启动游戏或测试。

继续按同一原生族属表和 16 个角色称谓回查中文：`Islander`、`Vagabond`、`Forester` 的既定译名已经表示人，原来的“岛民工匠／流浪者铁匠／林地居民林人”等直接连接不够明确。现将这些真实族属加角色的完整词值改为“岛民中的工匠／流浪者中的铁匠／林地居民中的林人”等，并同步该类人物名称在材料、遗体来源中的已有完整词值及两个称谓候选表；单独的原 `wandering` 分支仍译为“流浪的……”。族属、职业、名称选择、游戏数据和原文不改变。候选并非所有状态都可达；这项修订不解决对话重建及高清目标待整改问题，也没有运行游戏或测试。

词库生成后与上一正式词库逐键对照，共 612 个既有词值变更，限于上述三种族属角色名称的 `npc`、`material`、`material.animal`、`material.field`、`material.cut`、`material.cut-native` 域及其已登记大小写、腐败形式，没有新增键。统一队列请求 `98cb26703a614554b5f837d582ed3410`、批次 `b06d601f17114b7ba06dd31bbccb82b4` 完成 Catalog 编译，事务 `2f21515445524f14a4bbb5f4065214ce` 正式发布消息词库及发布清单；旧件在 `回收/20261204-053431-2f21515445524f14a4bbb5f4065214ce/`。正式与生成消息词库 SHA-256 均为 `5a4c57d02b2d2a82ab6e2e2bc915702d0498ce71c13b94c152512771eaea29ec`；Adapter 和 HUD 词库未由本批替换。结果、完整日志及发布回执均已读取，未请求 Reload，没有启动游戏、运行产物或测试。

另只读当前安装的三份 `CONSTANT.CRE`，其类别 1 非空基础描述合并去重为 13 种流浪人物称谓，均有非空正式 `npc` 词值。文件原型并不等于当前对话对象，不能凭这些记录推断自定义人物或所有运行中描述。

又沿 `4CECB0` 的原角色分派继续提取称谓生产者：`4C3CC0` 选择 `Housewife/Woman/Maiden`，`4C5320` 选择 `peasant/tribesman`，`4C66C0` 选择 `woodsman/hunter`，`4C7C70` 选择 `sage/shaman`，`4C7DD0` 选择 `boy/girl`；`4C5B00/4C6140` 分别构造 `adventurer/robber`，`4C4FB0` 构造 `Old %s man`。加上工匠和铁匠，按前述 15 个原族属来源与这些固定角色词枚举出的 240 个候选称谓均在正式 `npc` 词库中有非空值，明细见 [人物称谓候选表](20261204-native-villager-name-candidates.tsv)。其中妇女和儿童分支保留原前缀大小写，其他已确认分支使用原首字母大写或整句小写后再大写；表中包含由于原族属、身份或随机条件可能不可达的组合，不把候选当成已执行分支。该范围不包含其他角色生成器、存档自定义描述或原生重绘；未启动游戏或测试。

继续只读反编译 `4CECB0` 分派表中的 54 个直接调用角色生成函数，从其中直接写入角色临时记录 `+8` 描述起始处的静态字面赋值提取 43 个候选，包括直接常量、原数据区字符串和牛／公牛覆盖分支；原始大小写和首字母小写形式均能在正式 `npc` 词库找到非空值，见 [角色固定描述候选表](20261204-native-actor-literal-candidates.tsv)。首次只提取了前 45 个调用，复查完整分派区间后又提取末尾九个，此处数字和表已包含两批结果。这些是可静态识别的写入候选，不把后续覆盖、动态角色描述、全部动物性别／幼体组合或分派表以外的写入视为已穷尽。只读提取过程已丢弃 Ghidra 工程改动，未启动游戏或测试。

末尾三个生成器并非直接将字符串赋给记录：`4C4380` 从局部复制 `Beautiful maid`，`4C4620` 按原随机选择 `Man with long black hair` 或 `Long-bearded old man`，`4C4C40` 按原随机选择 `Old man with long grey beard` 或 `Long grey bearded old man`，再复制到相同的 `+8` 描述。上述五个实际候选及其首字母小写形式也有非空正式 `npc` 词条，现补入同一候选表。未据局部数据外推角色身份或覆盖其他生成器；未运行游戏或测试。

沿动物称谓继续追到原生幼犬组合：`4CECB0` 的类型 `26Ah` 分派至 `4CBBD0`，该生成器在描述字段写入 `Dog`，并在原 `[young]` 条件下设置幼体位；`4AD4F0` 再以该字段和 `puppy` 构成 `dog puppy`。此前伴随源把 `Dog` 和 `puppy` 的译值连接成“狗小狗”，已登记的完整词条也译为重复的“狗幼犬”。现仅对同次原类型为 `26Ah`、实际描述为 `Dog` 的幼体分支使用完整 `dog puppy` 词值“幼犬”；其他实际描述继续使用原组合，专名、原英文和游戏条件均不变。大小写两种完整词值同步修正，历史静态词法也沿用该完整词条。

对安装目录中两份当前角色原型文件及一份历史备份的 `CONSTANT.CRE` 按已确认的 `568h` 记录长度、`+0` 活动类别、`+8` 描述和 `+BCh` 类型只读提取，三份文件的 `26Ah` 活动原型各有一条，描述均为 `Dog`。这与上面的 `4CBBD0` 原生成结果一致；原型文件不等同于运行中角色数组，因此此项不排除自定义或其他来源的描述，也没有据此添加推测性的名称分支。未启动游戏或测试。

另对其中一份原型文件的 42 种非人描述，按 `4AD4F0` 的原类型分支列出幼体候选：牛／鹿类使用 `calf`，猪类及羊类使用各自完整幼体称呼，狗使用上述已确认完整称呼，其余按 `cub` 组合。各候选的基础与幼体中文词值均非空；若对应完整词值已存在，它与本次组合译值一致。这是原型与原条件可构成的候选对照，不表示所有原型都能出现幼体，也不将原型数据当成当前人物状态；未运行游戏或测试。

同一原型集合再按成年雄性和雌性条件列出 84 个候选，包括熊、猪、羊、狗、驯鹿和驼鹿的专门构词；候选基础译值均非空，已存在完整词值的组合与其一致。原性别标志、类型及描述仍由游戏选择，不据此声称所有候选都可到达。未运行游戏或测试。

源码和词库生成后，统一队列请求 `a802f791282c42bf84d8b9aa8bc3b42f`、批次 `142499fd88a54b24990104eb8b5fa3be` 成功编译 Adapter 和 Catalog，以事务 `6188a31165b3456ea6a812d32bd8811a` 正式发布；结果、完整日志及发布回执已读取，旧件位于 `回收/20261204-020954-6188a31165b3456ea6a812d32bd8811a/`。正式和构建 Adapter SHA-256 均为 `551b4487c6b2fd9ed23a5e25ab742356a8070716ce0c79d213de0cf59d718950`，正式和生成词库均为 `3b9f212488ac255ddbbe57537c946555107cf11125a8ac487b700ef8a84ccf20`。编译有既存警告，未请求 Reload，没有启动游戏、注入或运行测试；既有 UI 所有权与高清目标问题仍待整改。

原 `4AD4F0` 的成年驯鹿两种性别分支在实际描述后分别追加 ` stag` 或 ` doe`，既有伴随源也按同样顺序连接，但两个词值原译“雄鹿／雌鹿”会产生“驯鹿雄鹿”等重复称谓；完整历史词条已使用“驯鹿（雄性／雌性）”。现将这两个专用于 `npc` 后缀的词值改为“（雄性）／（雌性）”，原类型、性别、描述和英文连接不变；其他词域的材料词值不改。词库请求 `e3d9df1eed4b415fb67808917bb5b096`、批次 `9510c52cdc6646b5a3ddc38f8925718f` 成功编译 Catalog，并以事务 `f158cfc2d2374a8fab311c3b56d9ff3f` 正式发布，结果、完整日志和回执已读取；旧件位于 `回收/20261204-021032-f158cfc2d2374a8fab311c3b56d9ff3f/`。正式与生成词库 SHA-256 均为 `4a375f6aff8f429548bb35566701e062b0b15c636c57c6e2fd2dcc6013efdd04`；Adapter 未改，正式与构建件仍为 `551b4487c6b2fd9ed23a5e25ab742356a8070716ce0c79d213de0cf59d718950`。未请求 Reload，未启动游戏或测试；既有 UI 所有权与高清目标问题仍待整改。

## 实现、度量和当前窗口迁移

`windows_conversation_text.inc` 使用已有原生生产者关联的表达式，分别在 NPC Panel 与完整标题 CALL 绑定 `native_message_expression`。原文、业务数据、原 sprintf 和原返回值保持。中文只借用于当次完整组件调用，返回时按既有 token 释放；英文模式仍使用原姓名与既有 Unicode 原文显示。新增格式 Hook 只注册于静态确认的 3.89.1，既有 Hook 编号、驻留 ABI 和序列化格式不变。

`module.cpp::bind_chat_mode_menu` 读取同一真实 Menu 已接受的 header、原行数和 E8 行记录，按每条原记录的点号分出实际键帽与完整标签，给原 Menu 的中性文字资源绑定 `menu.title/menu.label`。原空分隔行来自确切的 `147037`。没有绘制序号、固定行槽或按动作猜文字的替代表；行数、条件、布局、命中和选择均归原生 Menu。

普通 `CFFB0` 在实际标题消费者绑定同一完整菜单资源。当前已打开的英文菜单在兼容交接后，`native_generic_menu_language::menu` 的确切 caller `14705A` 在既有完整重建前补绑定该原 Menu 的来源。此步骤必需：`native_menu_component::paint` 同步物化期间不再调用普通 `before_consume` 回调，单独修改普通回调不能更新已经打开的菜单。之后既有 `native_conversation_language::rebuild` 完整重建原背景、双方 Panel、肖像与已接受对话，再由原 `CFFB0/D0650/D1167` 消费当前菜单、选择和缓存。没有重新执行 `146200` 的 NPC 业务复制、随机对话生成、输入或交易动作。

文字经现有双字节显示编码、完整字体度量和实际输出密度字形接口提交到原生主表面；标题复用 `F9006` 的度量操作数扩展，Menu 选择框复用 `D07FB/D0A49`，后缀及键帽仍走原 `114680/10E5A0`。`native_targets::promote` 的实际主表面密度契约继续使用。没有新增低分辨率文字放大、SDL 像素扫描、绘制贡献记录、延后重放或 Present 前叠字。

新增资源位于 `translations/messages_embedded/values.chat-ui.zh-CN.tsv`，共10条，同步追加到正式消费的源词库 `catalog/zh-CN/messages.tsv`；保留已有词库顺序与内容，没有运行依赖旧 PE 文字地址的全量生成脚本。

## 既有待整改项

- `native_footer_component.cpp:88` 起的主菜单署名仍由 Mod 计算字宽、间隔和 x，影响原生布局所有权，待整改；本次聊天不调用该路径。
- `module.cpp` 的 `enter_component_paint` 曾从面板输入计算 About 按钮中心并改写原坐标；该历史例外已按现行约束移除，见 [按钮定位记录](20261110-about-button-position.md)。
- `native_ui_scene.cpp:12` 起的历史 Child/Container 集合及序列化仍保留，完整退役待整改；本次重建使用原完整 conversation/Menu，不遍历该集合绘制页面。
- `native_renderer_component_binding.cpp:39` 起 Owner 的 children 集合及 `paint` 历史组件物化仍保留，影响既有 renderer 缓存所有权，待整改；本次不新增 renderer 子项或走该集合重绘。

## 交付状态

源码和10条源词库修改已保存，通过根统一入口完成一次配置、一次增量编译及正式兼容热发布。Adapter 重新编译和链接，Catalog 目标完成且 DLL 沿用原内容；日志保留20条既有函数指针转换、extern 初始化、未使用项及缩进警告，无编译错误。提交后至所属批次完成，没有继续修改本批源码。

```text
.toolchains/powershell/pwsh -NoLogo -NoProfile -NonInteractive -File ./build.ps1 -Toolchain MinGW -Module adapter,catalog -Reload -TargetPid 468 -WinePrefix '/home/lulika/.local/share/Steam/steamapps/compatdata/2517506103/pfx' -WinePath '/home/lulika/.local/share/Steam/steamapps/common/Proton - Experimental/files/bin/wine'
```

| 项目 | 回执 |
| --- | --- |
| 请求 ID | `9842bbb0e1d24f7da777d403de833d8f` |
| 批次 ID | `def00531ce004dfda542034759e2b9e9` |
| 编译结果 | `build/.compile-queue/results/9842bbb0e1d24f7da777d403de833d8f.json`，`Success=true`，`PublishRequested=true`，`ReloadRequested=true` |
| 完整批次日志 | `build/.compile-queue/batches/def00531ce004dfda542034759e2b9e9.log` |
| 正式事务 | `24d811f7471c49a586b33b6a5e872a3c`，2026-11-11 09:35:49（Asia/Shanghai）完成 |
| 发布结果 | `build/mingw-x86/stage/24d811f7471c49a586b33b6a5e872a3c/publication-result.json`，`success=true`，`applied=true` |
| 正式替换 | `package/modules/urwcn_adapter.dll`、`package/catalog/zh-CN/messages.tsv`、`package/release.json` |
| 旧件归档 | `回收/20261111-093548-24d811f7471c49a586b33b6a5e872a3c/package/`，三件先归档再替换，保留原相对路径 |
| 当前进程 | 只读进程表取得宿主 PID `3145474`，已有 Proton Mono 解释器只读枚举得到 Windows PID `468` |
| 兼容交接 | PID `468` 返回 `ReadyToPublish` 后返回 Catalog 第2代和 Adapter 第2代 `Applied` |

已完整读取请求 JSON、批次日志、正式发布 JSON，并读取正式文件、构建件、源词库和旧件的 SHA-256。

| 文件身份 | SHA-256 |
| --- | --- |
| Adapter，正式件／构建件／清单／Applied 一致 | `1a28446a9c072657223e7979074bc3b4b81a9f0aa9974b6b01f39ffbbee3f8bd` |
| messages.tsv，源词库／正式件／清单一致 | `c8b670d7fc349fd346ef323da6e8d3be09a67af78f56e8e87fe537549aec6d53` |
| 已归档旧 Adapter | `b255665b40c9efec848e07cca11b5771176f1932f20a81a7eaeed0342c46f17d` |

源码修改、产物编译、正式位置发布和当前进程兼容交接均完成。根 `urwcn_launcher.exe` 使用同一正式包，没有平行修复目录。没有启动、关闭、重启或操作游戏，没有运行测试或自行验收画面；`Applied` 证明模块交接完成，实际文字和画面由用户验收。
# 对话标题翻译不可用时的原生文字输入

`53418E → 516270` 的 NPC 面板标题及 `534312 → 4F8F80` 的会话标题使用同一 `bind_conversation_text`。该入口已开启标题文字作用域；标题后续经 `shared_title_text → 50E5A0` 进入完整文字度量和绘制，中文模式的 `metrics/draw` 使用中文传输解码器。原生名称可以包含单字节北欧字符，而旧的 `unicode_title` 只在识别到多字节 UTF-8 时借用编码，不能保证翻译不可用的完整原生标题被该中文解码器消费。

现仅在已授权的翻译不可用状态，将本次原生标题解码为 UTF-8，再编码并借给同一个原调用；面板尺寸、标题位置、测量和缓存仍由原生流程管理。该修正不改变原角色名称、游戏内部数据或其他错误状态，也不解决既有对话重建和原生高清目标待确认问题。依据是当前源码与静态调用链，未启动游戏或运行测试；源码编译与正式发布另记。

统一队列请求 `cd8d03a2d2eb4c8088c70f3bd4fe1a5d`、批次 `fbe2f8d952b441a29d4a883e45739939` 编译 Adapter 成功，事务 `dadb2a5fbdd74c0691159175cd7004a3` 已正式发布；旧件位于 `回收/20261204-061557-dadb2a5fbdd74c0691159175cd7004a3/`。结果、完整日志及发布回执已读取，正式／构建 Adapter SHA-256 均为 `4b3f5d51941d143158392570a542a3c6b7bd4440ea7803b786611de57333de11`。有既存编译警告，未请求 Reload，没有运行游戏或测试。
