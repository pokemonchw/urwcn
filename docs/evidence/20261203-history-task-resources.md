# 制作结果和任务提示的历史构词

`440B20` 在单件结果上组合原物品与品质，多件结果先按原计数及品质组建立逗号分隔的描述，再追加原 `452640` 物品结果。`4415A5` 选用五个原有完成／继续准备资源；历史解析复用原物品、数量和品质词，并处理这个列表。`41BEE0/44CB93` 以物品和 `4199B0` 时间组成尚未准备好提示。`468740` 的附近或背包材料可能是一项或原逗号、and 连接的多项，`469659` 也可输出单件；这些记录均消费原始物品文本。

`4A2473` 的阻路提示使用 `4076C0` 地形及 `562BD0` 原冠词；`52DC85..52DE72` 原资源区分玩家、其他人物及仅听到声音。`520DAD/521C9B` 为原工序记录生成沤制、植物干燥、筋腱干燥消息，再由 `44152D` 输出。`489B77..489C68` 的四条任务中断资源携带原人物描述。另补 `DROP_ITEM/PICK_UP` 的对应分支和 `EAT_COMPLETE/EAT_PARTIAL`、`POUR_SOURCE_OK`、`REPAIR_CANT`、`RAWMAT_INVALID` 资源的完整结果。

原生证据见 `build/analysis/handcraft-20261112/final.c`、`20261112-handcraft-resource-texts.tsv`、`settlement-dynamic-format-resources.tsv` 和 `settlement-formats-implemented-sites.tsv`。原生 UI 所有权、高清目标和历史原文身份歧义仍依 `20261111-conversation-all-text.md`、`20261111-message-history-missing-text.md` 留待整改；没有运行游戏或测试，也没有创建测试或断言。

统一队列请求 `ae62c72c73e1406b9d32c3ead19d379f`、批次 `8adf4a68b6a34c7fb3736d92b82e523c` 成功；已读取结果与完整日志。事务 `5cbfd418e70b4ae4af3262e9d0b69a15` 已正式发布 adapter 和词库，原交付文件在 `回收/20261203-172441-5cbfd418e70b4ae4af3262e9d0b69a15/`。正式 adapter 与构建件 SHA-256 均为 `1c2b6236b54a4d53089df89dc0888a21571ab0636ef4e4a46ae02ee920ccc0cc`，正式词库与源码词库均为 `545c1e0ba60ba6596d558cb2d6dbb25dbf8802ce5d0f8cbf6b45ef29fa3753ae`。发布前未发现游戏进程，无 Reload。
