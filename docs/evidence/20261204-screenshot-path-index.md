# 冷感消息与铁匠指路的反编译索引

对象是当前安装的 Windows 3.89.1 原程序，PE SHA-256 为 `c6ed73642c1b1cb1f86b818c7586224398c2f0554f6114ced31bc40ff071806d`。本索引汇集本次已按原函数或资源选择追踪的分支；候选清单不等于已执行路径，也不把外部修改的资源或无法从旧记录还原的身份当作已确认数据。

截图中的三条消息分别对应 `55F450 → 5842DB` 的 `You feel a bit cool.`、`4D4600 → 5844BB` 的 `!Your hand feels cold.`，以及 `58479D..584805` 的 `:It starts to snow.`。当前词值分别为“你觉得有点凉。”“你的手感到寒冷。”“开始下雪了。”；前缀 `!`、`:` 是原实时消息标记，历史正文不包含前缀。第二张图的人物标题和铁匠答复分别来自 `4AD4F0(flags=4)` 与 `53C480`；技能、方向、距离、地区和地点是当次原生参数，静态代入示例见 [指路参数来源](20261203-npc-directions-native.md)。这些对应关系是原指令和词库的静态结论，不是运行画面验证。

## 消息与身体状态

- [身体部位索引及动物替换分支](20261204-bodypart-native-branches.tsv)、[冻伤程度分支](20261204-frostbite-level-branches.tsv)和[96 条身体部位消息](20261204-cold-bodypart-messages.tsv)：原索引、类别替换、程度选择、实时文字和历史文字；资源复制边界见 [身体部位来源](20261203-cold-bodypart-copy.md)。
- [玩家冷感的 68 条消息候选](20261204-player-cold-message-candidates.tsv)：当前路径实际传入角色参数 `-1`，从 17 个玩家部位构造寒冷及三档冻伤文字；其余身体资源用于其他原生来源。
- [冷感消息的选择条件](20261204-cold-message-selection.tsv)：原生部位循环、时间门槛、随机候选、最终显示门槛与实际消息；时间单位不在此表推定。
- [冷感后的 HUD 及地图文字边界](20261110-hud-map-all-text.md)：状态、动作、地点、月份、比例尺等已确认消费点及翻译不可用时的实际原文；速度标题与数字的原生调用、既有 UI 待整改项另见[原生 UI 审查](20261111-conversation-all-text.md)。
- [HUD 地点原生分支](20261204-hud-location-native-branches.md)及[地形／族属词值](20261204-hud-location-source-terms.tsv)：原坐标选择、有无前缀、地形特殊返回与已提取词值；不把正式词库存在当成重绘或高清目标已闭合。
- [冻伤至伤势的原生对应](20261204-frostbite-injury-transition.tsv)：三档冻伤显示后的原伤型、等级与名称表索引。
- [冷感原生格式分支](20261204-cold-native-format-branches.tsv)：`5837B0` 内直接格式化调用、当前 PE 的实际格式地址与正式词值，包括调试分支。
- [跌落身体部位消息](20261204-fall-bodypart-branches.tsv)：复用同一部位生产者的安全落下和撞伤两条原生分支。
- [伤口处理动作](20261204-injury-treatment-actions.tsv)与[处理结果](20261204-injury-treatment-outcomes.tsv)：原选择器、六种伤口评价和处理引发出血分支。
- [伤病名称分支](20261204-injury-name-branches.tsv)和[伤病变化分支](20261204-injury-change-branches.tsv)：七个疾病固定分支、原伤势表的 18 个非空名称候选及四种变化尾句；恢复选择见 [伤病恢复来源](20261203-history-recovery-weather.md)。
- [战斗攻击资源分支](20261111-combat-narrative-branches.md)及[攻击词值](20261203-history-combat-word-values.tsv)：攻击动词、名词与命中资源；铁匠搜索可能进入的遭遇生成及其动物攻击字段另见[指路参数来源](20261203-npc-directions-native.md)。
- [伤口名称分支](20261204-wound-label-branches.tsv)：另一原生伤口名称生产者的疾病选择和 18 个非空伤口名称槽；它与伤病名称生产者的表和侧别规则不同。
- [疾病与草药效果消息](20261204-illness-symptom-branches.tsv)：恶心、呕吐、腹痛、中毒、发热、喷嚏及梦境状态的原生消息；随机选择和间接调用见 [疾病消息来源](20261204-illness-symptom-native.md)。
- [草药效果名称表](20261204-herbal-effect-name-branches.tsv)：原初始化循环的 22 个非空名称及 10 个空槽。
- [原生伤害结果表](20261204-native-wound-result-candidates.tsv)：战斗计算使用的 285 个初始化单元及其等级；范围不扩展到其他伤势写入。
- [伤势写入调用](20261204-injury-writer-calls.tsv)：七个直接调用的原类型与等级来源。
- [行动受限原因](20261204-mobility-reason-branches.tsv)：五种原因、原组合形式和空原因提示。
- [身体条件与动作限制](20261204-physical-restriction-branches.tsv)：姿态、伤势列表、需求部位及动作提示；38 个直接调用见 [动作调用来源](20261204-physical-action-callers.tsv)，90 个固定活动返回见 [原生活动输出](20261204-native-activity-outputs.tsv)，详细说明见 [限制消息](20261203-history-action-restrictions.md)。
- [动作资源分支](20261204-movement-resource-branches.tsv)：飞起、落下、潜水、爬树和扑倒等资源的可见、可听见与玩家分支；调用边界见[动作消息来源](20261203-history-mobility-encounter.md)。
- [人物描述状态分支](20261204-creature-profile-branches.tsv)：姿态、行为、伤势、活动和关系词流；原生中间缓冲及历史记录的限制见[观察消息来源](20261203-history-observation.md)。
- [查看页腿部描述分支](20261204-creature-leg-profile-branches.tsv)：按原生单精度比较、连续覆盖和实际资源列出空结果及四种伤情文字；页面中文消费和高清目标仍待确认。
- [查看页腿伤代词分支](20261204-creature-leg-subject-branches.tsv)：安装资源的玩家、男性、女性及默认代词，单独处理此处英文系动词；页面中文消费仍待接入。
- [查看页神情分支](20261204-creature-mood-branches.tsv)：原特殊类别及实际 16 位值对应的十种神情；原参数条件及数值计算见[观察消息来源](20261203-history-observation.md)。
- [查看页饥饿和疲劳分支](20261204-creature-status-branches.tsv)：狗饥饿三次条件写入及最终覆盖、五档疲劳和不追加分支；原列表与页面消费边界见[观察消息来源](20261203-history-observation.md)。
- [查看页持用和盾牌分支](20261204-creature-equipment-profile-branches.tsv)：两次原资源选择、盾牌三种位置的位覆盖顺序和未覆盖分支；显示消费者待接入。
- [查看页标题与百科预览分支](20261204-creature-page-preview-branches.tsv)：角色描述标题、原英文检索、预览说明及 F1 动作；显示消费者仍待接入。
- [百科预览直接调用](20261204-encyclopedia-preview-direct-calls.tsv)：九处原调用及六处已有作用域，区分固定说明、空说明与实际主题；另三个消费者仍待确认。
- [百科预览候选](20261204-encyclopedia-native-preview-candidates.tsv)：当前安装资源的 313 个主题行、原摘要、Windows 宽版原生截断后的显示输入及经逐项回查的中文词值；另三处 Windows 预览消费者仍未接入，Linux 不同宽度及已有固定摘要的问题见[静态记录](20261019-culture-info-metrics.txt)。
- [查看页动态文字入口](20261204-creature-page-dynamic-inputs.tsv)：正文 13 处动态输入的原生产者、来源关联及未接入的页面消费者；颜色和句点等固定标记另见[原生追加点](20261204-creature-page-append-sites.tsv)。
- [查看页列表连接边界](20261204-creature-page-list-grammar.tsv)：三处原词记录范围、逗号阈值及各自的句末标记；中文列表消费者仍待接入。
- [查看页固定标记](20261204-creature-page-markup-branches.tsv)：14 个追加调用逐一列出中文句号和原颜色、换行标记；页面消费者仍待接入。
- [查看页调试格式分支](20261204-creature-debug-format-branches.tsv)：29 个后段格式调用中 27 个进入原词流，另两项分别为文件路径和被覆盖的缓冲；同时列出两处位标记和两处装备调试格式。格式来源及显示边界见[观察消息来源](20261203-history-observation.md)。
- [防御动作回显](20261204-defense-menu-history.md)与[制作选项数量回显](20261204-recipe-count-history.md)：按原生标题、动作、物品和数量处理历史正文；原生截断造成的身份缺失单独记录。
- [整体体感输出](20261204-temperature-output.tsv)：`55F450` 的 13 组简短状态与完整句；`5837B0` 的寒冷、冻伤及相关消息说明见 [冷感与铁匠指路来源](20261203-cold-blacksmith-native.md)。
- [饥饿与口渴分支](20261204-hunger-thirst-branches.tsv)：原状态阈值、十四种实时及历史句和两种空返回。
- [疲劳消息分支](20261204-fatigue-message-branches.tsv)：原阈值选择的七对状态词及句首。
- [水温分支](20261204-water-temperature-branches.tsv)：`55E4D0` 的八种原词、区间、实时及历史消息。
- [地形观察固定消息](20261204-terrain-observation-fixed-branches.tsv)、[原地形名称候选](20261204-terrain-observation-name-candidates.tsv)和[文化观察候选](20261204-terrain-observation-village-candidates.tsv)：固定前缀及追加分支、初始化表中的 76 个名称和 140 个文化句候选。
- [地点进入消息](20261204-entry-message-branches.tsv)：营地、洞穴和聚居区的地形分支。
- [进食口味消息](20261204-eating-taste-branches.tsv)：六种原资源结果与各组四种结尾。
- [降水变化消息](20261204-precipitation-messages.tsv)：雨雪开始、停止、增强、减弱的八条原生文字及历史正文；选择条件见 [天气变化](20261203-weather-change-message-branches.md)。
- [天气预报描述](settlement-weather-description-inventory.tsv)：温差、雨雪与降水强度的 70 条有限完整句；预报时段和村民闲谈的当次调用见 [天气预报来源](20261020-message-weather-boundaries.md)。
- [村民问候与天气闲谈](20261204-village-greeting-weather-branches.tsv)：七个问候、儿童后句和三个天气闲谈随机选择。
- [雨雪休息分支](20261204-sleep-precipitation-branches.tsv)：原状态与天气条件选择允许休息或拒绝休息的文字。
- [休息唤醒分支](20261204-sleep-wake-branches.tsv)：寒冷、雨雪、噩梦、攻击、声音及其他唤醒原因的原跳转表和文字。

## 铁匠、智者和位置

- [指路入口分支](20261204-direction-entry-branches.tsv)：水源、村庄、湖泊、洞穴、铁匠与智者选项，以及拒绝和原提示。
- [村民话题菜单分支](20261204-village-topic-menu-branches.tsv)：铁匠询问所在菜单的治疗、订单、雇佣、技能及指路选项和原资格条件。
- [闲谈后续选项](20261204-village-gossip-followup-options.tsv)：选中人物后的默认问句、类型覆盖及两种代词选择；原姓名和选项动作保持游戏输入。
- [村民治疗答复](20261204-village-healing-dialogue-branches.tsv)：原声望拒绝、治疗动作、伤病槽更新与完成答复。
- [同伴状态答复](20261204-companion-status-dialogue-branches.tsv)：菜单后续 `540B20` 的饥饿、离队、期限、护送及装备报酬文字，参数与原状态更新仍由游戏选择。
- [铁匠与智者指路答复](20261204-blacksmith-sage-answers.tsv)、[铁匠技能等级](20261204-blacksmith-skill-levels.tsv)和[同村人物位置答复](20261204-village-person-location-answers.tsv)：原生固定文字、等级范围、当次参数和原条件。
- [附近铁匠与智者搜索分支](20261204-nearby-smith-sage-search.tsv)：原搜索范围、50 条候选上限、人物标记及排序条件；搜索及原地图记录仍由游戏处理。
- [角色记录读取的原生错误画面](20261204-native-error-screen.md)：原五条文字调用和 22 个直接调用来源；固定文本和路径句式已写入正式词库，显示消费者仍待在已确认的原生目标接入。
- [物品列表查找的原生诊断画面](20261204-native-item-lookup-screen.md)：条件遭遇生成后，原物品查找失败时的两条实际文字调用；固定标题已列词库，显示消费者与高清目标仍待确认。
- [同村人物方向答复候选](20261204-village-person-location-candidates.tsv)：室内／走动、代词及原方向短语的完整组合；原坐标和视线决定实际答复。
- [找到说话者后的对话状态](20261204-person-location-dialogue-continuation.tsv)：自我介绍、原状态分派与直接选项；其调用的其他完整对话函数分别保留在对应来源记录中。
- [同行活动与期限来源](20261203-dialogue-escort-duration.md)：五处直接活动生产者调用，以及期限资源与原答复覆盖分支的首次显示绑定；现有对话重建仍待整改。
- [同行装备选项](20261204-companion-equipment-options.tsv)：原人物标志与装备准备返回值决定的四种交付／撤回选项和原命令。
- [同行准备答复](20261204-companion-readiness-branches.tsv)：食物和武器不足可连续出现的顺序、准备完成及原返回值。
- [原生物品选择文字](20261110-inventory-all-text.md)：交易和交付后续使用的选择器文本与原生调用；翻译不可用时完整原文进入同一消费者和菜单行。
- [同伴命令与行动答复](20261204-companion-command-branches.tsv)：同伴指令菜单、群体选择以及生火、伐木、加工、分割和烹饪函数中的固定答复；这些动作仍由游戏处理。
- [原生目标选择文字](20261110-direction-dialog-all-text.md)：砍树、木材加工等后续提示的原生调用和完整输入；翻译不可用时继续显示该次原文并使用同一原生文字流程。
- [装备处理的间接消息](20261204-companion-equipment-indirect-messages.tsv)：原地图物品上限提示及债务调试消息，含各自原调用路径和条件。
- [其他地点指路分支](20261204-other-directions-branches.tsv)：附近／远处村庄、湖泊及洞穴的找到、未找到和后续原选项。
- [水源指路分支](20261204-water-directions-branches.tsv)：找到／未找到及室内、拐角、附近、可见和米／码方向片段。
- [方向与距离词表](20261204-direction-distance-terms.tsv)、[地区候选表](20261204-native-region-candidates.tsv)、[地名词素表](20261204-native-place-components.tsv)及[地名组合候选](20261204-native-place-candidates.tsv)：原生词值、参数化片段和初始化槽构词；传参及可达性范围见 [指路参数来源](20261203-npc-directions-native.md)。
- [地理词域同形表](20261204-geography-lexeme-domain-collisions.tsv)：地形、地名前缀及地名后缀中拼写相同而译义不同的词值，须按原生来源区分。
- [铁匠与智者距离阈值](20261204-npc-distance-threshold-branches.tsv)：当前指路调用的公里／英里距离分支及数字距离；其他调用的步行时间词另列于方向与距离词表。
- [铁匠搜索距离输出](20261204-blacksmith-search-distance-outputs.tsv)：按原搜索范围及浮点换算整理出的 14 条不同公制／英制距离候选和对应轴差。
- [铁匠与工匠称谓](20261204-native-smith-craftsman-names.tsv) 和 [村民称谓候选](20261204-native-villager-name-candidates.tsv)：原文化表及生成器构成的候选；实际生成和姓名选择仍由游戏决定。
- [人物标题名称分支](20261204-npc-heading-name-branches.tsv)：标题所用 `flags=4` 的原姓名标志、描述组合和译文格式；动物描述仍按原类别与类型分支生成。
- [智者技能自述](20261204-sage-skill-replies.tsv)、[村民技能自述](20261204-villager-skill-speech.tsv)、[武器技能词形](20261204-weapon-skill-values.tsv)、[武器等级组合候选](20261204-weapon-skill-candidates.tsv)、[工艺技能组合候选](20261204-craft-skill-candidates.tsv)及[铁匠等级与品质分支](20261204-smith-skill-quality-branches.tsv)：原文化、人物标志、武器技能、工艺等级和品质选择的答复。
- [草药任务配方名分支](20261204-herbal-quest-blends.tsv)：任务正文中四种原生配方名称及完整句。
- [藏宝地点与地形来源](20261203-dialogue-treasure-landmark.md)：洞穴、峭壁、小岛、地形及地点参数的原生选择和词域。
- [强盗目击者任务答复](20261204-robber-witness-talklines.tsv)：原记录中七个已写入的 TALKLINE 正文及其已提取选项、静态地理和姓名来源；其他任务记录另见对应证据。
- [强盗委托发起人答复](20261204-robber-giver-talklines.tsv)：按 `54BA30` 中已确认的记录写入列出 15 个答复槽及其动态来源；未列出的槽不能据此断定不存在间接写入。
- [任务装备基础候选](20261204-quest-gear-base-candidates.tsv)：当前安装物品基础表中与原需求任务刀／箭筛选相关的 14 个名称及已登记词形；实际数量、品质和修饰仍由原任务与物品生产者决定。
- [任务装备数量分支](20261204-quest-gear-quantity-branches.tsv)：原箭堆筛选、整数数量／随机数量、刀分支及任务终止条件，均由原生代码决定。

对上述任务源清单作静态字段盘点：431 条已列出的选项有原文的选项和附带答复均有对应译文；235 条字面候选中，9 条没有译文的项目是 `TALKLINE` 控制值、日志标识或 `plr_gender` 内部键；141 条格式候选中，21 条没有译文的项目是任务控制格式、任务文件路径或资源键。该盘点只核对清单字段，不证明动态拼接或其他未列出调用已经完整处理。

另有 49 条选项格式候选：4 条整项 `%s` 没有独立译文，原生分别从奖励结构的 `+65h` 取完整询问；法术、藏宝和授课询问的来源及登记句式见 [对话分支回查](20261203-dialogue-branch-closure.md)。其余有原文的选项、附带答复均有作者译文。该统计同样不证明旧任务中未知来源或所有重绘已闭合。
- [授课奖励技能和等级候选](20261204-reward-lesson-candidates.tsv)：原技能选择、0–80 分及 40 分处不同的教学答复；候选不代表所有组合可达。
- [报酬比例分支](20261204-reward-fraction-branches.tsv)及[完整句候选](20261204-reward-fraction-sentences.tsv)：交易、订单与报酬中的原比例判断和十二种词值。

## 订单后续

- [铁匠服务入口](20261204-blacksmith-service-entry.tsv)、[制作类别](20261204-blacksmith-category-options.tsv)、[类别制品选择](20261204-blacksmith-category-products.tsv)及[31 条默认订单记录](20261204-blacksmith-default-records.tsv)：服务拒绝与询问、原类别、制品、数量、期限和技能筛选数据。
- [订单确认及选项](20261204-blacksmith-order-confirmation.tsv)、[订单进度答复](20261204-blacksmith-order-progress-answers.tsv)及[订单时间分支](20261204-blacksmith-time-branches.tsv)：单件、多件、完成、未完成、逾期资源和实际时间来源；详细生成链见 [订单与交付](20261203-blacksmith-order-items.md)。
- [订单物品与时长来源](20261203-blacksmith-order-option-provenance.md)：逐项选购、清单、接单和开始制作时沿当次原生来源传递；单件和多件时长均消费当次选中资源。

## 当前边界

在 `ed0e991a9efb46f29e1b4e5c7bf0cde9` 正式词库发布后，按各表中的完整原文与中文逐项重新对照：96 条受寒／冻伤、13 条整体体感、8 条降水变化及 8 条水温历史正文均与正式词库一致。这个静态对照不验证运行画面、原生排版或未列入表的动态来源。

后续回查 `55F450` 两个实际调用的显示消费者：短状态在 `4FA074` 使用 `hud.condition`，完整体感句使用消息 `temperature`。此前误用后者比较短状态，导致三项证据表被短暂改错；现已按 HUD 正式词库撤回，详见 [身体部位及体感来源](20261203-cold-bodypart-copy.md)。这一修订没有修改正式词库，也不代替运行验证。

`4FA074` 所属的旧 HUD 摘要组件曾保存体温等原始状态，旧源码还包含重入 `4F9910` 并替换 `55F486` 体温读取的代码；后续对调用图的更正和局部移除见下文及 [原生 UI 审查](20261111-conversation-all-text.md)。词库与首次显示入口的静态对应不能证明其他重绘路径符合原生 UI 生命周期要求。

正常 HUD 状态摘要调用已交还原生读取：事务 `bfaa353e2d6549e0a6b0b56c54fd0da5` 发布的 Adapter 仅在旧组件重建时使用摘要快照，普通调用不再替换原体温等读取。请求 `d02b81957d984934aa5b61df3d983542`、批次 `755af5181f144984bbed2dcf5d877440` 成功，旧件位于 `回收/20261204-044043-bfaa353e2d6549e0a6b0b56c54fd0da5/`；当时正式与构建 Adapter SHA-256 均为 `421f512b1aa82ef9f99c4d0e32bdcd332929bff95498dbb436cd407d9b102ce6`。已读取完整结果、日志和回执，编译有既存警告，未请求 Reload；旧摘要保存与重建仍待整改。

三个 HUD 状态文字入口不再登记额外保留文字字段，由事务 `34f317bfbaed4ccf897f7d98be075aa7` 正式发布；请求 `97903f1da44342648bc688642545a8ee`、批次 `0aabd6bf68054d7295e92dda00e65675` 成功，旧件位于 `回收/20261204-044142-34f317bfbaed4ccf897f7d98be075aa7/`。当时正式与构建 Adapter SHA-256 均为 `6cd0e4d2f4b2e8b4a4fe5d54569419f0b6d5b3e5f4d23f4720f4a6e9b645e1c2`，词库未变；已读取完整结果、日志和回执，编译有既存警告，未请求 Reload。

继续按调用图核对并移除五处 HUD 摘要组件登记和 17 处摘要状态读取钩子，原 HUD 调用及读取直接执行；先前将旧摘要组件的无已知调用者的 `paint` 说成当前必然执行路径的记录已更正。事务 `35dd3a08e205408fa73b92ea708b0ce7` 发布当时的 Adapter，请求 `c1c874e39b864012878cc98fc5f2556c`、批次 `d781e0f4621c4c4d9e53c4f2e6e2111e` 成功，旧件在 `回收/20261204-044407-35dd3a08e205408fa73b92ea708b0ce7/`；当时正式与构建 Adapter SHA-256 均为 `c4aed25e79e3cb5acb7a5bc8437836e1c834c89adb1b504b60d749b1e546886c`。完整结果、日志和回执已读取，未请求 Reload。

旧的 `native_component_model::paint` 及其专用技能帮助钩子已移除；事务 `439f5d56af7544ffa13055245b708f2a` 正式发布当时的 Adapter，请求 `c0e470a0d94c4b14a076fc439a3c02ff`、批次 `e19ad43fdd5747158da8fff39184f5ea` 成功，旧件在 `回收/20261204-044539-439f5d56af7544ffa13055245b708f2a/`；当时正式与构建 Adapter SHA-256 均为 `64c0db36ac1621d936ebc406c688f6b4a0e023e257139aa8c4da06d3c0fe7bf1`。完整结果、日志和回执已读取，编译有既存警告，未请求 Reload；其他 HUD、对话和消息重建仍待整改，见 [原生 UI 审查](20261111-conversation-all-text.md)。

任务需求及报酬中已确认的未识别物品／报酬分支改为保留当次完整原文，由事务 `26f100e29851481bbf5853a3f226d09e` 正式发布；请求 `d0685600b90144a59eccd981a711813e`、批次 `7095e8cd02da449e9f15fcbc7e51f10a` 成功，旧件在 `回收/20261204-044742-26f100e29851481bbf5853a3f226d09e/`。该次正式与构建 Adapter SHA-256 均为 `a272ca22300348ba7272395077b12ff4a16d931fdca1472d618b2b315f180390`，词库未变；完整结果、日志和回执已读取，编译有既存警告，未请求 Reload。作用边界见 [任务答复记录](20261203-dialogue-branch-closure.md)。任务物品品质的记录类型、索引和词表另见 [品质表](20261204-quest-item-quality-tables.tsv) 及[原生命名条件](20261203-dialogue-village-actor.md)。

后续补齐任务物品 `spoiled {0}` 完整格式，统一队列请求 `1b1b291e687c4a02b5b366ff4176b5be`、批次 `b133b519beba476e8f5768bc72fdea5c` 成功，事务 `4d351df8ac514423b773ff0e1bcbb20f` 正式发布；此事务覆盖上段所列的 Adapter 和词库。该次正式与构建 Adapter SHA-256 均为 `fc53be7ec8a903a08e1271340669d330b328651d2d4248ebf188fd34791a5c63`，正式与生成词库均为 `c5c919ae0f13b0ac442455dcfd625de66217bda5aa42cfa400a374600bbe8daf`。旧件、来源边界和未解决的名称结构冲突见[原生命名条件](20261203-dialogue-village-actor.md)。

随后移除了 Mod 对关于窗口按钮左坐标的单独改写；正式 Adapter 事务、原生坐标影响和剩余 UI 问题见[按钮定位记录](20261110-about-button-position.md)。该次正式与构建 Adapter SHA-256 均为 `7f190090c40878aab4363d39b4f10c864a38da5bb49c53be81fa9603a0f8e746`，词库未变。

按 `549B40` 的原数量与类别分支，进一步补充两条刀具单件需求答复；请求 `ea132931cc2c4f20be07e65e9cb18357`、批次 `5cf5324de9614757835ec55cedae2e7d` 成功，事务 `570277a3223b40298b16571a37e04905` 正式发布。此后回查发现筛选条件不能保证所有名称适合“一把”，已将两句改为单件表达；请求 `28d85f39d4dc47fe82f30896c173ae92`、批次 `071cebfa8a944b02a452e296d155081e` 成功并通过事务 `87c031cb9cff4415b673e683051dbd90` 发布词库。该次正式与构建 Adapter SHA-256 均为 `5c601698e684aed47fe0f4197bae3edd1e656b297e39bde9c87d1ea48350f149`，正式与生成词库均为 `f5c7a257b8b32610ceda8d161b10cf31fa1b55186528d18229b62b9d8026a9de`。数量依据及保留的动态名称歧义见[村民任务记录](20261203-dialogue-village-actor.md)。

聊天标题等文字的当次绘制不再根据栅格宽度二次居中，改为使用原生已计算的坐标；请求 `f1977cb07c4d4519b6df3820d3daeb41`、批次 `ba7773eed3444e1791c708050c0f969d` 成功，事务 `8c991355004c424aac76dec1b318302c` 已正式发布。该次正式与构建 Adapter SHA-256 均为 `1c809769a3db0aedf90cfb8886a08f80a9563b3baf06446247bfb28e765306c2`；词库未变。随后 `4F9019` 入口不再额外测量或登记中心，请求 `5f161d80d78244ee88c74198bddf3b03`、批次 `a7d66ddce64d4c839945667161c5a327` 成功，事务 `20895a55d0a9451b859f3c89be7af775` 已发布；当前正式与构建 Adapter SHA-256 均为 `cc0444b7f566b8e595bd5681cdbba70e33fedb421044c55866f7a9e78a47a57e`。已确认的原生坐标依据、仍保留的组件信息及其他待整改项见[聊天标题审查](20261111-chat-ui-native.md)。

后续事务 `77dfdd595114447bb47c7329a3679d32` 将 `FLAIL` 的普通文本及技能两种类型同时保留，事务 `ab0dc6f76a854291b1f334992e3f8f03` 修订报酬比例完整句，事务 `ef0990df03e547dcba063df5a985460d` 修订教学技能句，事务 `f3462e7adafd4803a2adb56bba3c0065` 按原地形来源区分藏宝描述中的地形词，事务 `4a8bc9fd852547cd8519f73069935d27` 修正起身文本的数量限定，事务 `b673ef78f9aa45c1a78022c85a3ed3c5` 区分区域描述中的地形参数，事务 `9ac7eb5883e0484d9a2f4210b1bddda5` 修正历史边界句的方位重复，事务 `c254c648acad4ef085f82f83e4d00699` 与 `6ce918a347f743f6ad6779c042564c61` 修正饥饿和口渴的实时格式及词值，事务 `475bdcff58f04df0b2fb43efa16b3e36` 修正伤病名称的组合句式，事务 `abfdff76fe8045f7a3e9361fa413a72d` 修正雨雪中休息的两条实时及历史消息，事务 `90ca92f88fd34c0ca5d06b66410c401b` 统一伤口名称的左右侧词形，事务 `d3ff38da02d34cd389ee7a308778ecc2` 修正敷料动作；正式与生成消息词库 SHA-256 均为 `05cfa8e78813a27b2d4890f2d00c686e368f9b1d97f8222defb116ee095dc1fa`，该时点的正式与构建 Adapter 均为 `8cc742ce6b7e3d725b4a3f8e72f270033f2e9abb3e3fb38edb98d26b36e0152d`。这是文件发布状态，不是游戏运行时验收；未请求 Reload。

订单完成时间的当次原生参数绑定由事务 `f36ffd8bf30d46e089dfd8ae52a8031d` 发布；对应队列请求 `1a5cef5267e4483cbdd83e48d0f94d1c`、批次 `857d8c20a5fe4dfd99d23b52d93b6566` 成功，旧交付件保存在 `回收/20261204-041034-f36ffd8bf30d46e089dfd8ae52a8031d/`。当时正式与构建 Adapter SHA-256 均为 `4c5eda5a6bba2903aa015e1a2b35fde10eb6096d99c9a51213ecc18705bd42f0`；正式词库未变。该发布未请求 Reload，详情见 [对话身份边界](20261203-conversation-introduction-native.md)。

随后自我介绍当次参数绑定由事务 `11c4a057709d4207aa30d54dad6e8614` 发布；请求 `0b11a0e855d445c19338449bea17a3ba`、批次 `044ad8bd5511426a8ffc6475d27e26f9` 成功，旧交付件位于 `回收/20261204-041155-11c4a057709d4207aa30d54dad6e8614/`。当时正式与构建 Adapter SHA-256 均为 `c51a9b582e0af27d7c268848cbf4521638c0149f02cc80df077bef9773d4c358`，正式词库未变。完整结果、日志与发布回执已读取，未请求 Reload。

随后词库事务 `6101e2cea70144e695076949106e37a4` 修订同伴报酬评价的句首和句尾，并同步两条伤病对话词法；请求 `1e3fa318002e4b7092937d8d5f7164ad`、批次 `e2ecb486d88d49a389b2efd2cfce5a93` 成功，旧件位于 `回收/20261204-041614-6101e2cea70144e695076949106e37a4/`。当时正式与生成词库 SHA-256 均为 `c5a7a768768b0c9434584f8ab734791d5be8f8af1e0d1c725169630575b87801`，Adapter 未改；结果、完整日志及回执已读取，未请求 Reload。

交易拒绝句的翻译失败处理由事务 `b1ae172e90f44f1c81297e672d08db96` 发布；请求 `c565c0bd239342b88f5f5729ce29042b`、批次 `84aabbafb9d5438aa94bd11b81e8e521` 成功，旧件位于 `回收/20261204-041849-b1ae172e90f44f1c81297e672d08db96/`。当时正式与构建 Adapter SHA-256 均为 `95f50e31dcd4221fd6915ec602e950a83356d72495e972a495875fd42ddfcb33`，词库未改；结果、完整日志及回执已读取，未请求 Reload。

强盗任务 TALKLINE 7 的三句完整正文与静态地理解析由事务 `4431b3e54aca44b1b02562e9ba49c83f` 发布；请求 `bed06f283b5b4deaa7b34ba319ff3447`、批次 `05e6a64686654a43b119cd8fb0293cc7` 成功，旧件位于 `回收/20261204-042125-4431b3e54aca44b1b02562e9ba49c83f/`。当时正式与构建 Adapter SHA-256 均为 `03a6f29317f3ff9b9e1ee37cf7417d621671ee1bd49cc3a1264a18386d586421`，正式与生成词库均为 `a7c91fa13c48087bc752b2afadbf29f5b7a77ff8ce4dbe6bdd49811b4be02cd0`；结果、完整日志与回执已读取，未请求 Reload。实际记录与显示链见 [对话身份边界](20261203-conversation-introduction-native.md)。

TALKLINE 8 的人物姓名与静态称谓解析由事务 `544ee81bc72542538442c66e50afdd9f` 发布；请求 `52a62fccd95346a690085b6fc6e0a4d1`、批次 `4eb7b38877d24dddb20d1455b86b973e` 成功，旧件位于 `回收/20261204-042253-544ee81bc72542538442c66e50afdd9f/`。当时正式与构建 Adapter SHA-256 均为 `1139387117b4955f73f07481bbc26e80b93f0b61bb7e39d91aba93836a2067a2`，正式词库未变；结果、完整日志与回执已读取，未请求 Reload。

TALKLINE 0 与 5 的保存地区解析由事务 `9f06890eba2e49fd8bb708e9ef615015` 发布；请求 `aa06b987c77240feaf1d2e6a9475c84c`、批次 `db6408502b354afbb189c9734d4bdf4a` 成功，旧件位于 `回收/20261204-042357-9f06890eba2e49fd8bb708e9ef615015/`。当时正式与构建 Adapter SHA-256 均为 `332000d3a4e78d99a6b6d2051d691f37521eb2f4509308faaa596654c345d182`，正式与生成词库均为 `a7c91fa13c48087bc752b2afadbf29f5b7a77ff8ce4dbe6bdd49811b4be02cd0`；结果、完整日志与回执已读取，未请求 Reload。

TALKLINE 2 的完整三段叙述和时间词修订由事务 `7a2de8c536164c6c9d7ab5dc3e68610b` 发布；请求 `3c7c19d4f18a41ccb50b127b5bdf23c5`、批次 `252f6d65763c4d0ca43c8017b6e80ab5` 成功，旧件位于 `回收/20261204-042514-7a2de8c536164c6c9d7ab5dc3e68610b/`。当时正式与构建 Adapter SHA-256 均为 `8881bdbf69f98c1570591f9eaeef8567aa398a757e284d58ef7186f0787bb9ef`，正式与生成词库均为 `4e7c97d2cf90049f4e1b2c68117c024daf3d5f12bb1c12da90dcb726482b32b7`；结果、完整日志与回执已读取，未请求 Reload。

强盗任务 `54C146/54C1B7` 使用的答复“They haven't come into villages, and I doubt they ever will.”中的代词指强盗，事务 `39a4b5e835fc430987b0f92fc0462b4c` 将“她们”修为“他们”；请求 `5a2a27875b1a4b20ab91a9cc52b3eda8`、批次 `7c12194c9e0c49829150677f98f4894e` 成功，旧件位于 `回收/20261204-042849-39a4b5e835fc430987b0f92fc0462b4c/`。当时正式与生成词库 SHA-256 均为 `3c716ef2adf601f9001b6944275450e9530031ac4c450f726b78c73326706dc0`，Adapter 未改；完整结果、日志和发布回执已读取，未请求 Reload。

发起人记录的两条强盗活动地区及目击者身份答复使用静态来源的处理由事务 `46d1727a480e4973804bf73d0096af00` 发布；请求 `5e392e66c7744aff86b47200d660640a`、批次 `948ce74135bc4c38869be96cb935801b` 成功，旧件位于 `回收/20261204-042946-46d1727a480e4973804bf73d0096af00/`。当时正式与构建 Adapter SHA-256 均为 `a595be04256870f4ec5b3cfad2f07df9aeff70d1e4c8a1fc9c85a75e776e3f89`，词库未变；完整结果、日志和发布回执已读取，编译有既存警告，未请求 Reload。来源及适用边界见 [对话身份边界](20261203-conversation-introduction-native.md)。

两条森林少女与精灵任务答复按原选项上下文修订，由词库事务 `1b8d5c8202e34f6787d6641a6f46c4ae` 发布；请求 `73a120a0d7d142468b86806c98b13dbb`、批次 `d49342c3bf95484ca2a604e7cb8812df` 成功，旧件位于 `回收/20261204-043403-1b8d5c8202e34f6787d6641a6f46c4ae/`。当时正式与生成词库 SHA-256 均为 `e35619adbbc0de0300ee0432c8a15668fcb608e75586c37824721ae8e01454c8`，Adapter 未改；完整结果、日志和发布回执已读取，未请求 Reload。

已登记来源和正式词库仍不能证明任意自定义资源、旧任务中丢失的语义身份或每个间接调用都能唯一翻译。翻译不可用时按已授权行为使用当次原生显示输入。既有对话整段重建、消息面板快照与缓存重建不符合原生 UI 所有权要求；原生高清文字目标也尚未确认，具体文件、影响及静态证据见 [原生 UI 审查](20261111-conversation-all-text.md) 和 [交易界面及缓存复查](20261203-trade-suggestion-native.md)。这些问题不能因词库或模块已编译、发布而视为解决。

全部结论来自静态反编译、原生指令及资源对照；没有启动游戏、注入、模拟操作、运行产物或测试。

继续按 `54BA30` 的原族属表与各个完整句回查，强盗任务中的“people”和“men”分别使用原族属键对应的族人、男子词形，避免已经表示人的族属译名再次机械追加“人”；原人数、名字与任务分支不变。源码、静态依据及已发布结果见[强盗任务族属参数](20261203-dialogue-robber-culture.md)。

另已沿强盗任务的 `54BAE9 → 415F70` 读取实际随机分支及三个跳转表，按发起人族属逐项列出可选择的返回族属；见[强盗族属选择分支](20261204-robber-culture-selection.tsv)。这属于静态候选，不替代原生资格与地点条件。

进一步按对话 `i` 类型和正式词值静态整理 [物品词域同形候选](20261204-conversation-item-domain-collisions.tsv)：42 个区分大小写的拼写跨可接受词域有不同译值。候选不等于实际任务输出；来源歧义及其限制见 [村民任务记录](20261203-dialogue-village-actor.md)。

[冻伤名称候选](20261204-frost-injury-label-candidates.tsv) 补充了冷感造成的三档伤型与身体部位、原侧别、原出血追加的文字组合及治疗时的小写形式；它们是有限静态候选，实际状态和是否显示由游戏决定。

眼部伤情的原生左／右侧组合及其历史记录现使用“左眼／右眼”，无侧别的眼睛仍保留原词值；具体原调用和本次正式发布见 [伤情记录](20261203-message-history-time-injury.md)。此项不改变此前记录的界面生命周期和动态名称待整改状态。

除冻伤外，[伤口名称候选](20261204-wound-label-candidates.tsv) 按同一原生构词展开 18 个已初始化伤口名称与 24 个部位词、三种侧别及条件性出血后缀；可达性与疾病分支限制见[伤情记录](20261203-message-history-time-injury.md)。

任务需求答复的生成结果经过整条原生记录复制、`.QST` 写入和再次读取，现有记录观察器只传递任务标题来源，不传递该答复的物品来源；具体边界与旧记录不能恢复的字段见[村民任务记录](20261203-dialogue-village-actor.md)。同一轮审查还补充了文化、命令、伤情、防具、物品和数量页面的 Mod 重建入口，见[原生 UI 审查](20261111-conversation-all-text.md)。这两项仍需处理，不因已有词库或正式产物而视为完成；本次只读反汇编及源码，没有运行游戏或测试。

按源码调用图与 DLL 导出表，已退役 renderer 中没有调用者的旧组件重绘链及其专用钩子；独立的地图原生工厂和普通 HUD 构造仍保留。具体范围、发布回执及仍存在的对话／消息页面重建问题见 [原生 UI 审查](20261111-conversation-all-text.md)。

随后退役该旧链所独占的目标资源入口，并通过请求 `f1e6818b6d0e48e199af4759743aa4cd`、批次 `5a91bb1fa9ba4c5ea410dec27155cf05` 和事务 `f5daf942ba574a1f8e0a6c8c9f2d0c3c` 编译及正式发布；仍在使用的目标替换、页面重建及高清目标待确认问题没有因此消失，详见上述审查。

实时冻伤消息现按原生程度、身体部位实参重排中文，与历史记录语序一致；17 个玩家身体部位的三档候选已更新。修改和发布回执见 [冷感身体部位来源](20261203-cold-bodypart-copy.md)。

冷感计算结束后调用的原生 HUD 更新，其九档营养与七档精力状态、条件及中文列于 [后续状态分支](20261204-cold-followup-hud-branches.tsv)；相邻营养档位的译名已区分并正式发布，具体来源与回执见上述冷感记录。

对话标题的原生族属／职业称谓进一步修订了岛民、流浪者和林地居民三种族属的中文组合，并同步相关材料词域；原 `wandering` 分支仍与族属区分。16 类称谓来源、候选表与发布回执见 [聊天标题来源](20261111-chat-ui-native.md)。
