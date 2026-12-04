# 护甲覆盖统计页漏译

2026-12-04（Asia/Shanghai）。用户截图中的标题、七种防护选项、装备标题、防护类型、色阶图例、说明和百科预览均为英文。本次依据原始 Windows x86《不真实的世界》3.89.1 PE、现有源代码和用户截图处理；没有启动游戏、注入验证、模拟输入、运行产物或测试，没有创建测试用例或断言。兼容业务模块交接使用用户已授权的正式发布事务。

## 原生来源与消费者

原 PE 为 `/home/lulika/.local/share/Steam/steamapps/common/UnRealWorld/urw.exe`，SHA-256 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`。反汇编摘录见 `20261204-armour-coverage-native.asm`；只读 Ghidra 工程提取了 `4FC6E0/4FC8D0/448EF0/514680/4CFAF0`，结果位于本地 `build/analysis/armour-coverage-20261204/native.c`，没有运行游戏。下表地址为 RVA。

| 原生边界 | 静态语义与处理 |
| --- | --- |
| `FC732 → FC650`、共享 `FC676 → F8F80` | 原完整框架使用 `bg-coverage.jpg` 及 `ARMOUR COVERAGE STATISTICS`；仅在该同步框架内借入“护甲覆盖统计”。共享标题不重复安装 Hook。 |
| `FC799 / FC7E1 / FC817 / FC84B → 10E5A0` | 原防护类型表头及低／中／高三档色阶文字；原生渐变色条与人体填色不改。 |
| `FC8A5 → 10E5A0` | 原生循环读取栈中的六个固定英文说明资源，各走同一完整文字调用；以各次实际输入查词，不建立 Mod 行号、坐标或文字槽位。六段连读保留原段落完整含义。 |
| `FCA39 / FCA4D / FCA61 / FCA75 / FCA89 / FCAA0 / FCAB7 / FCACE → CFAF0` | 原生 B/P/S/E/T/W/A/ESC 动作。译文保留 `<B>` 等原高亮字母及 `.` 分隔语法；中文键帽与说明交给原 `114680`。原动作寄存器与选项值不变。 |
| `1146DD / 1148E9 / 11498A` | 复用原按钮扩展，分别向原平铺尺寸提供分隔符之前的完整字宽、在原 `%c` 缓冲中提交完整编码字形、向原字符循环提供完整字形推进及索引。原 `.` 分支继续决定说明文字的起点。 |
| `CFC40 / CFC5D` | 复用已有两个原生度量 Hook；仅在本页按钮的同步作用域扩展键帽及完整标签宽度，原生后续存储与去除高亮标记单元的运算继续执行。没有新增命中矩形或坐标表。 |
| `FCB30..FCBA7`、`FCBC3 → 115E70` | 原条件选择整体防护、所选防护或真实物品名称。前两种按完整原文翻译；物品分支取同一原生过滤字符串，通过已有物品语法投影，避免按全大写副本查普通词条。截图的 `fur boots` 已有“毛皮靴”。 |
| `FCB7A..FCB7F`、`FCB81 / FCB87` | 原生比较长度是否小于26个 font8 字符；超限时在24字节处写入两点与 NUL。向同一原比较提供完整中文字宽，并在同一原索引写入边界扩展到完整编码字形；比较的原 `JB` 指令保留，英文及翻译不可用时保持原比较、截断和实际显示输入。没有调用消费者侧的旧 `native_text_limit`。 |
| `48FA1 → 51770`、`48FA6..48FBC`、`48FF4 → FC8D0` | 装备检查入口生成实际物品名，原生复制到其局部缓冲后作为 EDX 过滤字符串传入本页；不读取其他当前物品或推测记录。 |
| `FCD4C → 10E5A0` | 游戏已经依据原攻击类型拼成的完整 `...against: …`；为七种结果及原无后缀输入提供精确词值，不代替其选择分支。 |
| `FCAE0 → 3CA90` | 原主题 `ARMOUR MATERIALS` 和固定说明。同步作用域复用 `3CBA8 / 3CC8A / 3CCF3` 的既有标题、摘要与 F1 按钮 Hook；显示“护甲材料”及中文说明，F1 的英文主题检索保持原值。百科按钮使用已有“不真实的世界”译名。 |

## 实现与所有权

新增 `modules/adapter/windows_armour.inc`，新 Hook ID 为 `18E00..18E05`、`18E10..18E14`、`18E20..18E27`。`module.cpp` 注册分发与三个同步作用域；`windows_wounds.inc` 复用共享框架标题 Hook；`windows_encyclopedia.inc` 复用共享预览文字 Hook；`native_button.h` 及 `windows_creation.inc` 扩展原按钮的字形和度量消费。其余界面不进入本页作用域。

`translations/messages_embedded/values.armour.zh-CN.tsv` 增加30条完整原生显示输入的词值，另更正已有护甲材料预览句的中文措辞。译文只借给正在执行的原生调用；不经 `translate → note_source` 留存字段，不登记独立文本组件或整页内容。框架、面板、动作和预览的同步调用使用已有 `begin_native_owner/end_native_owner`，避免通用绑定层为这些新增入口保存另一套组件。没有新增热交接状态或 ABI。

装备标题的临时编码输入仅存在于原比较／索引指令到原面板调用之间，之间没有输入等待。它不保存位置、裁剪区、样式、页面或绘制贡献；原面板调用消费后立即释放，不进入字形缓存、保存状态或 SDL 上传／呈现路径。26及24来自上述原指令的格式上限，不是 Mod 布局或行槽。原比较仅 CF 在下一条 JB 活跃；原英文 ECX 长度差仍执行，中文时只扩展该比较的 CF 来源。两点及 NUL 的扩展直接取代 `FCB81/FCB87` 原字节索引写入，不另造一次截断决策。

原生主面、菜单记录、背景、上传、呈现与正常缓存生命周期继续沿既有路径。翻译不可用时显示该次已确认的原生完整输入，按用户2026-11-11授权处理；不设置反复重建、替代 UI 或其他错误兜底。

## 尚待整改的既有边界

| 文件、位置 | 影响与状态 |
| --- | --- |
| `modules/adapter/native_targets.cpp::promote/replace_surface`（文件开头已有审查注释） | 公共路径仍由 Mod 替换和放大原生目标；该页独立的原生高清目标接口尚未确认，待整改。本次沿已确认的文字调用和既有字形提交接口消费实际目标，不新增目标替换、延迟叠字或低分辨率文字放大路径，也不宣称高清边界已解决。 |
| `modules/adapter/native_parent_cache_language.inc::armour/family`、`native_hud_language.inc::rebuild` | 既有父页重建仍保存和恢复页面状态，待整改；本次没有增加页面快照、字段或自行触发该重建。当前已缓存英文的更新取决于既有原生构建边界，模块 Applied 不等于当前页已经全部重绘。 |
| `modules/adapter/native_menu_model.cpp`、`native_menu_storage.cpp`、`native_menu_component.cpp::paint` | 公共菜单仍存在 Mod 留存记录与重建的既有问题，待整改；本次没有新增菜单源绑定，实际动作仍由游戏构造和消费。 |

这些问题不因本轮汉化编译或发布而视为合规；不使用先前“伤势页已高清”的历史表述代替本页证据。源码接入、产物编译和正式文件发布状态分别记录如下。

## 交付状态

词库生成得到103815项，相对前一正式词库新增30键、更正1项预览译文。第一批根队列请求 `c697b32647414cc688df2a0d1e2c47dd`、批次 `156ba515e1674eb7a80deeca0f44a220` 成功编译 Adapter/Catalog，并以事务 `f652694d06dd424a8e4c447862fbf56b` 正式发布；PID368 返回 Catalog 第2代、Adapter 第3代 Applied。已读取完整请求结果、批次日志和发布回执；旧 Adapter、词库和清单位于 `回收/20261204-154406-f652694d06dd424a8e4c447862fbf56b/package/`。

第一批完成后，继续静态反编译发现物品标题的原生26字符比较及24字节截断；初版只在面板输入翻译完整物品名称，会绕过该原限制，已明确作为本轮待补项并补接原比较与索引边界。第一批 Adapter 为 `e3057481526cd05846fb36bb62828e7a29f984752387c13b4d56c56f807a555f`；第一批及当前词库为 `067e24b6964b5e01e8aaa4684c5648190bd4bfbd8f627aad9100eab5f04220ce`，均已核对构建输出、正式文件和清单。

补充源码保存后再提交根统一队列，批次完成前未继续修改所属产品源码：

```powershell
.toolchains/powershell/pwsh -NoLogo -NoProfile -NonInteractive -File ./build.ps1 -Toolchain MinGW -Module adapter -Reload -TargetPid 368 -WinePrefix '/home/lulika/.local/share/Steam/steamapps/compatdata/2735482958/pfx' -WinePath '/home/lulika/.local/share/Steam/steamapps/common/Proton - Experimental/files/bin/wine'
```

| 项目 | 最终回执 |
| --- | --- |
| 请求／批次 | `207adad469b046fca779b83b331c1d92` ／ `9286bf5c0e4f4f73a7ab5b0060400972` |
| 请求结果 | `build/.compile-queue/results/207adad469b046fca779b83b331c1d92.json`：`Success=true`、`PublishRequested=true`、`ReloadRequested=true`，已读取。 |
| 完整批次日志 | `build/.compile-queue/batches/9286bf5c0e4f4f73a7ab5b0060400972.log`，已读取；一次配置、一次增量构建。函数指针转换、extern 初始化、既有缩进及未使用函数警告仍存在，无编译错误。 |
| 正式发布 | 事务 `29d03537188446b0893c005dd89aa83b`；`build/mingw-x86/stage/29d03537188446b0893c005dd89aa83b/publication-result.json`：`success=true`、`runtime_requested=true`、`applied=true`，已读取。 |
| 替换文件 | `package/modules/urwcn_adapter.dll`、`package/release.json`；词库沿用第一批已发布文件。 |
| 旧件回收 | `回收/20261204-154808-29d03537188446b0893c005dd89aa83b/package/`，旧 Adapter 和清单先移入，再写入新文件；原相对路径保留。回收 Adapter 哈希与上述第一批一致。 |
| 最终 Adapter SHA-256 | `1ec63195f7d275cf8bab6aba01bce027a409838c9944c514444db266fd57f99a`；构建输出、正式文件、正式清单及 Applied 回执一致。 |
| 当前进程交接 | Windows PID368 先返回 `ReadyToPublish`，再返回 Adapter 第4代 Applied；没有要求退出或重启，也没有代理发送界面输入。 |

源码修改、Windows 产物编译和正常 `package/` 正式发布均完成。没有建立平行运行包；原生高清目标及既有缓存重建待整改状态仍按上表记录。Applied 仅证明业务模块交接，没有运行游戏或测试来验证本次实现，也没有当前页视觉验收结论。
