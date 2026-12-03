# 冷感消息与铁匠指路：原生来源审查

目标为 Windows 3.89.1，原程序 SHA-256 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`。从只读 Ghidra 工程重新提取的完整函数在本地 `20261203-cold-blacksmith-ghidra.c`，提取器为 `cold_blacksmith_Decompile.java`。地址均为映像基址 `00400000` 下的 VA。未运行游戏、操作游戏或运行测试。

## 完整文本来源和分支

- `5837B0` 调用 `55F450` 选择整体体感：冻死、冻僵、麻木、刺骨寒冷、冷、微冷、凉、舒适、暖和、热、出汗等；每档原生决定简短状态或完整消息，原 `temperature` 词值已列出这些文本，颜色、阈值和是否发消息仍由原函数决定。
- 同一函数从 17 个身体索引选取部位，等级 1 输出 `!Your %s feels cold.`，等级 2/3/4 分别输出 `:You feel a %s frostbite in your %s.`，程度为 minor、serious、severe。`4D4600` 以原生 BODYPART 资源选择实际部位，并有动物肢体的原有选择；`urw_combat` 作者记录列出 24 个资源结果。三个原生格式化点（包括诊断）改为消费该函数已绑定的真实来源；之前 `Kind::domain,"bodypart"` 直接查不存在的 `message.value.bodypart`，即使同名 BODYPART 资源有译文也不使用它。历史日志读取无颜色标记的完整英文消息，新增全部资源部位与三个程度的完整原文/译文，保留原日志和分页。
- `53C480` 的全部回答：本村有铁匠时按原技能选择姓名或技能加姓名；找不到时输出没有附近铁匠；找到时输出技能、`49C7D0` 的方向加距离，并输出 `49B040` 的文化地区加 `55EC00` 的地名。`55EA60` 的 11 档及 `skilled expert` 使用现有作者词值。
- `53C220` 的智者指路复用同一方向距离和地点说明；同村、附近没有、附近有智者各自原句也保留。先前把铁匠方向距离实参标为自由专名 `n`，它会直接保留整段英文；现按两个调用者实际来源改为地理类型 `g`，并将共用的地点说明与智者指路参数改为 `g`。
- `49B970` 的八方向、正方向及 from here；`49BB30` 的公里/英里、短距离、步行时间、数字、at least 和 away；`49B040` 的文化地区与无人之地；`55EC00` 的 here at/at the region called，以及 `48E420` 的原地名和释义，都由已有完整地理词值与产生式处理。姓名和游戏生成地名仍取原生数据，不重新选择目标或改变业务字段。

## 边界和未验证事项

对话完整输入和消息 `F6510` 使用既有原生文字入口，原生 UI 保留布局、测量、换行、缓存及生命周期；本次不建立位置表或延迟重放。既有待整改问题仍包括 `modules/adapter/windows_inventory.inc:7` 手工截断、`native_footer_component.cpp` 的间距/居中和历史 Scene/renderer children 的布局所有权，见 `20261111-conversation-display-correction.md`；原生高清目标尚未确认，不因本次修改而视为解决。静态分支梳理与编译不证明运行画面或每个分支已经执行验收。

## 编译和正式发布

源码与词库保存后由根 `build.ps1 -Toolchain MinGW -Module adapter,catalog -Publish` 完成批次；请求 `83470d5e8c8742cebb6b669f43efdb9e`，批次 `d1162491f115459480142f217c5c3f6b`，请求结果 `build/.compile-queue/results/83470d5e8c8742cebb6b669f43efdb9e.json` 为成功，完整日志 `build/.compile-queue/batches/d1162491f115459480142f217c5c3f6b.log` 中无编译错误、有 77 条警告。事务 `04341390f85f49de9bfe6ae3f3ad4b3e` 已正式发布 Adapter、Catalog 模块和词库；替换前的文件保留在 `回收/20261203-161504-04341390f85f49de9bfe6ae3f3ad4b3e/`，保留原相对路径。正式 Adapter SHA-256 为 `1790fb7f94d57ea527604dd2d0674fe1d2c1d5ca72cef3d8500a39325400130b`，与构建产物一致；正式消息词库 SHA-256 为 `9db7ba26645c8e7dd6e64fef3eb3d3c3ecbcecb5dd6019e922be557fd2874590`，与源词库一致。提交前只读进程列表未发现游戏进程，未请求 Reload，也没有 Applied 回执。
