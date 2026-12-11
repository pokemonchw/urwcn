# 购买动物名单循环钩子修复

2026-12-11，Windows x86《不真实的世界》3.89.1 / Steam Build 26139145。原 PE SHA-256 为 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`。本次针对[前轮分析](20261211-animal-purchase-crash-analysis.txt)确认的 `5423DA → 5423D5` 回跳进入汉化补丁中间的问题；没有玩家异常现场，不据此宣称确认了玩家包身份或唯一异常地址。

## 源码修复

`modules/adapter/windows_conversation_text.inc` 撤销 `animal_list_item` 在 RVA `1423D3` 的 inline 登记，保留旧 ID `18848` 为退役值，其他已有 Hook ID 不移位。原 `5423D3..5423DA` 的名称扫描及循环回跳全部交回原生指令。

新 ID `188BF` 观察 `5423CB → 534C70` 的原生调用，保留其一个栈参数；只在 `after` 阶段读取 ESI 中的实际动物名称、EAX 中的原选项索引，以及 EBP 定位的原名单。沿用原有动物、选项与名单语义绑定，原调用返回后继续执行游戏自己的 `5423D0` 参数清理、名称扫描、复制和后续菜单构造。`before` 不登记来源，不改任何原参数或寄存器，也不跳过原调用。

`534C70` 的完整反编译和原指令已在前轮保存：使用 EDX 中的标签及一个栈上的命令参数，保留 ESI、EBP，EAX 返回选项记录索引；未见读取返回地址进行调用者分派。新 Hook 的位置只覆盖完整五字节 CALL，不覆盖名称扫描循环入口。其原字节为 `E8 A0 28 FF FF`，目标为 VA `00534C70`。

原动物筛选、`#索引` 命令、选项值、付款、动物交付、文本度量及游戏 UI 缓存生命周期保持原语义；没有新增坐标、布局表、页面快照、文本绘制重放或异常回退。

## 已安装旧钩子的定向退役

`modules/adapter/abi1_hook_retirement.h::retire_animal_list_hook` 复用已有私有退役工具，只识别两个确切状态：入口已经是原 `8B D6 8A 02 42`，或者是此旧 HookSpec、Slot、thunk 回放块及回跳地址均匹配的已安装 E9 补丁。前者无需写入；后者恢复原址五个字节。身份不匹配沿既有退役接口返回失败，不猜测其他补丁，不新增回退。

本地正式驻留 DLL SHA-256 为 `7342e826539dc75f1254c4c266442a0f231c832adef526592a3b89ce3729d07d`，首选基址 `64440000`，原符号与反汇编确认 inline bridge 为 `644461A1`，即 RVA `61A1`。旧 Slot 的布局为 `HookSpec[40] + code[4] + original[4]`，与 `published_thunk` 使用的已确认格式一致；旧 Hook 的 target_rva 为零，因此 original 字段等于原游戏映像基址。没有加入其他未知驻留版本的迁移分支。

`modules/adapter/module.cpp::initialize` 仅在 3.89.1 分支、安装新 Hook 之前调用该退役函数。初始化仍只发生在游戏入口前或既有主线程发布事务边界；不创建运行线程、不在任意绘制中卸钩。旧 inline 不存在被游戏缓存为函数指针的调用路径，恢复原入口后驻留 Slot 保留且不再登记；无需增加序列化字段。新调用使用独立 ID，避免驻留桥拒绝同 ID 更改 HookSpec，Host ABI 和状态格式不变。

上述原位迁移实现是静态确认后的源码能力；本次没有运行游戏或调用运行中事务来验证它。旧驻留桥身份不匹配时不能宣称可原位迁移。

## 静态证据及交付

- 原生名单指令见 [20261211-animal-purchase-list.asm](20261211-animal-purchase-list.asm)。新 Hook 在 `5423CB..5423CF`，原回跳目标 `5423D5` 位于覆盖区之外。
- 前轮入边表 [20261211-animal-purchase-hook-ingress.tsv](20261211-animal-purchase-hook-ingress.tsv) 保留为旧缺陷证据，不将其改写为修复后的运行结果。
- 本轮源码修改涉及 Adapter 的三个源文件；没有修改 Loader、启动器或词库。源码保存后由根 `build.ps1 -Toolchain MinGW -Module adapter -Publish` 统一入队，使用原 `build/mingw-x86` 增量构建。
- 当前状态：源码修改、产物编译及正式文件发布均已完成，交付回执如下。

统一队列请求 `ae03e513b4dd4d54ba8cada1a9ef8f11`、批次 `df8f4c2b21a2466eb38dddf246de1290` 完成一次配置和一次增量构建，`urwcn_adapter` 编译成功。已读取 `build/.compile-queue/results/ae03e513b4dd4d54ba8cada1a9ef8f11.json` 及完整批次日志 `build/.compile-queue/batches/df8f4c2b21a2466eb38dddf246de1290.log`（355 行）；日志包含既有函数指针转换、字段初始化、extern 初始化及未使用函数等警告，没有编译错误。

正式发布事务 `9acbc146cf224781ad87b7b37425e2c1` 已成功；回执为 `build/mingw-x86/stage/9acbc146cf224781ad87b7b37425e2c1/publication-result.json`，其中 `success=true`。替换的文件是 `package/modules/urwcn_adapter.dll`、`package/metadata/build-hour.txt` 和 `package/release.json`，旧三件先移入 `回收/20261211-123834-9acbc146cf224781ad87b7b37425e2c1/` 并保留原相对路径。正常根启动器使用的正式包已经更新；没有创建独立修复目录。

构建产物、正式 Adapter 与正式发布清单的 SHA-256 均为 `6f27d31771a8d6077bb2fa155316c86e3d1ffd4922b40cf19f24351caf1e9ba9`；回收 Adapter 的 SHA-256 为前轮分析的 `345e52818ee311e8a9adf8dad36cfcbaad7e24d8300de935263ba1e476860607`。构建时间为 `2026.12.11.12`；驻留库、启动器和词库未由本批替换。本次没有重打此前的完整 ZIP。

只读反汇编新正式 Adapter 的 `append_hooks`，确认 VA `668CDF32` 写入新 ID `188BF`、`668CDF3D` 写入站点 `1423CB`、`668CDF48` 写入目标 `134C70`、`668CDF53` 写入一个栈参数；该函数不再登记旧站点 `1423D3` 或旧 ID `18848`。初始化代码仍保留旧 HookSpec 作为退役识别输入，`668ECA7C` 使用已确认的驻留 bridge RVA `61A1`；不能把初始化中出现旧常量误读为再次安装。两份静态产物证据保存在 `build/analysis/animal-purchase-20261211/fixed-published-adapter-hooks.asm` 和 `fixed-published-adapter-initialize.asm`。

发布前只读进程列表未发现游戏进程，因此未请求 Reload，也没有新的运行中 Applied 回执。发布成功和静态产物核对不替代玩家运行效果；本次没有启动游戏。

没有启动游戏、注入进程、模拟输入、运行产物或测试，没有创建测试用例或断言。构建只用于生成交付文件。

## 仍待整改

前轮记录的 `robbery_item` 同型缺陷不在动物购买调用链，本轮未修改，仍待整改。`native_conversation_language.inc` 保留并重建整段对话内容的既有 UI 所有权问题也仍待整改；本次没有扩展或把它视为合规。历史交易文档中关于 `5423D3` 接入的正确性已勘误，相关控制流缺陷由本修复替代；历史编译和发布成功不作为运行验收。
