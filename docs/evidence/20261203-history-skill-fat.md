# 技能使用与尸体脂肪消息

`5232D0 → 5233A4` 从原技能表读取所选技能，经 `4F90D0` 规范化为大写后，与固定 `#Using: ` 拼成完整消息。历史记录消费的只是去标记后的原英文结果，因此新接入 `Using: {0}` 和已有 skill 词域；技能动作和选择不变。

原 3.89.1 PE 在 `51CD71` 使用 `5ADD2C` 的 `%s fat` 构造动物脂肪物品名，`51CE1A` 再将其写入 `You got %s.` 消息，动物名称源于原 NPC 描述。`settlement-formats-implemented-sites.tsv` 对应记录的证据备注写成了 `%s bones`，与实际指令和原始数据不符；此处以 `51CD7F` 和 `5ADD2C` 的实际脂肪字符串为准，按完整历史消息识别动物名。未根据错误备注补造骨头分支。

未启动游戏或运行测试；没有创建测试脚本或写断言。既有原生 UI 所有权及未确认高清目标边界仍按 `20261111-conversation-all-text.md` 记录。

统一队列请求 `ceccbef4c53d4df9a93924c0cc055aa9`、批次 `dcf6b3f23bb0401380f80f75d3ca28b2` 编译成功，已读取结果和完整日志；事务 `1a4cc5e3520f4cb9a77d5ae4f9cd449c` 已正式发布 adapter 与词库，旧件保存在 `回收/20261203-171500-1a4cc5e3520f4cb9a77d5ae4f9cd449c/`。正式 adapter 与构建件 SHA-256 均为 `9504d7636433c2a018b6271770f45b5234f6fb399b95aa9d95bd30ef98abfb1e`，正式词库与源码均为 `9bcafb185754c2cd2dc58a0aaef9937548d1663b1f9bcf1902efe5a289b98c73`。发布前没有游戏进程，无 Reload。
