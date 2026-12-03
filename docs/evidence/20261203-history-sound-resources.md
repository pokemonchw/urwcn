# 带声音前缀的原生消息

`4F65E8..4F665D` 使用 `55FB00` 按 `{}` 取原声音标签；如果存在标签，原函数复制首个 `}` 之后的文本，再进入颜色标记处理和历史记录。原资源的声音动作仍由游戏处理；这里仅为去掉声音前缀后进入历史的正文登记中文，不将声音标签当成可见文字。

对照逐行读取的 `settlement-caller-string-refs.tsv` 和 `selected-templates.zh-CN.json`，处理开门／关门的玩家、NPC、听声分支，倒树的两种声音、玩家、NPC 和听声分支，以及饱食打嗝、生火、跌落和死亡听声。听声方向按 `urw_combat.txt` 的 `IN_DIR` 选择结果消费，包括原默认分支 `unkown direction`；不由 Mod 重新判断实际方向。足迹方向使用同一原八向词值。原 PE 指令及 `20261203-history-more-ghidra.c` 为依据。

未启动游戏、运行测试或编写测试及断言。既有 UI 所有权及高清目标待确认事项继续见 `20261111-conversation-all-text.md`。
