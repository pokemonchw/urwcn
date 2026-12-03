# 动物声音全部原生选择分支

`urw_sounds.txt` 的 `SOUND_NORMAL`、`SOUND_THREATEN`、`SOUND_HUNGRY`、`SOUND_DISAGREEMENT`、`SOUND_AGREEMENT` 分别包含看见动物和只听见声音的原分支；引用地址见 `settlement-caller-string-refs.tsv`。`4F65E8..4F665D` 在记录前处理原 `{sound}` 声音标签，历史正文为标签之后的完整句。原 `SND_PRES` 词值已登记，新增 `SND_CONT` 与 `SND_NOUN` 的全部 56 个不同原值、各 selector 与译文，清单见 `20261203-history-animal-sound-values.tsv`；原方向使用 `IN_DIR` 的完整九个原值。按原资源分别组合角色、目标、声音、方位及饥饿／同意／不同意语义。

没有重新判断动物行为或触发声音，也没有改变原记录及界面生命周期。旧日志中专名与原角色身份歧义、既有原生 UI 所有权和高清目标待确认事项分别见 `20261111-message-history-missing-text.md` 与 `20261111-conversation-all-text.md`。未启动游戏、运行测试、编写测试或断言。

统一队列请求 `773cd11d7ee04aec96f49bc9e49f7f54`、批次 `fa06efe9bdbf4115942b11b94c1ad3a4` 成功，已读取结果和完整日志。正式发布事务 `4fa897f631464708bfe79096bf1f1bb9`，旧文件归档于 `回收/20261203-174434-4fa897f631464708bfe79096bf1f1bb9/`。正式 adapter 与构建件 SHA-256 均为 `ad6ccb1b6cf9695c95b09495589b834f6eb83aea9f95e3838716d2b839d30baf`，正式词库与生成词库均为 `6af8216938b1a4e8cd367ae7211aa4271bfc87440a4cb4e996a2b836c4fa3c04`。编译有既存警告，未请求运行中重载。
