# 对话和体感分支的进一步闭包审查

针对用户要求，不以截图中冷手与铁匠台词为范围。对象仍为 Windows 3.89.1，游戏 PE SHA-256 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`。只读反编译输出为本地 `20261203-cold-blacksmith-ghidra.c`，前次完整对话函数和任务生产者分别保存在 `build/analysis/conversation-20261111/` 及 `operand-closure/`。既有 `20261111-conversation-all-text.md` 的 334 个完整显示调用和 15 类任务构造清单是继续追索的入口，不将它们的数量作为闭包或运行正确的证明。

## 本轮发现并修正

1. `5837B0:5842C8 -> 55F450` 在 `5842DB` 构造 `:%s` 后交给 `F6510`；游戏日志 `FE2B0` 读取去掉 `:` 的完整消息。实时的 13 条完整体感消息已有 `temperature` 词值，但历史 `message.history` 不包含它们。`values.message-history-cold.zh-CN.tsv` 现按原生完整输入加入全部 13 条；先前的部位、三级冻伤词条继续保留。
2. `49C7D0` 返回方向加距离，不是人物/村名。除 `53C220/53C480` 以外，原调用及显示实参还包括 `55173C -> 551775` 送信任务、`554B8C -> 554BC5` 森林少女叔叔、`556430 -> 556445` 与 `5568A5 -> 5568E0` 邻村人物，以及 `54D0E9 -> 54D0FE` 强盗踪迹；这些原先把地理参数标为任意专名。完整句式现在使用 `g` 地理类型，人物和原时间参数按各自类型保留。`54E9F7 -> 54EA0C` 的 `It was %s. ` 也是地点；其后 `54EA3B -> 49C300` 构造庇护所所在的地形区域，原两句作为同一段落追加，现两个地理参数及完整追加表达式均接入地理产生式。
3. `54BA30` 将 `49B040(0)` 返回的地区复制至 `local_70c`，用于强盗活动区、目击者叙述、强盗索财和区域传闻四个完整台词。四句原来按专名保留地区原文，现使用 `g`；实际 NPC 名仍保留原字段。
4. `49C300` 完整反编译确认地形面积可为空、tiny、small、large；邻接不同地形时生成边界地貌及方向，其他情况生成地区面积。已有 `geography.size`、`terrain`、方向和 `geography.format` 产生式接入这两个原生完整格式；不另行计算地形或方向。

上述源句及其参数位次分别见 `translations/messages/conversation.zh-CN.json` 和生成的 `modules/adapter/windows_conversation_forms.inc`。全部保持原始英文任务字段、随机选择、任务动作及原生显示调用；中文只在对应完整原生显示输入处投影。专名不因不是截图中的字面量而改变。

本次只静态审阅了上述可追溯来源，不能由此宣称其他对话生产者或整游戏消息已穷尽。`native_footer_component.cpp:88`、`native_ui_scene.cpp:12`、`native_renderer_component_binding.cpp:39`、`windows_inventory.inc:7` 的既有 UI 所有权问题和原生高清目标未确认状态仍见 `20261111-conversation-all-text.md`，本次未修复。没有启动或操作游戏，没有运行测试、测试脚本或断言。

## 编译与发布回执

根统一队列请求 `2fc79762ba2d4cc99521392d9e6d8204`，批次 `8ac3b2744bc941dfb5f081f2596a9799`，结果文件 `build/.compile-queue/results/2fc79762ba2d4cc99521392d9e6d8204.json` 成功；完整日志 `build/.compile-queue/batches/8ac3b2744bc941dfb5f081f2596a9799.log` 有 20 条警告，无编译错误。正式事务 `b12b055223b142b2a05f62c26a1a007a` 已更新 Adapter、Catalog 和消息词库，旧件在 `回收/20261203-161853-b12b055223b142b2a05f62c26a1a007a/` 按原路径保留。正式 Adapter 和构建产物 SHA-256 均为 `5e0a35f1a982bb16be29e1d9b908881ef661455a883784b75fa22eafe0732d2e`；正式词库和源词库 SHA-256 均为 `fae78ce7c6c0d82c694220a723e262cf77f9bea85c725946633f31ee4dd103d2`。发布前没有发现游戏进程，未请求 Reload，没有 Applied 回执。
