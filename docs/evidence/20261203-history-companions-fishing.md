# 随行者与荒野地图钓鱼消息

Windows 3.89.1 `42CDBB → 562ED0` 按原随行者及数量生成名称列表，`42CDF0` 将列表插入无法跟上并被留下的完整提示；复用同一函数为协助者生成列表的历史语法，包括数量、逗号、and 与原长度分支。`5638FC` 明确传入固定英文 `fishing`，`56390D` 填入原限制模板、`56391B → 4F6510` 显示，历史词库加入游戏句首处理后的完整文本。原随行者判定、地图、钓鱼动作与消息记录保持不变。

静态依据为 `windows-3891-native-full.asm`、`settlement-formats-implemented-sites.tsv` 和 `20261203-history-fish-helpers.md`。旧日志中专名及分隔符导致的身份歧义、原生 UI 所有权和高清目标待确认事项分别见 `20261111-message-history-missing-text.md` 与 `20261111-conversation-all-text.md`。未启动游戏、运行测试、编写测试或断言。

统一队列请求 `d2c538c60c96474e9ca8f645757f1f86`、批次 `cd0a5f52a58c4776936fea1198a662c1` 成功，已读取结果和完整日志。正式发布事务 `1e900f70a6bc4d98bc4e865ed0e6b617`，旧文件归档于 `回收/20261203-174139-1e900f70a6bc4d98bc4e865ed0e6b617/`。正式 adapter 与构建件 SHA-256 均为 `3703ab4ea5a0a32ba5f2a73ed8850b011aba010cdb7fe2252a9b3d9112585f3c`，正式词库与生成词库均为 `f607e1d7304295ab4bd50fac458943d2342bedeb80f2b70028ecf17f49741281`。编译有既存警告，未请求运行中重载。
