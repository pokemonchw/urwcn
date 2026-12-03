# 皮革加工完成消息的原生物品列表

Windows 3.89.1 `51E5B0:51E977/51E9AF`、`51EB90:51F3C4/51F83B` 将已选 `HIDEWORK_CLEAN_DONE` 与 `HIDEWORK_SOFTEN_DONE` 模板传给 `441060`。原函数在成果品质组、数量和去向处理完毕后，通过 `440B20` 生成实际物品名称或逗号连接列表，再将其代入模板，经 `4415BE → 4F6510` 输出。历史句式使用此前针对该生产者登记的 `u` 列表类型，复用原物品构词与品质／数量语义；`51E5B0` 的 `clean %s-skin` 与已登记的原皮革词法一致。`CRAFTQUALITY_LOWERED` 也在既有资源句式清单中。

依据完整反编译 `20261203-history-crop-hide-ghidra.c`、`build/analysis/handcraft-20261112/final.c` 和原始反汇编，不改加工、物品及记录业务。未启动游戏、运行测试、编写测试或断言。既有原生 UI 所有权及高清目标待确认事项见 `20261111-conversation-all-text.md`。

统一队列请求 `1b6b93dfb8a64bfc9c20edc701b4c67a`、批次 `c1d9eecbceb84b37bffa1c15ff547905` 成功，已读取结果和完整日志。正式发布事务 `001f4e1f599745e8b343118bb69d1ef1`，旧文件归档于 `回收/20261203-174054-001f4e1f599745e8b343118bb69d1ef1/`。正式 adapter 与构建件 SHA-256 均为 `7cc8d2a4881e8f52cbb8fb1f627c4f57ec75c88947561f8435eab0a5cd0483cf`，正式词库与生成词库均为 `3395b22948fd0434134e3d95e1f19f2ad770a782c0cb12d7a2e66d438ec9310a`。编译有既存警告，未请求运行中重载。
