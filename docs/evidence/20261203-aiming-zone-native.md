# 瞄准部位菜单的原生分支与漏译修正

范围为《不真实的世界》Windows 3.89.1、Steam 构建 26139145 的 `Aiming Zone` 窗口，以及它提交的选择回显。原始 `urw.exe` 的 SHA-256 为 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`。下文地址均为 VA，首选基址为 `400000`。

Ghidra 只读反编译和原始指令保存在 `build/analysis/aiming-zone-20261203/`。其中 `native.c` 包含 `52C110`、菜单构建、资源展开和列表消费者，`text-paths.c` 包含 `529600` 的状态选择、`560CB0` 的资源查找、输入等待和段落消费者，`branches.asm` 记录原始指令及实参。PE 的 `5B0BA0`（`Aiming Zone`）在代码中的唯一引用是 `52D55A`，紧接着由 `52D564` 调用 `5002B0`。两个进入 `52C110` 的原生调用点为 `52FD44` 和 `530472`。

## 分支和文本

| 路径 | 原生内容与分支 | 中文 |
| --- | --- | --- |
| 标题 | `Aiming Zone`。窗口由 `5002DB → 4D3DB0` 生成大写显示副本，选择回显使用传入标题 | 瞄准部位 |
| 普通瞄准，`52CEA4 / 52CF58 / 52D016 / 52D0C9` | B `Body`、H `Head%s`、A `Arms%s`、L `Legs%s` | 躯干、头部、双臂、双腿 |
| 难度，`52C070` | 参数 1 为 `\| -- tricky`、2 为 `\| -- difficult`、3 为 `\| -- very difficult`，其他值返回空串。近战头／臂／腿传 1／2／1，投射攻击分支传 2／3／3，躯干无旁注 | 较棘手、困难、非常困难，保留原分隔符与旁注显示 |
| 精确瞄准，`52D1C0 → 52D215` | `58E97C` 指向 `neck`，查询 `BODYPART:neck` 后生成 N `Neck` | 颈部 |
| 精确瞄准，`52D2CB → 52D31F` | `58E970` 指向 `skull`，查询 `BODYPART:skull` 后生成 S `Skull` | 头颅 |
| 精确瞄准，`52D3CB → 52D41F` | `58E994` 指向 `thorax`，查询 `BODYPART:thorax` 后生成 T `Thorax` | 胸部 |
| 精确瞄准，`52D4CB → 52D51F` | `58E998` 指向 `abdomen`，查询 `BODYPART:abdomen` 后生成 A `Abdomen` | 腹部 |
| 特殊目标提示，状态 1 | `HITOPT_DEATHBLOW`。A deathblow is possible. You try to execute a carefully aimed strike to finish this unconscious victim. | 可以施以致命一击。你仔细瞄准，试图一击了结这个昏迷的目标。 |
| 特殊目标提示，状态 2 | `HITOPT_BUTCHERING`。Butchering is possible. You try to execute a carefully aimed butchering blow to quickly stun or kill this leashed creature. | 可以进行宰杀。你仔细瞄准，试图以宰杀的一击迅速击昏或杀死这只拴住的生物。 |
| 取消，`50048C / 50049B` | 原取消标志为 0 时追加空分隔行与 `ESC.Cancel`。选中 ESC 后在 `5007EC` 返回 0 | 取消，键帽保留 ESC |
| 选择回显，`500846 → 5008AB` | `#%s: %s`，使用原生标题与选中项。原代码移除 `\|` 后的旁注，取消直接返回 | 瞄准部位：所选中文部位。已保留的精确选择回显也能识别四种首字母大写写法 |
| 瞄准结束后的条件诊断，`52D6CF / 52D6FF / 52D70C` | 原诊断开关非零才提交 `? %s` 包装的 `strikeimpact %d maxdices: %d` | 打击冲击：%d；最大骰数：%d，沿用已有格式译文 |

`529600` 的正常返回值为 0、1、2。投射分支清零特殊目标状态。玩家进入瞄准构建时先写入普通四行，特殊状态非零时在 `52D110` 清空它们，再构建精确四行。通用部位代码含 `PAW` 到 `HOOF` 的条件转换，四个精确部位指针均不会命中它。`52BFD0` 仅在 1、2 时有非空提示，普通状态无提示。自动重复在 `52D538` 使用上一瞄准选择，NPC 的自动瞄准路径直接写入选择；这两条路径不弹窗。通用组件的图形预览和百科帮助要求原生行携带相应字段，瞄准行构建没有写入这些字段。`listhotkey %d - %s` 和 `got pos %d` 通过 `500E50` 写入诊断文件。

## 实现

`561B00` 返回小写资源文本，四处调用各自将结果复制到局部缓冲，对首字节调用 `toupper`，再交给 `4FFB30` 生成动作和标题式拼写。词库按资源名和原文的精确字节查找。此前 `windows_message_menu_echo.inc` 直接用 `Neck` 等显示拼写覆盖了查找节点中的 `neck` 等资源拼写，四条已有译文均无法命中。本次保留原资源查找节点，在外层文本表达式记录原生菜单采用的拼写。相同表达式供菜单行和本次选择回显使用。`windows_message_history_menu_words.inc` 将四个已记录的回显拼写接到现有部位译文。

原游戏仍决定行、键值与业务选择。菜单通过 `4CF990 → 4CFFB0` 进入原生标题、按键行和旁注消费者。说明通过 `562300 → 50EB40` 进入两次原生段落处理，分别测高和绘制。改动只涉及这两处词源绑定，沿用现有字形、度量、输入、分页与缓存接口。

此前审查登记的主菜单署名问题仍待整改。`modules/adapter/native_footer_component.cpp:58` 的署名绘制由 Mod 确定间隔、居中和坐标，影响主菜单署名对原生布局的依赖。`modules/adapter/native_ui_scene.cpp:12`、`:17`、`:29` 的历史 Child、Container、CacheRegion 数据用于模块交接，仍待退役。参见[此前战斗菜单审查](20261111-combat-menu-native.md#既有待整改项)。

## 编译与正式发布

通过统一队列 `build.ps1 -Toolchain MinGW -Module adapter -Publish` 完成一次配置和增量构建。请求 `1b6bb4207a6e4858ad172bfdcf515cc6`，批次 `4bd1a391d98947d8b57ae5f2e01b4d00`。已读取请求回执和批次日志，共 66 条编译警告、0 条错误。

发布事务 `1dc2499abb844f6db37cdc3829a8c69f` 已正式替换 `package/modules/urwcn_adapter.dll` 和 `package/release.json`。旧件移入 `回收/20261203-183810-1dc2499abb844f6db37cdc3829a8c69f/`，保留相对路径。构建产物、正式 DLL 和发布清单中的 SHA-256 一致，为 `71e8f1409a030810bfef7e59d6495084eb7c5c7338ea618ddbec215fca952f5c`。提交时无游戏进程，发布回执无运行时交接。未启动游戏、运行产物或执行测试。

GitHub 提交前将历史回显接至已提交的 `message.history` 四条现有译文。统一队列请求 `02453b2a4be34ab7920a6dd829d5441d`、批次 `1ba4609df51a4ba299fd402c1cfc3e64` 编译成功，20 条警告、0 条错误。正式发布事务 `03237301e23a4f67b61074bd12ff32fc` 替换同一 DLL 和发布清单，旧件移入 `回收/20261203-184034-03237301e23a4f67b61074bd12ff32fc/`。构建产物、正式 DLL 和清单的 SHA-256 一致，为 `40131ba13f5d933a2fed7e600adbdcc657253ca92c9fffba4c3fc5d50369e1a0`。本次发布无运行时交接。
