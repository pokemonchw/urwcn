# 交易喊话漏译与实时对话重复解析

2026-12-04，Asia/Shanghai。用户报告“漏译造成交易界面卡死”，截图包含 `You hear someone shouting: "When you've picked all the items you want, come chat with us and trade for the goods."`。本轮只读取源码、磁盘 PE、既有反编译、日志与发布文件；没有启动游戏、注入验证、模拟输入、运行解析器或测试、创建测试用例或断言。

## 已确认的静态路径与证据范围

磁盘游戏为 Windows x86 3.89.1，SHA-256 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`。

- `42646D` 检查原生禁贸状态；普通分支 `4264EF..426501` 从 `591E28` 复制完整固定台词至 `EBP-408`，`42650B` 将该缓冲交给 `425720`。禁贸分支仍选择 `TRADE_BANNED`，本轮不改变该分支。见 [当前 PE 指令](20261204-trade-speech-parse.asm) 及既有 `build/analysis/speech-debt-20261203/00426440.c`。
- `42574D` 是既有 `windows_npc_speech::shout_copy` 观察点；它对同一完整输入调用 `windows_npc_speech::source`，再把语义交给原生共享台词缓冲 `A622A50`。可见消息的 `425780` 格式化也使用同一个来源函数。原生 HEAR 格式化 `561E42` 和 `4FDCB0` 的听觉／视野选择继续消费这些来源，见 [喊话完整原生证据](20261203-speech-debt-native-closure.md)。
- 修改前 `windows_npc_speech.inc::source` 在没有现有绑定时先调用 `windows_conversation_sources::source → parse_impl(...,'t',...,false)`，解析失败后才查完整嵌入常量。通用对话词法表没有固定 `npc.speech` 台词；51条固定台词只登记在 `windows_message_history_speech_words.inc`，由历史消息语法引用。
- 正式 `package/catalog/zh-CN/messages.tsv:1381,99541,102868` 已有这句的完整 literal、history、npc.speech 三个词值；HEAR 外包装译文也已存在。因此当前源码的问题不是需要重复添加截图词条，而是实时来源在查到完整词值前仍展开通用语法。
- `accepts('t',...)` 会接受全部原词域；四条 `{0} {1}` / `ii` 组合分别位于 `windows_conversation_forms.inc:1844,2061,2451,2463`。实时 `parse_impl` 经 `match → domain → parse_impl` 反复解析相同片段，修改前没有保存已完成结果。此前 [V 日志卡死记录](20261204-v-message-history-hang.md) 只给历史／记录物品域增加了复用，没有覆盖这条实时对话递归。

这些证据确认了当前源码中的台词接入缺口和重复解析缺陷。没有本次交易卡死的线程转储，不能把截图当作正在执行某个解析栈的证明，也不能据此断言英文残留与卡死在用户现场必定同根。本机 `package/launcher.log` 最新记录为 16:31:22 正常退出，现有最新完整转储仍是 15:02 的 V 日志事件；本轮未要求重新复现。

## 源码修正

1. `windows_conversation_sources.inc::lexemes` 复用已提取的全部51条固定 `npc.speech` 台词。实时完整输入在词法查找时取得自己的语义来源，先于物品组合规则；原 `425720/4258B0` 复制、资源选择、可见／HEAR格式化与消息显示继续消费同一来源。不新增截图专用文本替换。
2. 把原历史解析的临时结果表提取为 `windows_text_parse.inc`，历史、历史对话、记录物品仍使用原来的三个隔离域；实时对话与任务占位符解析分别增加独立域。`windows_conversation_sources::parse_impl` 进入此会话后调用原解析主体 `parse_uncached`，所有递归及原完整句拼接继续经过同一入口。
3. 键包含解析域、槽类型和完整原文片段，只复用已完成的成功／失败结果与中性语义表达式。实时姓名、文化及地理数据在这次同步递归期间没有原生游戏动作；根调用返回即释放整个表，不跨消息、页面、语言变化或模块交接保留。没有正在计算标志、递归上限、超时、跳句或新增原文替代分支。任务占位符与实际人物的语义不混用；原规则次序、变量重用及完整匹配条件保持。

词库无需修改。消息翻译不可用时，仍使用此前明确授权的完整原生输入及原显示流程；本轮没有另加保护、回退或部分句子拼接。没有新增 Hook、Host ABI、模块状态格式、原生游戏字段、UI坐标、行槽、像素观察或延后重放。

原生 `F6510` 继续管理已接入的中文度量、逐词换行、分页、光标及绘制目标的缓存生命周期；最终字形沿既有即时文字绘制调用提交。本轮没有主动重建已经画出的英文或改动交易选项、物品、欠账、动作与配置。

## 静态审阅发现的既有待整改项

| 文件、位置 | 影响及状态 |
| --- | --- |
| `native_conversation_language.inc::Source/rebuild` | 仍留存对话输入并由 Mod 重入原生页面构建，重绘所有权待整改；本轮没有新增或触发该机制。 |
| `native_component_binding.cpp::construct/restore_native_builder` | 通用留存组件与段落重建仍存在，组件及缓存所有权待整改。 |
| `native_message_flow.cpp::snapshot`、`native_hud_language.inc::rebuild` | 既有消息快照与主动HUD重建待整改；临时解析表不保存此类内容。 |
| `native_targets.cpp::replace_surface/promote` | Mod替换／提升原生目标的既有路径仍存在，真实原生高清文字目标接口尚未确认，待整改；本次不宣称已解决。 |

## 编译与正式发布

产品源码已保存并静态阅读。仅通过项目根统一队列构建 Windows Adapter，显式发布到正常 `package/`，不运行产物。提交时没有运行中的游戏，因此本轮不请求 Reload：

```powershell
.toolchains/powershell/pwsh -NoLogo -NoProfile -NonInteractive -File ./build.ps1 -Toolchain MinGW -Module adapter -Publish
```

首次请求 `98bf9aa1934c4778895664aa2dd38621`、批次 `32f348becc684373b32419e194539748` 在配置阶段失败，原因是现有 `build/mingw-x86/CMakeCache.txt` 等生成元数据仍指向迁移前的 `/home/lulika/workspace/urwcn`。请求结果和完整批次日志已读取；该次没有编译或发布。队列空闲后，将现有构建树的156份生成文本元数据中的准确旧路径修正为当前 `/home/lulika/workspace/urwcnold`，原件先复制保留至 `回收/20261204-180849-build-path-relocation/build/mingw-x86/`；未清理对象文件、另建构建树或修改其他项目。产品源码没有因此改变。

之后使用相同根队列命令重新提交。该批次一次配置、一次增量构建及正式发布完成；产品源码从首次提交到所属两批完成保持不变。

| 项目 | 实际回执 |
| --- | --- |
| 成功请求 | `da8af47339db45d68d3251e5dd7b8cd4` |
| 成功批次 | `1bde8bf2508f4e0db3636fc2010d587d` |
| 请求结果 | `build/.compile-queue/results/da8af47339db45d68d3251e5dd7b8cd4.json`，完整读取；`Success=true`、`PublishRequested=true`、`ReloadRequested=false`。 |
| 完整日志 | `build/.compile-queue/batches/1bde8bf2508f4e0db3636fc2010d587d.log`，421行全部读取；既有函数指针转换、缩进、成员初始化、extern初始化和未使用函数警告，修改代码无编译诊断。 |
| 发布事务 | `d21f5509dad34a1691462551d0e0a8be`，本地18:08:55完成。 |
| 发布结果 | `build/mingw-x86/stage/d21f5509dad34a1691462551d0e0a8be/publication-result.json`，完整读取；`success=true`、`runtime_requested=false`，没有Applied回执。 |
| 正式替换 | `package/modules/urwcn_adapter.dll`、`package/metadata/build-hour.txt`、`package/release.json`。 |
| 旧件回收 | `回收/20261204-180855-d21f5509dad34a1691462551d0e0a8be/package/`，三件旧文件先移入，再写入新文件，保留原相对路径。 |
| 新Adapter SHA-256 | `91eacd8baa3ea2c14bcfb8dd074e084de42e0da9c556f633374e820bce9ec18a`，构建输出、正式文件及清单一致。 |
| 回收旧Adapter SHA-256 | `9f6f9034511bf95bac656c52b8ad923a7dd63c26deac21f28c60f091cdbebbee`，与本轮修改前正式文件一致。 |
| 构建时间标识 | `2026.12.04.18`。 |

源码修改、Windows产物编译和本机正常启动路径的正式发布均完成；没有创建平行修复包，也没有更新其他电脑或重打既有分发ZIP。没有启动、操作游戏或运行测试来验证，编译和发布不构成卡死现场或画面验收。收到本次现场转储后，仍需核对用户这次主线程是否确实阻塞于上述实时解析路径。
