# 村落搜索中角色记录读取的原生错误画面

当前 Windows 3.89.1 PE 的 `53C480/53C220 → 490C60 → 4F56A0 → 40CB20` 可在实际角色记录需要从 `.CRS` 读取、且原文件打开失败时，经 `40CC67 → 4E6D20` 进入原生错误画面。`40CB71` 先由原格式 `%s/%s.CRS` 和实际目录、文件名构造路径；`40CC42..40CC5E` 在同一缓冲追加 ` open error!`。文件名与目录是原游戏数据，不能翻译或替换为推测值。

另一条条件路径从搜索期间的 `42EA10 → 42D6B0 → 42D610 → 4EE8A0 → 4F4740 → 4F4490 → 4EEB20` 进入遭遇生成，`4EEFA4/4EF052/4EF09F/4EF10F → 40D650` 可按原条件写入角色记录。`40D650` 以实际目录和角色名构造 `%s/%s.CRS`，使用 `rb+` 打开；失败时追加 ` couldn't be opened!`，`40D7B9 → 4E6D20` 显示完整结果。目录、角色名和原写入条件仍由游戏决定；静态调用关系不意味着每次问路都会发生遭遇或文件错误。该完整句式已在 `fatal.screen.form` 词库中，画面消费者仍待接入。只读反编译见 `build/analysis/blacksmith-encounter-native-20261204.c`、`blacksmith-encounter-safety-20261204.c`。

`4E6D20` 收到非空输入时，先在 `4E6D56` 以原 `%s` 复制完整错误，再依次通过 `4E6D8E/4E6DC2/4E6DF6/4E6E2A/4E6E5E → 50E5A0` 绘制五条原生文本。原生表面的颜色和文字坐标由原调用给出，之后游戏调用 `4D3C80` 等待输入并自行清理退出；汉化不得重跑文件检查、模拟输入、修改退出动作或创建另一套错误窗口。可见原文和中文候选如下：

| 原生输入 | 中文候选 |
| --- | --- |
| `{原路径} open error!` | 无法打开文件：{原路径} |
| `Thank you for playing UnReal World.` | 感谢游玩《不真实的世界》。 |
| `For latest news & updates visit UrW homepage:` | 最新消息与更新，请访问不真实的世界官网： |
| `www.unrealworld.fi` | 原样保留网址 |
| `Press a key ... ` | 按任意键…… |

`4E6D20` 的 22 个直接调用及当次第一条输入列于 [错误画面直接调用与候选译文](20261204-native-error-screen-branches.tsv)。空输入走原有无文字退出分支；在已经调用无返回的 `4E6D20` 后仍有机器码的条目仅登记直接指令，不称为可达画面。部分调用传入原文件路径，部分传固定文字或格式化的原路径；不能对所有调用按 `.CRS` 后缀处理，也不应把 `42D6B0 → 500E50` 的 `terrain`、`start` 等日志标识当作画面文本。更深层只读输出位于 `build/analysis/native-fatal-display-20261204.c`、`native-fatal-callers-20261204.c` 及 `blacksmith-search-deeper-20261204.c`，其 `*.literals.tsv` 包含指令对字符串内部的引用，不能将内部片段当作额外完整句。

已把 15 个完整固定画面文本（包括原网址）与四个保留原路径的完整句式写入 `translations/messages_embedded/values.native-fatal.zh-CN.tsv`。其中 `410D3A/56D107` 的两条固定文本只记录原直接调用，不据其存在推断可达；`4107E0` 显示的实际路径仍为原生专名，不编造提示文字，三个空输入也不构造画面。新词库项为 `fatal.screen` 和 `fatal.screen.form`，各格式的 `{0}` 仅代表实际原路径参数。

**待接入：**目前没有错误画面消费者，因此词库项存在不等于该画面已汉化。虽然 `50E5A0` 是实际原生文字调用，`module.cpp::render_request` 当前依赖 `native_targets::component_surface_source`，既有 `native_targets.cpp::create_surface/promote/replace_surface` 会调整主表面和缓存尺寸并放大旧像素；当前静态证据尚未确认可用于此画面的原生高清文字目标。按用户要求，不能据此补造目标、把低分辨率放大称为高清，或新增独立布局。须先确认该原生目标及其生命周期并整改相关目标迁移，再在原生绘制调用中接入以上各条文字。文件、影响与其他既有待整改项见 `20261111-conversation-all-text.md`、`20261203-trade-suggestion-native.md`。

继续沿该画面追踪原生目标：`517956..517976` 创建 800×600 纹理并保存至 `0A5C2020`，`5179A3..5179C2` 创建 800×600 主表面并保存至 `065BBB10`；`50E5A0 → 50DDB0 → 50BD90` 按原字符循环将字形写入该表面，`50BD90` 的坐标检查也以 800×600 为界。`4E6E66 → 4D3C80 → 50AF90` 使用 `SDL_UpdateTexture` 上传该表面的原像素和 pitch，再由 `SDL_RenderCopy` 及 `SDL_RenderPresent` 呈现。PE 导入表确认上述 SDL 身份。这确认的是游戏原始低分辨率路径和生命周期，不是独立的原生高清文字目标；未经确认不能改写上传、另行叠加文字，或将 Mod 扩大的表面冒充原生高清目标。

此项只读反编译与文案提取没有修改游戏业务源码，也没有启动游戏、触发错误、运行产物、模拟输入或测试。词库生成与正式发布状态见后续记录。

按作者词条生成 `catalog/zh-CN/messages.tsv` 后，统一队列请求 `dc475f53eb27445493fa9b791900ac63`、批次 `56785acaeed64886ae23d05b06f78bb2` 编译 Catalog 成功，并以事务 `f7cf1e3d653b432591fb9357a27ad66a` 正式发布；旧文件保存在 `回收/20261204-055718-f7cf1e3d653b432591fb9357a27ad66a/`。结果、完整日志和发布回执已读取；正式与生成消息词库 SHA-256 均为 `5aaa57e7791a90ffa0050e7533ac7b9ec4d70f13f88104b94543ef2ba4fe44ad`，本批未替换 Adapter。生成前后静态文件差异为上述 19 个新增键；未请求 Reload，没有运行游戏或测试。画面消费者仍未接入。
