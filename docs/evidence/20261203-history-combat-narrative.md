# 战斗过程组合文本的历史句式

Windows 3.89.1 的 `526F70` 按原参数选择 `MELEE_SUPERIOR/GOOD/MARGINAL/INFERIOR`，将已由 `52AFC0` 选择的 `MISSILE_SUPERIOR/GOOD/MARGINAL/INFERIOR` 复制为远程起句，再选择四种 `TRAJECTORY`、`BUT`、`AND` 或 `CONJUNCTION_BOTH_FAIL`，根据原判定选择四级 `DODGE`、`BLOCK`、`COUNTERATTACK`、`COUNTERSTRIKE`，或移动闪避、目标大小／部位未命中、盾牌保护，最后由 `527A7C → 4FDCB0` 显示。资源调用与拼接指令地址见 `20261020-combat-message-body.md` 和 `settlement-caller-string-refs.tsv`；完整反编译见 `20261203-history-combat-ghidra.c`。

`20261203-history-combat-fragments.tsv` 列出这 68 个资源选择分支，包括 NPC、玩家和动物差异，英文及中文资源来自原资源与已维护的翻译；重复的原生动态标签保留同一个参数。词汇沿用此前提取的六组代词、攻击名词及动词，以及实际武器、角色词法。`526F70` 写入的空格、`. ` 和句点由组合规则表达；只有整个历史句符合已提取的起句、弹道及结果组合时才生成对应中文。游戏原来的资源选择、战斗判定、结果及记录输入保持不变。

旧日志中专名与普通描述的原身份不可从纯文本中普遍恢复；带列表分隔符的自定义名称也存在歧义。既有原生 UI 所有权及高清目标待确认事项见 `20261111-conversation-all-text.md`。未启动游戏、运行测试、编写测试或断言。

## 编译与正式发布

请求 `e557f61aa8a5496a85e9640b44e9b187`、批次 `385e457d8ced4753848d7ddc9865ef9b` 成功；正式发布事务 `e32d5fcfacf14ee4ae8ac11f741d1051`，旧文件归档于 `回收/20261203-173829-e32d5fcfacf14ee4ae8ac11f741d1051/`。正式 adapter 与构建产物 SHA-256 均为 `696fb010dac05b3e58c2002a5b677c3eb1b1f309b7786b9320e987f78e84ff4c`；正式词库与生成词库均为 `533f622afe1998f5d1ced7e3d465ec85addf6ed2d2c8b0ff5b64adeaa08ac1f1`。队列结果和完整日志已读取；编译有既存警告，未请求运行中重载。
