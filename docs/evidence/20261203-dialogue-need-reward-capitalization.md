# 需求委托中奖励描述的原生首字母

Windows 3.89.1 的 `549B40` 在选择物品需求后，先由 `549330` 构造咒语奖励记录；原条件下也可能由 `549000` 构造藏宝奖励记录替换。两者的描述分别从记录偏移 `+1` 开始：咒语生成器可写入 `some spells`、`some old woodsman spells`、`some fishing spells`，藏宝生成器写入 `knowledge about treasure %s`，参数为原生藏宝地点。

`54A1E7..54A200` 将该描述首字节经原生 `toupper` 转为大写，`54A217` 再将它放入 `I need all my gear, <plr_identity>, and if you do also then so be it. %s is all I can trade away, if you care.`。既有对话语法只有小写描述，因而该分支中的大写描述无法按原有完整语义识别。现在为这三个完整咒语描述及 `Knowledge about treasure {0}` 加入真实大写形式；藏宝地点仍使用 `g` 地理语法，玩家称呼、奖励选择、任务字段和交互保持原生。小写形式仍服务于其他调用者。

藏宝描述的参数来源也已沿 `548ED4 → 49B040` 回查：`548EDB..548EF0` 将该次文化地区结果复制到 `0A621028`，再由 `549071` 写入奖励记录；它不是任意姓名或物品。原始地区及无人之地组合沿用已提取的地理域。

依据 `build/analysis/conversation-20261111/operand-closure/00549b40.c`、`extra-producers/00549330.c`、`extra-producers/00549000.c` 和 `build/analysis/windows-3891-native-full.asm`。这项修正不证明其他动态奖励和任务分支已穷尽。既有 UI 所有权违规与未确认高清目标边界仍记录于 `20261111-conversation-all-text.md`。

源码和词库生成后，统一队列请求 `6c0bf4f724214ca582744d1b0adeeecc`、批次 `f0054afaa35e4547b3af387e26f25aba` 编译成功，通过事务 `1b0cd9ffe74743d08f451954738f71fd` 正式发布；结果和完整批次日志已读取，旧文件位于 `回收/20261203-210345-1b0cd9ffe74743d08f451954738f71fd/`。正式／构建 Adapter SHA-256 均为 `26e9a9304dc5e28104e413ec8a1d778bf8abd713e95c9a36565b05a84986ea38`，正式／源词库均为 `af3f59e7b25312c005e830d8ef3449ccdd70367e199f502d97c3c7cd9eb847f6`。编译有既存警告，未请求 Reload；没有启动游戏、注入、模拟操作、运行测试或创建测试及断言。
