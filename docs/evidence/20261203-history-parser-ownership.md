# 消息历史正文的原生解析所有权

对当前 `windows_message_history.inc::history_forms` 及其直接包含的格式文件按源文和词域静态对照最近正式消息词库：1,461 条定义均有对应键，非空原文没有空译值；`history_words` 及其直接包含文件的 3,118 条词法记录也均能找到非空译值。此检查只涵盖已登记的历史语法和词法，不证明旧日志动态参数的来源、未登记消息及窗口重绘已闭合；未运行游戏或测试。

Windows 3.89.1 的 `4FE2B0` 先从原生环形记录取一条正文，以 `ECX=1` 在 `4FE86E → 562300` 初始化并解析该条文本；在调试条件和元数据条件成立时，`4FE957 → 562300` 向同一个原生段落追加元数据，随后由 `4FE9BB → 50EB40` 绘制。指令见 `20261111-message-log-native.asm`。原生函数负责重置词表、追加、分页选择和绘制。

此前 `windows_message_log.inc::body` 把正文来源交给即时中文借用，但 `native_component_binding.cpp::observe_parser` 还会把 `562300` 的输入加入全局 `builder.fragments` 和 `builder_nodes`，供 `restore_native_builder` 重建；调试追加也会进入该记录。这为游戏已拥有的历史段落建立了另一份可重建内容，违反原生 UI 所有权。原文文件和 70 条记录本身由游戏管理，不是这里新增的快照。

现对两个已确认的同步 `562300` 调用抑制该观察器，正文调用仍通过既有 `bind_source` 和 `finish_event` 在原解析入口借用译文，调试元数据仍由原调用追加；开始正文时清除观察器的先前段落，对应原生 `ECX=1` 的重置。新增 `4FE957` 钩子编号 `18B05` 不改变既有钩子规格；观察抑制不包含坐标、像素、文本快照或独立排版。已打开历史页的语言重建仍执行原 `4FE2B0` 读取现存原生记录，旧一／二行标志的切换问题仍按 `20261111-message-log-native.md` 待整改。消息面板 `native_message_flow::snapshot/paint`、对话 `native_conversation_language::accepted/rebuild`、父缓存重建及高清目标的既有问题仍未解决，不能将此项视为整个 UI 合规。

统一队列请求 `04cea81f600a416593c0e54d660b0740`、批次 `28508beb5e474ea09ae8381c86726a3e` 编译 Adapter 成功；结果与完整日志为 `build/.compile-queue/results/04cea81f600a416593c0e54d660b0740.json`、`build/.compile-queue/batches/28508beb5e474ea09ae8381c86726a3e.log`。正式事务 `10416fefbcb74295bdcc63871d8e47ac` 的旧件位于 `回收/20261203-235624-10416fefbcb74295bdcc63871d8e47ac/`；正式与构建 Adapter SHA-256 均为 `0daed5a896012fd7bced42d28071d63718cc5248a302db5425c9dc41a5746ae6`。编译有既存警告，未请求 Reload；没有启动游戏、运行产物或测试。

进一步对照当前 3.89.1 完整反汇编，`4FE946` 在原调试和坐标条件成立时以实际两个整数构造 ` | BIGXY %d,%d`；`4FE957` 将该结果追加到当前历史正文。该格式的中文词条此前存在，但格式化和追加调用没有建立语义关联，因此实际附注仍可能显示英文。现按 `4FE946` 的两个整数建立格式源，在 `4FE957` 的原解析入口借用中文；修正词条的前导空格，使其与正文保持原生分隔。旧格式标识 `005AAC20` 在 3.89.1 通过已有 RDATA 映射指向实际 `005AAC30`；历史页计数格式则映射至 `005AAC40`。原调试条件、整数、段落和绘制不变。此处理不保存页面快照。

源码与词库生成后，统一队列请求 `dc0cf9f95cdb4d73b9e0f58cf63352c2`、批次 `3615f744119d48ec82974d2d15cdb743` 成功编译 Adapter 和 Catalog，事务 `d7fafd07646e40a7a061e43778bd59ba` 正式发布，旧件在 `回收/20261203-235742-d7fafd07646e40a7a061e43778bd59ba/`。结果和完整日志为 `build/.compile-queue/results/dc0cf9f95cdb4d73b9e0f58cf63352c2.json`、`build/.compile-queue/batches/3615f744119d48ec82974d2d15cdb743.log`。正式及构建 Adapter SHA-256 均为 `4e35e5a370530c2cc01f562b3c4bf83b9964d8c53c7e953dae2c3df91a5690a2`；正式及生成词库均为 `0eb635bb0e526a55a22080d62425b58828f81227ca3b7dc77fdea97bc7a68994`。有既存编译警告；未请求 Reload，没有启动游戏或运行测试。

完整核对 `4FE2B0` 的原按钮调用还发现 `4FEAF1/4FEB0A` 分别传入 `PgUp/PgDn` 显示标签。`4CFAF0` 在入口将 `ECX` 动作值单独存入 `EBX`，随后写入原菜单记录；文字经独立参数复制并绘制。现将两处标签译为“上翻页／下翻页”，保留原 `431h/439h` 动作参数、按钮构造、命中及分页处理；使用对应原生调用的同步文本借用，不记录另一套按钮位置。

统一队列请求 `8b0b1c364e024517b8ece82961902fee`、批次 `afaea88e9ac7412fb6ede58434498a14` 编译 Adapter 和 Catalog 成功，事务 `78f876f7bcaa4fd28a01ec22f48284ca` 正式发布；完整结果及日志为 `build/.compile-queue/results/8b0b1c364e024517b8ece82961902fee.json`、`build/.compile-queue/batches/afaea88e9ac7412fb6ede58434498a14.log`，旧件在 `回收/20261203-235900-78f876f7bcaa4fd28a01ec22f48284ca/`。正式及构建 Adapter SHA-256 均为 `22b7e8fa5b5bc5a3e2b0ce03fd15e2dc9b1bdba6a9336feb065bf870113a0b5e`，正式及生成词库均为 `6519f74af80376798287edfb5abdc918fd012103e5c05afa1509d01a868ce2db`。有既存编译警告；未请求 Reload，没有启动游戏或运行测试。

**地址映射补正：**上文称 `005AAC20` 已经在 RDATA 映射表中并不正确。旧资源清单确实记录了对应新版 `005AAC30`，但 `windows_3891_rdata.inc::shifted_rvas` 当时没有 `1AAC20`。因此前述两个发布版本在触发 `4FE946` 调试分支时，格式地址匹配会找不到条目并存在无效迭代器访问风险；编译成功不能证明该分支正确。现将这个经原 PE 调用指令确认的 RVA 按排序加入映射表。此修正只改变该已登记地址，不推断其他地址。

## 语言切换时的原生重新计宽

前述“旧一／二行标志的切换问题仍待整改”的状态现已修改：`4FE320` 是游戏翻页循环的原生入口，按 `[ESP+10h]` 的当前页结束记录重新打开 `msglog.txt`，清理并重建自己的 70 条记录，并在每条记录的 `4FE5F8` 进入已接入的当前语言度量，随后由原 `4FE601..4FE60B` 计算行数标志。原翻页入口和清空、计数、分页、绘制指令见 `20261111-message-log-native.asm`。

`native_generic_menu_language.inc::history` 的重入入口原先绕过这一原生文件循环，直接使用旧语言的记录行数。现保留暂停中的原生页结束记录、菜单选择及总数三个标量，令重入在 `FE320` 走原有读取和行数计算，`FE47D` 继续执行原 `feof`；不由 Mod 扫描记录或写行数表。原生 `FEB77` 仍只结束重入帧，真实的输入等待和后续翻页逻辑保持。此修改不改变日志的英文记录、选择动作或绘制生命周期。消息面板快照、对话重建、父缓存和高清目标等既有所有权问题仍待整改；未启动游戏、注入、模拟操作、运行产物或测试。

该源码由统一队列请求 `cc7dc905e0c8448589f4a92297bcdac4`、批次 `1635f54191ae48ada27485b377d94f08` 编译成功，事务 `bc56c2f8a3374e21a7a87a9282fdf0b5` 正式发布；完整日志、请求结果和发布回执已读取，旧件在 `回收/20261204-002158-bc56c2f8a3374e21a7a87a9282fdf0b5/`。正式和构建 Adapter 的 SHA-256 均为 `b79d532ea97f5305b5030666fcbc2595a993ea620f444882d888162f11c665f4`；有既存编译警告，没有请求 Reload。仅据静态证据实现，未经运行验证。

统一队列请求 `8e77d9755a92485fac864c40e8714f5d`、批次 `dbc8fddb3b394212856e8521ea4e3b16` 编译 Adapter 成功，事务 `877ff0916e424fcea9dea70f227e0408` 正式发布；结果与完整日志为 `build/.compile-queue/results/8e77d9755a92485fac864c40e8714f5d.json`、`build/.compile-queue/batches/dbc8fddb3b394212856e8521ea4e3b16.log`，旧件在 `回收/20261203-235931-877ff0916e424fcea9dea70f227e0408/`。构建与正式 Adapter SHA-256 均为 `fe3247cc1d5f052b6cfb4dd2a879e3ea8d7bab987dc3b7479c051e9c0ce15fb3`。编译有既存警告；未请求 Reload，没有启动游戏或运行测试。
