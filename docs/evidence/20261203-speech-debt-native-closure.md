# 喊话与欠账清单：原生分支和显示来源

对象为 Windows x86 3.89.1 的 `urw.exe`，SHA-256 为 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`。地址均为 PE VA，基址为 `400000h`。这次沿两张截图对应的原生入口追索，包含其全部调用者和相邻清单分支；不将这些入口的闭包等同于整游戏消息的穷尽。

使用 [speech_debt_Operands.java](speech_debt_Operands.java) 在既有 Ghidra 工程中执行 `-readOnly -noanalysis`，补声明 ECX/EDX、printf 及词表接口后反编译。原始逐函数 C、完整调用实参、原字符串指令引用保存在 `build/analysis/speech-debt-20261203/`。提取包含原生 CALL 和尾部 JMP；[入口清单](20261203-speech-debt-native-sites.tsv) 记录全部 31 个 `425720/4258B0` 调用点，以及 `533EF0` 的两个调用点。`424640` 实际为 JMP，不能因它没有 E8 就遗漏。

## 人物说话及喊话

`425720/4258B0` 接收同一个完整台词输入 EDX。分别在 `425760..42576B`、`4258F0..4258FB` 将它复制至 `A622A50`，随后 `561B00` 构造原 `NPC_SHOUTS/NPC_SAYS`。`561E42` 用这份共享参数格式化 HEAR 资源；调用者在 `425780/425910` 另行格式化可见消息。`4FDCB0` 继续根据原人物、距离、视野与听觉条件选用两种消息，最终进入原 `4F6510`。

此前 `Kind::speech` 只覆盖调用者格式化可见消息时的参数。动态完整台词虽已在该输入地址绑定来源，复制后的 `A622A50` 没有获得同一来源；HEAR 构造仍把它当作完整嵌入常量查询。新增 `windows_npc_speech.inc` 在 `42574D/4258DC` 的原复制前交接同一语义，并让 `Kind::speech` 使用同一完整来源解析函数。原生复制、资源选择、格式化、原始英文缓冲和分支动作均不改。没有改变通用 `%s` 的语义，也没有在共享消息输出处逐词替换。

固定文本清单共 51 条，逐项原址、来源函数和中文见 [完整固定台词](20261203-speech-fixed-texts.tsv)。其中 42 条属于这两个说话入口的调用者：商人追款、驱逐及禁贸，孩子送礼与追逐，同伴受伤／拒绝／装备不足，以及生火、伐木、削木、劈木、分割、烤肉、结伴和原地等待的全部常量分支；另 9 条来自已追溯的 `4E9C00` 林神任务生产者，仍走原任务正文消费。它们复用已有逐句译文，不将“词库已有”当作生产者已经接通的证明。

[资源变体表](20261203-speech-resource-texts.tsv) 保存另外 23 条原文及译文：`NPC_SAYS/NPC_SHOUTS` 各有可见和 HEAR 两种包装，`DROP_OUR_GOODS` 有三种心情，`TRADE_BANNED` 有一个原正文，五组 `GREET/GREET_MORNING/GREET_NIGHT/GREET_LONG_TIME/GREET_LONGER_TIME` 各有三种原心情。七个心情槽与原默认槽继续由 `561480` 选择，表中只列真实存在的资源文本。

动态台词不按截图字面量限定：

- `51ABDD/51D379` 的 `I need some equipment to %s.` 使用 `563840` 实际动作来源，沿已有 `format.005ad6a8` 和本次复制交接进入可见／HEAR 两路。
- `546D75 → 546D86` 的 `No, %s. We are not talking. Go.` 使用原 `4846C0` 玩家身份，完整句式已有 `p` 类型；姓名和文化保持其原来源。
- `4E9C00` 的三种林神承诺句继续用 `4AE3F0/562BD0` 实际动物和 `49B970` 实际方向，三句中文参数顺序已登记于 `windows_conversation_speech_forms.inc`。
- 原消息历史的四种说话包装继续使用 `windows_message_history.inc` 中的完整正文及人物语法，原日志仍记录游戏自己的英文。

## 欠账、归还和原生物品名

`53EF6E` 的 `[DEBT SUMMARY]` 与 `53F6BB` 的 `[PAY DEBT]` 均调用 `533EF0`。它遍历 100 条原欠账记录，跳过未启用及无名称记录；`533F95 → 452640` 用实际物品索引、数量和 flags=1 生成完整原名。原累计名称长度达到 200 字节时 `534021` 加 `so on,`；`561E90` 去尾逗号并插入末项连接词，`562100` 生成完整原句，`534083` 交给 `5339B0`。

四种实际欠账结果全部登记：无有效项目 `You've got.`、正常 `You've got {0}.`、第一项即截断 `You've got so on.`、已有项目再截断 `You've got {0} and so on.`。`Net/net` 已有“渔网”词值；截图中的单件清单按这个原生产者投影为“你拿了渔网。”。品质、份量、数量、长度、容器和自定义名称仍来自 `452640/451770`，不按当前界面快照重新猜物品。

相邻的 `5388A0` 只在有实际归还记录时构造清单。原单项格式名超过 149 字节时加入截断标记，因此还包括完整归还清单、首项截断和已有项目再截断三种结果。此次将这三种结果登记为完整句式，和欠账清单使用同一来源列表函数。两组清单均去掉此前按前缀匹配后保留英文尾段的分支；无法投影时只保留已确认的完整原生输入，沿用户授权继续原显示生命周期。

全部七种清单结果、相邻付账提示、原调试数字、原 `[PAY DEBT]` 选项和动态说话句式见 [动态文本表](20261203-speech-debt-dynamic-texts.tsv)。付账前的 `53D980` 保留原零估值 `TRADE_LETS_BARTER`、报酬完全抵扣、部分抵扣三路；`5344D0` 的全部十二种比例见 [比例表](20261203-trade-reward-phrases.tsv)。`452640` 全部份量跳转及 `451770` 原名词接口见 [份量分支](20261203-trade-quantity-branches.tsv) 和 [名词调用](20261203-trade-item-noun-sites.tsv)。相邻报价、余额、侧栏及原选项全文沿用 [交易原生证据](20261203-trade-suggestion-native.md) 的逐点清单。

## 现有所有权问题与本次边界

新增内容只传递完整原生文字来源，没有 UI 坐标、行槽、像素观察、绘制贡献或 Present 重放。字形和中文度量继续进入原生组件文字调用及原生换行、游标、窗口和缓存消费。

审阅中仍可见的既有问题必须继续标为待整改：

| 文件与位置 | 影响及状态 |
| --- | --- |
| `native_conversation_language.inc::Source/rebuild` | 保存原双方对话输入并由 Mod 重入对话构建；重绘所有权尚未全部交回游戏，待整改。 |
| `native_component_binding.cpp:178/205` | 通用词表观察、操作序列和重建仍存在；交易原词表的所有权待收敛。 |
| `native_targets.cpp:507` | Mod 提升主表面及缓存资源，影响原缓存密度和生命周期；原生高清目标边界仍待确认。 |
| `windows_inventory.inc:7` | 既有消费端文本截取仍有调用；本次清单不新增使用，原生截断接口迁移待整改。 |

本次没有启动、注入、操作或关闭游戏，没有运行测试、创建测试用例或写断言。编译仅用于交付产物，不能据静态清单或编译结果宣称画面已经运行验收。

## 编译与正式交付

源码、生成语法及词库均在提交编译前保存。通过项目根入口执行：

```text
.toolchains/powershell/pwsh -NoLogo -NoProfile -NonInteractive -File ./build.ps1 -Toolchain MinGW -Module adapter,catalog -Publish
```

请求 `b54855fb820842b69cd03c0690bc388d`，批次 `51b17e351b3a47eab374a61675e6fb06`；已读取 `build/.compile-queue/results/b54855fb820842b69cd03c0690bc388d.json` 及完整 `build/.compile-queue/batches/51b17e351b3a47eab374a61675e6fb06.log`。一次配置和增量编译成功，日志为既有函数指针转换、extern 初始化、未使用项及缩进警告，没有编译错误。

正式发布事务 `d722a98f6a664a6d883aba4043850259` 已更新 `package/modules/urwcn_adapter.dll`、`package/catalog/zh-CN/messages.tsv` 和 `package/release.json`。旧文件按原相对路径移入 `回收/20261203-185415-d722a98f6a664a6d883aba4043850259/`，未生成平行修复包。正式 Adapter 与构建产物 SHA-256 均为 `96ef6e525f80a6d0451162b29db0d0121f34eb3f38169ae7191f841bc7ac7393`；正式词库与源词库均为 `6ad7b0ae0a596733b8da9ab6a85ede22ed804cf797998f3abfbdcd4b061f239c`。发布前没有发现游戏进程，未请求 Reload，无 Runtime Applied 回执。
