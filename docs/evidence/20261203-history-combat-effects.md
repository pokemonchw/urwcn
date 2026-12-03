# 战斗后果及武器性能提示

`528D70` 先将 `4D4600` 的原身体部位写入 `5E9BB0`，后由 `BLEEDING_LIGHT/BLEEDING/BLEEDING_HARD` 各选择分支及代词产生原流血消息；`5601C0` 的 `wounded_bodypart` 从该字段取值。原护甲防护及无伤、重新站起、致命伤消息同样保留原角色或代词选择。`53034F/530362` 为误射途中的目标和目标后方的人物分别选择原资源。`530748..5307B1` 四类武器性能提示包含原武器、代词与 `WEAPON_CLASS_BONUS` 的五个不同词值；单手操作提示使用原 `HANDMODE_PEN` 的六个不同词值。各动态参数由已登记的身体部位、装备、角色与代词语法解释，不更改命中、伤害、射程或原生判断。

静态依据为 `20261203-history-combat-effects-ghidra.c`、`20261203-history-tags-ghidra.c`、`20261111-combat-narrative-branches.md` 和原 `urw_combat.txt`。旧日志中原身份歧义与既有 UI 所有权／高清目标待确认事项仍见 `20261111-message-history-missing-text.md` 和 `20261111-conversation-all-text.md`。未启动游戏、运行测试、编写测试或断言。

对照所有已登记历史句式与各自中文译文的实际占位符出现顺序，修正 9 条历史主表和 5 条战斗片段：译文重排参数时，绑定按译文顺序消费；一条反击译文重复同一代词时重复绑定同一原生值。这是根据现有完整译文和 `native_message_source.cpp:87` 的顺序消费行为修正的实际错误。

统一队列请求 `b98767313fb443bb816ef7d0dedad82f`、批次 `087181ad6d92409a838808c325da650e` 成功，已读取结果和完整日志。正式发布事务 `da4b2044c7a742bcaec44a114cc56fb4`，旧文件归档于 `回收/20261203-174336-da4b2044c7a742bcaec44a114cc56fb4/`。正式 adapter 与构建件 SHA-256 均为 `e3254bff08cc6f48531324bb3d6ec0e3297bfd19bce1696a5a32e5b1d38abce0`，正式词库与生成词库均为 `780fde2402e01912945f9b32d30d01b05d51fea4626c565ef72d7fb006ee3ae5`。编译有既存警告，未请求运行中重载。
