# 观察燃尽火堆时的对象偏移误读

2026-12-04 用户报告观察燃尽的火堆后画面卡死。外部监控实际记录了 Windows x86 3.89.1 的 `C0000005` 读取异常，问题位于汉化 Adapter 的对象描述钩子。根据已有完整转储及原生指令离线定位；未启动游戏、注入验证、模拟操作、运行测试、添加测试或断言。

## 现场与根因

现场为 `package/crashes/20261204-023506-583-p364-t368-1/`，包含 `process.dmp`、`report.txt`、现场发布清单及恢复副本。游戏 SHA-256 为 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`；现场 Adapter SHA-256 为 `63bcdaed579a01a37b73d73cb129f2ad10ae16f908fa4d6e2972f68a80af9a0f`，与修改前正式文件一致。

故障线程 368、Windows PID 364。最后原生事件 `58439 = E447h` 是 `windows_message_format_builders::object_fixed`，挂在原生 `5076C0`，阶段为 `inline_before`。异常地址 `774CC1C7` 为 Adapter `+5C1C7`，对应以错误偏移读取对象类型的 `MOVZX EAX,BYTE PTR [EAX]`。

离线读取完整转储所得数据保存在 `build/analysis/crash-20261204-burnt-fire/native-frame.json`：

| 字段 | 现场值 |
| --- | --- |
| 原生 EBP | `0AD7EFEC` |
| 原生 EDI | `00031FBC` |
| 原生 EBX 对象索引 | `00001637`，乘原记录大小 `24h` 等于 `31FBCh` |
| 原生 `EBP-474h` 实际描述 | `burnt-out fire with still warm embers` |
| `EBP-1484h` 的 double | `5.0` |
| `EBP-1480h` 的高 32 位 | `40140000` |
| 旧钩子实际读取地址 | `0A6D28AC + 40140000 = 4A8128AC`，与异常地址一致 |
| 使用 EDI 的对象类型地址 | `0A6D28AC + 00031FBC = 0A704868` |
| 转储中的实际对象类型 | `62h`，燃尽火堆 |

[原生反汇编](20261204-burnt-fire-object-offset.asm)显示：`507C42` 先从 `EBP-1480h` 恢复对象偏移到 EDI；`507C6D` 将浮点数写入 `EBP-1484h`，`507C83` 又把 `ceil` 的结果存回同一处。这八字节覆盖了旧偏移所在的四字节。`507CA8` 的冷却分支和 `507CEE` 的温热余烬分支均直接到达 `5076C0`，没有重新填入该栈槽；EDI 仍保留真实对象偏移。高温余烬分支则经 `5076BA` 加载 EDI 后到达同一钩子。原生后续 `507F9E/507FAE` 也以 EDI 读取同一对象类型。

因此旧代码从 `EBP-1480h` 取偏移在该分支上不成立；这不是缺少译文、原文长度或火堆业务状态错误。

## 源码修正

`modules/adapter/windows_message_format_builders.inc:375` 的 `dispatch/object_fixed` 分支直接读取 `event.frame->edi`，不再使用已被原生复用的临时栈槽。对象类型判断、实际英文描述、词库来源和消息调用保持原有语义，继续进入游戏原生文字度量、分页、绘制及缓存流程。未添加保护、回退、断言、额外钩子、状态或布局，也未更改驻留桥及 ABI。

## 恢复副本与既有待整改项

现场报告为 `serialization_complete=1`、`emergency_save_committed=0`：恢复副本已写入现场目录下 `save/`，但 `src/launcher/emergency_save.cpp` 归档原角色目录的 `fs::rename(source,recycled)` 返回 `Permission denied`，没有安装到正式角色目录。本次保留该副本，不改写原存档；归档失败仍待整改，未推测占用者。

既有 UI 所有权缺口继续待整改：`modules/adapter/native_renderer_component_binding.cpp:47` 的 `Owner.children` 内容保留与遍历重画，及 `modules/adapter/native_targets.cpp:312/:466` 的原生目标替换和放大，仍不符合当前所有权及高清目标要求。影响与状态沿用 `docs/evidence/20261203-trade-suggestion-native.md` 的复查记录；本次未增加或整改这些机制，编译和发布不构成合规结论。

## 编译与正式发布

源码修正、统一队列编译和正式发布均已完成。发布前只读进程列表没有运行中的 `urw.exe`；未请求 Reload，没有 Applied 回执，未启动或重启游戏。

统一入口为：

```powershell
.toolchains/powershell/pwsh -NoLogo -NoProfile -NonInteractive -File ./build.ps1 -Toolchain MinGW -Module adapter -Publish
```

- 请求：`8ce097203f8d4f61a0985ba897af4f2f`；结果文件 `build/.compile-queue/results/8ce097203f8d4f61a0985ba897af4f2f.json` 为 `Success=true`。
- 批次：`80939f2a7f6b458e92294917f34b81bb`；完整日志为 `build/.compile-queue/batches/80939f2a7f6b458e92294917f34b81bb.log`。一次配置及一次 Adapter 增量构建完成，有既存函数指针转换、extern 初始化、缩进和未使用函数警告。
- 发布事务：`f23fc60e05d64a20aeb7ce73238b51b6`；`build/mingw-x86/stage/f23fc60e05d64a20aeb7ce73238b51b6/publication-result.json` 为 `success=true`、`runtime_requested=false`。
- 正式替换 `package/modules/urwcn_adapter.dll` 及 `package/release.json`。旧两件先移入 `回收/20261204-103836-f23fc60e05d64a20aeb7ce73238b51b6/package/`，保留原相对路径。
- 正式及构建 Adapter SHA-256 均为 `e4faf480f75868fedcd1d43f004024ec695aabed154ef030eb77519407c4961f`，正式清单登记同一身份；回收的旧 Adapter 为现场身份 `63bcdaed579a01a37b73d73cb129f2ad10ae16f908fa4d6e2972f68a80af9a0f`。

结果、完整批次日志、发布回执、清单和上述文件身份均已读取。下次由用户正常使用根目录启动器时加载正式修正版；此交付不代替游戏内验收。未运行任何游戏产物或测试。
