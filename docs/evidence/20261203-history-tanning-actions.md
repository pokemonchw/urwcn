# 鞣皮步骤的原生活动名称

`51DC70:51DE3A`、`51E140:51E2CE`、`51EB90:51EE5A` 的先后步骤来自原 `563190` 活动表，参数分别经 `4D4020` 小写化；`51E2CE` 把两个结果分别复制到局部缓冲后格式化 `!Do %s first! Only then it is possible to %s.`。此前历史语法将这两个参数限定为短动词 `action`，无法匹配如 `clean the skin` 的完整活动名称；现使用已登记的原 `activity` 词值，并为此前缺失的 `51E2CE` 原格式化调用接入两个实际活动参数。其余两处继续使用已确认的原复制来源。

`51EB90:51F0AB → 563190`、`51F0B6 → 4D4020` 的返回值直接交给 `51F0C9`，此前该点错误查询短动词 `action`。现消费该返回值的已绑定 `activity` 来源；历史句也按 `activity` 而非短动词匹配。原操作选取、加工状态、输入和原文字段不改变。证据为 `windows-3891-native-full.asm`、`settlement-value-transform-inputs.tsv`、`settlement-extra-value-atoms.tsv` 与 `20261203-history-crop-hide-ghidra.c`。

未启动游戏、运行测试、编写测试或断言。既有 UI 所有权及高清目标待确认事项见 `20261111-conversation-all-text.md`。

统一队列请求 `2198c0ce8f8c4eeea0b8a1bd3a94da85`、批次 `3aec0bb1f10c402d9deb576d25644477` 成功，已读取结果和完整日志。正式发布事务 `74203c2b62434f48b46fcb5980f4a02c`，旧文件归档于 `回收/20261203-175014-74203c2b62434f48b46fcb5980f4a02c/`。正式 adapter 与构建件 SHA-256 均为 `020800f0c566ff19d0d6bca769f229be9eb40839fa93df2df183871d7584f933`。本批仅发布 adapter；正式词库与源码仍均为 `f07b5bbe84514b3e459e1d061316705fca59ee0f0f502496d52df2fe8ede74cc`。编译有既存警告，未请求运行中重载。
