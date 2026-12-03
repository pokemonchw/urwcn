# 直接写入消息记录的战斗资源

`450DB7` 直接输出 `LOAD_CROSSBOW`；`5323A6` 输出 `BAD_MELEE_WEAPON`；`5330F1/533180` 输出 `STUMBLE_DO` 的玩家、角色及听声选择；`4D8530` 的 `FALL_UNCONSCIOUS` 经原 `4FDCB0` 选择可见结果；`527CAA/527DF6` 分别分派 `FUMBLE_TOGETHER/STUMBLE_TOGETHER`。对应原资源句见 `urw_combat.txt` 和 `selected-templates.zh-CN.json`。中文完整句消费原角色、物品和 `IN_DIR` 字段，不重算战斗结果。

`FUMBLE_TOGETHER` 非玩家分支的原资源含 `defender_descdesc`；后续反编译 `5601C0` 确认它用 `strstr` 查找 `defender` 来选择防守方，再查找 `_desc` 调用 `4AD4F0`，所以该标签的实际输出是防守方描述，已加入双方完整句；详见 `20261203-history-tags-ghidra.c`。含攻击结果碎片的其他组合继续追溯原生拼接。原日志中包含相同分隔符的人名可能令两个角色的边界无法唯一恢复，不能声明已找回丢失的原对象身份。其他 UI 所有权及高清目标待确认事项见 `20261111-conversation-all-text.md`。没有启动游戏、运行测试或编写测试及断言。

统一队列请求 `649867e04557425984e2be750058b18c`、批次 `9477e8e3def64de085d4ff9c2eeaf873` 编译成功，已读取结果及完整日志。正式事务 `30139cd43bcd4b3289a150fe71c7b862` 已发布 adapter 与词库，原件位于 `回收/20261203-173334-30139cd43bcd4b3289a150fe71c7b862/`。正式 adapter 与构建件 SHA-256 均为 `685c569b71e308d20bb005fd45597fb71b5bc5ef75344936d81ab3731c696341`，正式词库与源码词库均为 `d5343708d8dc9a2cc80a4b1069187700dd14dd3ace9abad5680c7ebcf59a5120`；发布前未发现游戏进程，无 Reload。
