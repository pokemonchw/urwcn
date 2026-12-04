# 进入村庄和聚落的完整历史消息

Windows 3.89.1 `42DA47 → 48C6F0` 选取族属，`42DA55` 从原族属表复制名称，`42DA73/42DA9D → 562BD0` 加原冠词；`42DA85/42DAAF` 按原条件生成进入村庄或聚落的描述。`42DFE3..42E028` 可依据原状态直接追加 `you take a closer look at this area.`、`you encounter something.` 或不追加，最后 `42E02F → 4F6510` 消费同一完整缓冲。实时段落及追加已分别绑定，旧历史此前登记了未追加的动态描述，但未登记动态族属描述与两个后缀的组合。

现按 `a/an`、`village/settlement`、两个实际后缀及消息函数的句子大小写登记 16 个完整语法；不追加分支仍使用既有四条语法。族属只从历史正文经已有原族属词法解析，实际族属、地点与遭遇判定不变。原程序没有在前段省略号和追加文字之间插入空格，语法保留这个边界；中文使用正常句式。具体组合见 `modules/adapter/windows_message_history_village_encounter_forms.inc`，词条见 `translations/messages_embedded/values.message-history-village-encounter.zh-CN.tsv`。

静态证据见当前 PE 完整反汇编、`20261020-message-appended-boundaries.md` 和 `20261112-message-log-handcraft-native.md`；既有 UI 所有权违规及高清目标待确认事项见 `20261111-conversation-all-text.md`。未启动游戏、注入、模拟操作、运行测试或创建测试及断言。

统一队列请求 `8986b9f3041d40e09cf76e586193a32b`、批次 `556d50eeeead4ef699e2fdae5f2f4a16` 编译成功，结果和完整日志已读取；事务 `9e2dc4bdb86e40929a9f5f59ef556107` 正式发布，旧件保存在 `回收/20261203-212050-9e2dc4bdb86e40929a9f5f59ef556107/`。正式／构建 Adapter SHA-256 均为 `e0f1c02c7c2e8cc603b02b77a6158dd733027c2916365eebd632e4480e3d346e`，正式／源词库均为 `a668991aacd02588e0c4a2e385a03dd68f7cb863b64a8a23fe60c85371304ddd`。编译有既存警告，未请求 Reload，未运行产物。
