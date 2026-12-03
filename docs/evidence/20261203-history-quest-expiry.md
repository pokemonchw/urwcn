# 任务过期的原始标题

`558B80 → 5574B0` 按原任务文件加载 F1E0 记录；`558BC1` 使用 `record+31` 的原标题构造过期消息。`windows_message_quest_records.inc::bind_record` 已静态确认标题来源：固定任务标题、类型 3 物品、类型 5 `Adventurer's %s`、类型 35 `%s in the forest cover`、类型 37 `From %s to %s`、类型 38 `Disoriented %s`、类型 40 `Need for %s`。历史日志没有保留 title 的原表达式，因此本批以这些原构造和已有 quest.title、quest.need、物品、NPC、文化词域消费完整历史句；不从当前任务状态重建已过期记录。标题原值及任务过期动作保持原生语义。

具体调用证据为 `settlement-formats-implemented-sites.tsv`、`settlement-format-sites-disassembly.tsv`，原各构造见 `20261111-conversation-producer-closure.c` 和 `build/analysis/conversation-20261111/operand-closure/`。本批只声称上述已确认类型，不将它扩展为尚未追溯的其他记录。未启动游戏、运行测试、创建测试或写断言。既有 UI 所有权和高清目标问题仍依 `20261111-conversation-all-text.md` 留待整改。

请求 `4b94cb46a6c447608c0d1a7a7896ffa4`、批次 `8c79e33042dd4e099963c461314fd187` 经统一队列编译成功；已读取结果和完整日志。事务 `1ed4624abaee45088652955b0405b5c8` 已正式发布 adapter 与词库，原文件保存在 `回收/20261203-171613-1ed4624abaee45088652955b0405b5c8/`。正式 adapter 与构建件 SHA-256 均为 `5b136387c440c73e9ef1541f53947cd2b813090d4d30ae00785c2c1fdf3a678c`，正式词库与源码均为 `9d15d95dc77b507e56d7a3540c2ace854cd35121997bd7d5b85b56d8293c1b3e`；发布前未发现游戏进程，无 Reload。
