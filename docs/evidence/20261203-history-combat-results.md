# 战斗结果原生资源的历史句式

`526F70` 的 `527ED3..5283DA` 在原判定后选择 `MELEE_BLOCK/PARRY/MISS`、`MISSILE_MISS/WILD/HITS_SHIELD` 及攻击方、防御方、投射物轻击／击中／重击资源；最终结果经 `4FDCB0` 进入原消息系统。原始完整反编译为 `20261203-history-combat-ghidra.c`，实际资源引用列于 `settlement-caller-string-refs.tsv` 和 `urw_combat.txt`。

这些句的动态参数分为原 `PP_GEN/PP_OBJ/PP_SUBJ`、`ATTACK_NOUN/ATTACK_HITS/ATTACK_VERB`、角色、武器和身体部位；前六类从 `selected-templates.zh-CN.json` 提取 65 个去重原文词值，所有原 selector 与同义合并见 `20261203-history-combat-word-values.tsv`。角色与武器沿用记录文本语法；`52D679/5302CC → 4D4600` 将原身体部位写入战斗记录，使用此前提取的全部 BODYPART 值。大小写变体仅对应 `4F6510` 原生句首处理。中文只解释原生实际生成的完整结果，不重选攻击方式、伤害、判定、部位或动作。

`526F70` 更早的攻击表现由多个所选资源片段与连接词组成；此批并未声称它们已完整覆盖，继续按完整原生连接关系追溯。旧日志中同一专名与描述、以及包含列表分隔符的名称仍有无法恢复的身份歧义。既有原生 UI 所有权及高清目标待确认事项见 `20261111-conversation-all-text.md`。未启动游戏、运行测试或编写测试及断言。

## 编译与正式发布

请求 `4fe054190d794164b8783695efeb8801`、批次 `68a1e46741f449a7aa4334ef71e56fc2` 成功，包含双角色 `FUMBLE_TOGETHER` 句式。正式发布事务 `671eb86f76194955bfbc9eba91cffcd6`，旧文件归档于 `回收/20261203-173703-671eb86f76194955bfbc9eba91cffcd6/`。正式 adapter 与构建产物 SHA-256 均为 `dba14c80c198b916242625bdc6a24ad0d4b68b3a66bae92c342d26f609f214bf`；正式词库与生成词库均为 `3b1ab1e13ba3c2e3ab6949c3a138e9cc43114682aaeb4e2cfca9f7931060080d`。队列结果和完整日志已读取；编译有既存警告，未请求运行中重载。
