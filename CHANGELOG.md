# 更新日志 / Changelog

## 1.2.0（2026-12-16）

- 回合开始的结算中，因为完成奇观、建筑，或文明、领袖等特殊能力获得政策槽、去掉政策槽或改变槽的类型时，原版会把槽里的卡全部拿出槽，导致这一回合掉产出。现在这类槽位变化也推迟到结算完成、玩家和 AI 开始行动之前才生效，结果与原版一致，只是这一回合的产出算上了原来的卡。绝大多数场合已覆盖；回合中途的槽位变化照原版处理。
- 行动阶段（AI 开始行动之后）发生的政策卡过期，改为照原版立即移除（1.1.0 推迟到回合激活结束）。
- 加槽不掉产出这一部分发布时还没有实机测试，欢迎反馈。
- 源码对应实现仓库的提交 `7b9f9c1`。

---

- During turn-start processing, when a wonder or building is completed, or a civilization or leader ability gives, removes or retypes a policy slot, the base game takes all cards out of their slots and that turn's output is lost. Such slot changes now also wait until processing is done, before the players and the AI act; the result matches the base game, only that turn's output still counts the previous cards. This covers the vast majority of cases; slot changes in the middle of a turn work as in the base game.
- Policy cards that become obsolete during the action phase (after the AI starts acting) are now removed at once, as in the base game (1.1.0 held them until the end of turn activation).
- The slot-change part has not been tested in game at release; feedback is welcome.
- The source corresponds to commit `7b9f9c1` of the implementation repository.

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
