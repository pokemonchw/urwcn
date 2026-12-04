# 日期消息的原月份与历史构句

只读反编译 `build/analysis/memorial-20261111/calendar/0055e910.c` 确认 `55E910` 将原 `MONTH_NAME` 数组中的游戏月份，与原先选中的无前缀、beginning、early、late 或 end 前缀拼接。`48A4E2` 消费该结果，而 `windows_message_calendar.inc::moon_call` 原先查找的 `calendar.moon` 却登记了公历月份，因此实际游戏月份找不到对应译文。现改用已按 `MONTH_NAME` 提取的 `memorial.form.M`：13种原月份、五种原月相，共65个完整词值；保留原选择和日期运算。

`56FE30` 的 `57231C/572340/572364/572388/5723AC/5723D0` 分别以 flags 1、33、2、34、4、36 调用 `48A310`，六个返回值各自送入 `4F6510`；原构句包括日、带 on 的日、季节及月份、可选日与介词，以及原调试月序号。历史文本现在使用同一已提取日期语法与词值，只还原 `4F6510` 对英文首字母做的大小写变化，不根据当前日期重算旧记录。`build/analysis/memorial-20261111/calendar/0048a310.c` 和 `build/analysis/windows-3891-native-full.asm` 保留完整静态依据。

未启动游戏、注入、模拟操作、运行测试、编写测试或断言。既有 UI 所有权与高清目标待确认事项仍见 `20261111-conversation-all-text.md`；旧日志中原参数身份丢失的限制不变。

统一队列请求 `7d9455d99e2f4ce2858bd00c4db108a4`、批次 `640b26362ec142dfa926ea0e187a8c17` 编译成功，已读取结果与完整日志；事务 `16a706ff2f1642718ee3eea21e9033f4` 完成正式发布，旧件移至 `回收/20261203-190922-16a706ff2f1642718ee3eea21e9033f4/`。正式与构建 Adapter 的 SHA-256 均为 `565bb62b253fd9e151d3b2ea1072bfb4461450a39b449292ead3eea26db5b69d`；编译有既存警告，未运行产物。
