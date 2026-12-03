# 原生转移物品诊断消息

Windows 3.89.1 `42D2F6/42D3E6 → 4C0110` 将实际物品记录复制到 `5915258`；`42D30C/42D3FC` 将该记录的 `+9` 名称字段代入 `Transporting %s.`。两条只在游戏原诊断条件下经 `42D342/42D432` 的 `? %s` 包装和 `4F6510` 显示。现为两次原格式调用接入已存在的物品记录来源，原诊断条件与物品移动保持原样。历史记录按 `F6510` 移除首字符 `?` 后保留的开头空格，匹配完整句及原物品名。

依据 `windows-3891-native-full.asm`、`settlement-format-contexts.txt` 与 `settlement-formats-classification.tsv`，格式 RVA 在此 PE 未移动，已有译文为 `format.005923fc`。未启动游戏、运行测试、编写测试或断言；既有 UI 所有权和高清目标待确认事项见 `20261111-conversation-all-text.md`。

统一队列请求 `06df291692974059a1f083aa55c4af3d`、批次 `4e9fad8e149a423eb8b62e70216710cb` 成功，已读取结果和完整日志。正式发布事务 `b7219a014d254a1ba92b1efc1b11d9a4`，旧文件归档于 `回收/20261203-174914-b7219a014d254a1ba92b1efc1b11d9a4/`。正式 adapter 与构建件 SHA-256 均为 `d48fc768369d6f3615c7e02910d4ff6e0c1ad7882e4b30ab1855d1195381dd9b`，正式词库与生成词库均为 `f07b5bbe84514b3e459e1d061316705fca59ee0f0f502496d52df2fe8ede74cc`。编译有既存警告，未请求运行中重载。
