# 消息显示生产者：身体、品质、体感与计数

对象为 Windows 3.89.1，PE SHA-256 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`。依据 `settlement-formats-implemented-sites.tsv`、`windows-3891-native-full.asm` 及只读 Ghidra 反编译 `20261203-cold-blacksmith-ghidra.c`。本次对实际消息格式参数域与现有词库域作静态比对，并逐点追踪生产者；不是仅处理截图出现的字符串。

- `406D49 → 4D4600 → 406D5B`、`4D6C85 → 4D4600 → 4D6C95`、`56C1B4 → 4D4600 → 56C1CE` 和 `583ACB → 4D4600 → 583ADE` 的格式参数是真实 BODYPART 构造结果。此前直接查 `message.value.bodypart`；这个域没有 BODYPART 词条，因而丢失已记录的资源结果。此处改为消费函数返回值的来源；**后续核查发现当时尚未将资源来源传过函数内部复制，不能据此视为完整修复**，具体遗漏与后续修改见 `20261203-cold-bodypart-copy.md`。
- `4DC790` 的 `4DCCB9` 的第二个字符串并非上面的 4D4600 结果，而由原 `4DC98C..4DCB87` 从原程序右臂、左臂、另一侧手臂、右手、左手、另一只手字段构造。保留该精确 `bodypart` 域并补入这些固定源词值。第一参数使用已有 `physical-requirement` 域。`4DCD1B` 的简短需求及历史中的两个完整格式都使用同一来源。
- `4622F7/462385` 两个格式调用各有两个原生格式分支，参数来自 `451510` 的物品品质结果；既有域名写为 `quality`，词库实际域为 `item.quality`。四项统一改为该真实域，不改变品质等级或原格式选择。
- 消息历史读取丢失原始表达式身份，故只按静态确认的完整 `F6510` 英文输出构造 `message.history`：BODYPART 的受伤和火烧、跌落距离与部位、身体要求与原生手臂/手结果，以及单独身体要求。部位词来自 `urw_combat` BODYPART 的 24 个资源值，数值按原 `%d` 所处非负距离分支消费；不从当前角色状态反推历史内容。
- `55FD00` 的八个饥饿状态，`4D55E8` 按原饥饿量选择句号或感叹号；`55FE60` 的六个口渴状态携带原标点。新增这些完整历史句式。空状态分支本来不显示消息，不新增文字。
- 原 `4BFF55` 的保留物品计数、`50801C` 的剩余数量、`520F58..520F7C` 的植物处理上限（原只选择 200 或 1000，并将同一个数传两次）也进入历史。日志原有分页、英文存储、显示缓存、选择与度量保持原样。

全部调用点以现有语义来源和原生消费者为边界，没有引入像素跟踪、位置表、重放、测试、断言或通用兜底。对所有 `Kind::domain` 静态名称比对后，格式化表中不再使用缺失的 `quality` 域；`menu.section` 来源于 mod menudef，既有只读审查表记录当前安装资源无活动 section，仍不能推测用户 Mod 内容。既有 `native_footer_component.cpp:88`、`native_ui_scene.cpp:12`、`native_renderer_component_binding.cpp:39`、`windows_inventory.inc:7` 的原生 UI 所有权问题及高清目标待确认状态仍待整改。此批不能证明整个消息窗口及对话界面的其余来源已穷尽。

## 编译和发布

源码保存后，统一队列请求 `47e418360a9c4ca787ceea170e07460a`、批次 `40c9866ecc444b6197145dca8ec811f0` 成功；请求结果位于 `build/.compile-queue/results/47e418360a9c4ca787ceea170e07460a.json`，完整日志为 `build/.compile-queue/batches/40c9866ecc444b6197145dca8ec811f0.log`，20 条警告、无编译错误。正式事务 `85edcf5911cd4eea9b1fbae3825898e3` 发布 Adapter 和词库；旧 Adapter、词库、清单按原路径保存在 `回收/20261203-165335-85edcf5911cd4eea9b1fbae3825898e3/`。正式 Adapter 与构建件 SHA-256 均为 `3dbc71293246cb67dff9c938782971c41e03c79d6fe9b691f4e8c9773c9b2465`，正式词库与源词库 SHA-256 均为 `3d8541422e54ed602cfddb8692e85882ca3cfb9e271b243f2da7a7df96da9df2`。只读进程列表没有发现游戏进程，未请求 Reload。没有启动游戏或运行测试。
