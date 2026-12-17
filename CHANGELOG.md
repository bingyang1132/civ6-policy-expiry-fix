# 更新日志 / Changelog

## 1.1.0（2026-12-16）

- 第一个公开版本。回合开始时要移除的政策卡（不论原因）仍作用于本回合城市和单位的结算，在玩家和 AI 行动之前一起移除；开局设置“立即移除过期政策”（默认关）：回合中途完成市政或科技时立即移除被淘汰的卡。
- 自带 Civ6DllLoader 1.5.5 的薄壳和加载器本体（原样未改，经加载器作者同意随附），第一次开局自动安装加载器。
- 2026-12-16 实机测试通过：单独启用、与文明6性能优化的插件同时启用。
- 源码对应实现仓库的提交 `a87ca19`；独立实现的说明见 [CLEANROOM.md](CLEANROOM.md)。（1.0.0 是开发中的版本，没有发布。）

---

- First public release. Policy cards that the start of a turn takes out of their slots, for any reason, still apply to that turn's city and unit processing and are removed before the players and the AI act; setup option "Remove Obsolete Policies Immediately" (off by default) removes the cards made obsolete by a civic or technology completed in the middle of a turn at once.
- Includes the shell and runtime of Civ6DllLoader 1.5.5 (unchanged, with the loader author's permission); the loader installs itself in the first game.
- In-game test passed on 2026-12-16: alone and together with the Civ6 Performance plugins.
- The source corresponds to commit `a87ca19` of the implementation repository; about the independent implementation: [CLEANROOM.md](CLEANROOM.md). (1.0.0 was a development version and was never released.)
