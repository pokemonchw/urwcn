# 树皮采集、工具评价与冷感：截图分支完整提取

日期：2026-12-03。范围是用户两张截图中的工具评价、冷感消息、树皮采集消息和物品列表中的树皮名称。目标为安装中的 Windows 3.89.1，原 PE SHA-256 为 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`。本记录不将这些入口的闭合扩大为整个消息区或整个物品系统已经完成。

使用只读 Ghidra 工程重新完整反编译 28 个函数，而非仅检索截图中的英文。提取器为 [bark_tool_Decompile.java](bark_tool_Decompile.java)。完整 C、每个函数的所有直接调用和入向引用保留在本地 `build/analysis/bark-tool-20261203/complete.c`；该次指令数据引用原始记录为同目录 `complete.c.literals.tsv`。后者还含编译器在字符串中间取字和内部跳转表的原始引用，不能将每行都当作完整可见文本。具体语义和译文库存见 [文本分支表](20261203-bark-tool-texts.tsv)。原指令依据为 `build/analysis/windows-3891-native-full.asm`。

28 个函数：`461CF0 / 518760 / 5837B0 / 55F450 / 4D4600 / 451510 / 451770 / 452640 / 562BD0 / 448EF0 / 4BE870 / 4BEB50 / 4B2640 / 4B1460 / 4BD920 / 55E2C0 / 518170 / 5229B0 / 461190 / 55EFF0 / 55F400 / 448D50 / 4192D0 / 4192A0 / 4F7820 / 4DC790 / 4259E0 / 48A2F0`。Ghidra 对部分含安全 cookie 的返回函数推导为 void；其实际 EAX 返回和表选择另对照原指令，不把这个类型推导当作无返回值。

## 树皮动作所有出口

`518760` 按原生位置和朝向选择目标；相邻目标不符合树木标志时，`4F7820` 使用 `tree to peel bark from` 提示进入原目标选择界面。`4192D0` 读取树状态，`4192A0` 检查该树的树皮采集位；二者自身没有新增正文。`4DC790` 处理行动姿态和身体能力，其原生所需部位、动作及阻止／允许但缓慢提示沿已有消息源处理。

| 分支 | 完整原文／原生模板 | 中文处理 |
| --- | --- | --- |
| 已剥过 | `!The bark has already been harvested from that tree.` | 既有固定消息 |
| 树种不支持 | `!Bark can be harvested only from birch, alder, aspen, rowan or pine trees.` | 既有固定消息；五树种原判定不改 |
| 非松树且月份不在 4..8 | `!It is not possible to peel bark from a %s at this time of the year.` | 原 `407730 → 4D4020` 地形参数 |
| 上述季节限制后的说明 | `_The best season for harvesting bark is early summer.` | 既有固定消息 |
| 松树／桦树的原小树地形 | `!That's only a %s and doesn't provide proper bark.` | 原地形参数 |
| 桦树两种选择 | `Peel in long strips` / `Harvest as sheets` | “剥成长条”／“剥取整片树皮”；原 S/H 值保留 |
| 选择说明 | `?Birch-bark can be harvested either as long, narrow strips or as sheets.` | 既有固定消息 |
| 选择窗口 | `BIRCH-BARK PEELING OPTIONS` | 原通用菜单标题源 |
| 需求／工作显示 | `Knife for peeling bark` / `HARVESTING BARK` / `TIMBERCRAFT` | 原需求记录、工作活动、技能词源 |
| 取消／选工具失败／工作中止 | 无新增采集完成正文 | 原返回；`4259E0 → 48A2F0` 决定工作及中止，不补造文案 |
| 完成 | `+You managed to harvest %s from this tree.` | `452640 → 562BD0` 实际产物名与原生数量 |

松树全年使用原生 `local_60c` 分支，`518E24` 以实际 `55E2C0` 树种写入 `[NAME:%s bark chunk]`。当前采集入口在该分支树种为 pine。桦树 S 路由 `4BE870` 写 `Birch-bark strip`、编号 `197h` 和长度单位；H 路由 `4BEB50` 生成 `birch-bark` 和 sheet 单位。桤、山杨、花楸同样进入 `4BEB50`，分别生成 `alder bark / aspen bark / rowan bark`。这些构成该动作的六种产物分支。

`4B1460` 清空原描述记录，`4B2640` 解析原 NAME/TYPE/WEIGHT/MATERIAL/TILEGFX 等标签，随后 `4C0AC0` 保存原 `ACh` 记录；这些内部标签继续用英文。`451770` 消费实际名字，`55EFF0/55F400` 处理单复数，`452640` 构造数量、长度和 sheet／strip 单位，`562BD0` 决定冠词。新中文只在现有名称与显示消费者产生。

截图的准确基础名是 `pine bark chunk`，多件为 `pine bark chunks`。单独增加 `pine bark` 不会匹配这个基础名。本次补充精确基础名和桦树皮条；共享会话中其他名称提取已同时补入原生动态树皮词值，本次保留这些修改。新增 `windows_message_bark_lexemes.inc` 将该六种产物及实际单复数、首字母大小写接入历史／对话共用物品语法，所以完整历史 `25 pine bark chunks` 不会因基础名缺词而整句缺译。数字、尺寸、冠词、单位和已保存的英文仍由原生产者提供。

## 工具评价全部选择

`461CF0` 的原适用性由 `461190` 结果计算，指针表 `58E444[0..5]` 为：空、`a very unhandy`、`an awkward`、`a tolerable`、`a satisfactory`、`the right`。原生有三种前句：

- `%s is %s tool here`，其中第一个实参经 `the %s` 包装。
- `For one step that %s is %s tool`，同一工具曾用于另一步骤时选用。
- `%s is used`，适用性为零时选用，后续原条件也可能抑制整句。

适用性至少为 3 的品质后句为 ` but suffers from %s quality.` 或 ` and its %s quality certainly helps.`；适用性较低的两句为 ` and, what is worse, of %s quality.` 或 ` even though its %s quality counts.`。中档品质、原重复工具条件均可把后句改为一个句点。原函数还按同一工具、适用性、品质三元组抑制重复消息，空物品及适用性零的特定条件清空整句。全部继续由原函数执行，不新增重复判断或缓存逻辑。

`451510` 按原物品类别选七张五档表：

| 原表 | 五档原值 |
| --- | --- |
| `58EFE8`，武器 | crude / rough / decent / fine / masterwork |
| `58F010`，普通物件 | crude / rough / decent / fine / masterwork |
| `58EFD4`，食物 | awful / bland / decent / tasty / delicious |
| `58F04C`，容器 | leaky / rough / decent / fine / beautiful |
| `58EFFC`，衣物 | ragged / harsh / decent / fine / superior |
| `58F024`，其他 | poor / inferior / decent / fine / perfect |
| `58F038`，武器的原 subtype 6 | curved / rough / decent / fine / superior |

表内去重为 18 个词值。实时前句格式和两组拼接边界 `46232D..46235B / 4623BB..4623E9` 已存在于 `windows_message_formats.inc` 和 `windows_message_format_builders.inc`，此次没有增加重复钩子。四条中文后句改用连接标点，并避免已有品质词结尾的“的”重复。新增 `windows_message_history_tool_forms.inc` 和 `windows_message_history_tool_words.inc` 消费原日志的完整前句与后句，覆盖全部实际适用性、品质、单句点和原首字母大小写。历史只解析已记录文字，不读取现在的工具或重算评价。

调试分支的 `Kelpoisuus:%s`、`%s kätevyys: %d%% = %d  laatu: %d` 和 `use: %d%% maxqua: %d` 在既有格式表中；数值保留原参数。

## 冷感和检查限制

`5837B0 → 55F450` 有 13 档完整体感正文：freezing to death、freezing、numbingly cold、bitterly cold、cold、chilly、a bit cool、comfortably warm、rather warm、warm、hot、sweaty、sweating a lot。简短状态同一生产者选择；完整／简短模式、阈值和重复消息比较均不改。

身体部位从原 17 个索引选择，`4D4600` 再保留人、四足动物、蹄和鸟类的原部位键分支。安装资源的 24 个结果为 skull、eye、face、neck、shoulder、upper arm、elbow、forearm、foreleg、hand、paw、thorax、abdomen、hip、groin、thigh、knee、calf、shank、foot、hindleg、hoof、tail、wing。等级 1 生成 `!Your %s feels cold.`；等级 2/3/4 生成 `:You feel a %s frostbite in your %s.`，程度分别 minor / serious / severe。既有资源译文、`4D4774` 实际目标复制及实时格式参数已接入；历史 96 条完整部位正文及上述 13 条体感正文均列入本次文本表。它们没有采用当前身体状态来猜测旧消息。原函数中的计算与诊断格式也已在既有 `windows_message_formats.inc` 中登记。

`448EF0` 的非武器／护甲分支正是截图已显示中文的 `_Only weapons, armours and clothes can be examined.`。武器、护甲、弓弦和特殊武器检查走原资源与现有名称消费者；选项、物品编号、检查动作均未改变。

## 原生 UI 所有权与待整改项

本次没有增加坐标、布局、像素记录、绘制重放或独立界面。消息及物品文字进入已有原生完整文本、度量、分页和组件绘制路径。

已有违规／未确认边界仍明确记录：`modules/adapter/windows_inventory.inc:7` 的 `native_text_limit` 在 Mod 中决定截断，影响本截图所属物品选择器的排版所有权，待整改；`modules/adapter/native_footer_component.cpp:60` 起的手工间距／居中及既有 Scene/renderer children 生命周期问题，沿 [已有审查](20261111-conversation-display-correction.md) 待整改。原生高清目标接口尚未完成确认，不因此次文字补全而认定高清或全 UI 所有权问题已解决。

仅做反编译、反汇编、资源读取与源码处理；没有启动游戏、注入、模拟操作、运行测试、编写测试或断言。文本分支表共 243 条来源／译文记录，包含参数化语法，不把数字和各参数组合逐一展开为无穷文本。静态提取和编译均不能推定运行画面已经验收。

## 源码、编译与正式交付

源码及词源已保存；`translations/build-message-catalog.ps1 -ExistingLiterals` 生成消息词库 102048 项。随后根入口 `build.ps1 -Toolchain MinGW -Module adapter,catalog -Publish` 的请求为 `b4c32d0d0bb94adfb1c946f50e26d58b`，批次为 `8d6a2ddb18dd4d9abb781747e439f042`。已读取该请求结果 JSON 和该批次完整日志，配置及增量构建成功，无测试或产物运行。

正式事务 `6d50b453e7cb49e89ba04e15ffa984a2` 完成。当前正式 Adapter 的 SHA-256 与构建产物均为 `565bb62b253fd9e151d3b2ea1072bfb4461450a39b449292ead3eea26db5b69d`；静态读取该 DLL 可见本次 `message.history.tool`、`pine bark chunks` 与 `birch-bark strips` 常量。本批 Adapter 已由共享队列的先行编译更新，因此本请求的增量构建没有再次编译该目标；不能将目标无增量误报为本批另生成了一份 DLL。本事务实际替换的是消息词库和发布清单，旧件先移入 `回收/20261203-190945-6d50b453e7cb49e89ba04e15ffa984a2/`，保留原相对路径；正式 Adapter 已与本批产物一致，无需重复替换同一文件。

正式／源消息词库 SHA-256 均为 `8efb90360c6ebc3e9a55ae7321ead13299cda7e662d2d610f6a90ca58e1586ce`。正式位置为 `package/modules/urwcn_adapter.dll` 和 `package/catalog/zh-CN/messages.tsv`；没有创建平行修复目录。发布前只读进程列表未发现游戏进程，本批不含 Reload，没有声称取得运行中 Applied 回执。
