# 砍树消息的原生复制与听闻分派

Windows 3.89.1（原程序 SHA-256 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`）的 `5197A0` 按原条件选择 `DO_FELL_BIG_TREE` 或 `DO_FELL_SMALL_TREE`，在 `519984/519AEF/519BC0 → 561B00` 得到实际资源后，分别于 `519989/519AFA/519BC5` 将其复制到 `[EBP-80Ch]`。`519F1A → 4FDCB0` 使用该局部缓冲，原生分派器决定角色可见、听闻、距离及声音。此前资源的语义来源没有跨过这三次复制；直接显示资源的支持不能证明该局部输入也有来源。

现于三处原生无条件 NUL 终止复制入口传递原选择结果的来源，原复制、树木和动作判断、可见性、声音与绘制均不改变。对应资源的玩家、角色、普通树木听闻及大树听闻正文，以及历史记录的相应句式均已登记。`530333` 同样是非紧邻资源调用的 `4FDCB0` 入口，但其正文是原生投射叙述的全局缓冲追加句点，已由既有 `windows_message_transfers.inc` 的 `projectile_period_deflected` 处理；不能把它视为同一个砍树缓冲。

反汇编为 `build/analysis/windows-3891-native-full.asm`，只读反编译结果为 `build/analysis/20261203-history-indirect-hearing-ghidra.c`，提取器为 `history_indirect_hearing_Decompile.java`。直接资源引用索引中的 536 行都找到原资源键和原文一致的已选词条；该核对不覆盖动态产生的键，也不能证明所有运行路径闭合。既有 UI 所有权和高清目标待确认问题仍记录于 `20261111-conversation-all-text.md`。没有启动游戏、注入、模拟操作、运行测试或创建断言。

统一队列请求 `95a819e97d904dd2820ad4540fecfcdb`、批次 `05ec8b223bd742149df02e162d85530a` 编译成功，已读取对应请求结果及完整日志；事务 `55e0e3b0a66b4f17b888b318b39f7798` 正式发布 Adapter，旧文件移入 `回收/20261203-185203-55e0e3b0a66b4f17b888b318b39f7798/`。正式与构建 Adapter 的 SHA-256 均为 `2c78edf89d2bc0a8c6319dd0ea1716ff03efe5830bd222d72ae321d0b6afe9a1`，日志含既有警告。此请求仅发布 Adapter；共享工作区的词库在其他请求中更新，本次未声称发布当时正在生成的词库。未运行产物。
