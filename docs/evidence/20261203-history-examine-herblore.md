# 检视和草药识别的历史资源

`43B3D0` 的 `HERBLORE_KNOWN/SUCCESS/RECKON/LEARN/FAILURE` 使用原选定植物和原识别分支，资源原文见 `urw_msg.txt` 与 `settlement-caller-string-refs.tsv`；历史记录按完整句和原物品语法处理。`FOOD_READY/FOOD_BURNING` 使用实际食物描述，`GRIND_CANT` 使用原物品描述。

`448EF0` 的武器检视包含原物品名、`5915289` 原技能字段，以及资源 `WEAPON_CLASS` 的七个原值、`HANDMODE_PEN` 的六种去重原描述；`EXAMINE_ITEM_SKILL/CLASS/TWO-HANDED_ITEM` 的完整句分别消费这些数据。原资源选择、数值和武器属性均不改变。证据包括 `settlement-formats-implemented-sites.tsv`、`settlement-caller-string-refs.tsv`、`urw_combat.txt` 及 `selected-templates.zh-CN.json`。

复核发现 `44904B` 先前把同一字段误当材料查词。该调用的原资源明确将它显示为武器技能，历史规则也使用技能词域；实时格式现改用 `skill`，保持原字符串和值。描述记录的同一 `+0x31` 字段在其他物品和其他调用中可以表示材料，此修正只针对这个检视调用。

既有 UI 所有权和高清目标待确认事项见 `20261111-conversation-all-text.md`。未启动游戏、运行测试或编写测试及断言。

统一队列请求 `5d16e613155d4c9da34ed09d4945e41a`、批次 `8ebfbd138aa24ece87f6b02a9fb4edbd` 编译成功，已读取结果与完整日志。事务 `75b16b5ea9fc4641ba012c5928005913` 已正式发布 adapter 与词库，原件保存于 `回收/20261203-172853-75b16b5ea9fc4641ba012c5928005913/`。正式 adapter 与构建件 SHA-256 都是 `42e4d9a3d15367c81fe1ea064f1dd1aaa38d0efdf2a69f789063f55b4dcace07`，正式词库与源码词库均为 `d7f5cbaf3b94419eec6c24b7056752540a2c4195b519425f86de0a2dbdf86553`。发布前未发现游戏进程，无 Reload。

实时技能词域修正：统一队列请求 `d0c2713deb0441dd9ef8cb8f54bf7070`、批次 `775219bb6b9946088ff78e1b15d489db` 编译成功，已读取结果与完整日志；事务 `8b2a0c02252842dfb5db41e2b94cc748` 已正式发布，旧件移至 `回收/20261203-191657-8b2a0c02252842dfb5db41e2b94cc748/`。正式与构建 Adapter SHA-256 均为 `63e8b2dadd6f52bb8e12c0cbc7bc5a9d1460b633a3ff5ac415447f6ce36c14a7`；编译有既存警告，未运行产物，未发现游戏进程，无 Reload。
