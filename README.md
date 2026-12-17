# 政策卡掉卡修复（兼容版）

[English](README.en.md)

《文明 VI：风云变幻》模组：修复原版的掉产出 bug：回合开始时只要有政策卡过期，或者因为完成奇观等获得政策槽，这一回合所有政策卡的加成产出就全部吃不到。基于 [Civ6DllLoader](https://github.com/sociometry/Civ6DllLoader) 的 GameCore 插件，加载器已随附。

版本 1.2.0。创意工坊：<https://steamcommunity.com/sharedfiles/filedetails/?id=3857527645>

## 效果

原版里，回合开始的结算中如果有政策卡要从槽里移除（比如刚完成的市政淘汰了它），它会在城市产出、单位结算之前就被拿掉，导致这一回合所有政策卡的加成产出完全吃不到（bug），对尾盘影响很大。

装了本模组后：

- 回合开始时要移除的政策卡，**不论原因**（完成市政或科技使其过期、进入或离开黑暗 / 黄金时代、超出卡的可用时代，或上一回合中途就已过期），都照常作用于本回合城市和单位的结算；结算完成之后、玩家和 AI 开始行动之前，再一起移除。
- 1.2.0 起：回合开始的结算中，如果因为完成奇观、建筑，或文明、领袖等特殊能力获得政策槽、去掉政策槽或改变槽的类型，原版会把槽里的卡全部拿出槽，同样导致这一回合掉产出。装了本模组后，这类槽位变化也等结算完成、玩家和 AI 开始行动之前才生效，结果和原版一致（新的槽位布局、卡已拿出槽、原版的换卡方式照常可用），只是这一回合的产出算上了原来的卡。绝大多数场合已覆盖。你自己回合中途加槽、换卡、政府广场类建筑被毁、世界议会禁卡都照原版处理。
- 进入你的回合时，过期的卡已经不在槽里，和原版一样可以免费换卡。
- 哪些卡被哪个市政或科技淘汰、免费换卡规则、政策卡数据、AI 选卡逻辑都不变；AI 和玩家走同一套规则。

开局设置（高级选项）：

| 选项 | 默认 | 作用 |
|---|---|---|
| 立即移除过期政策 | 关 | 回合中途完成市政或科技（鼓舞、尤里卡，或由效果、脚本直接给予）时，被它淘汰的卡立即移除。关闭时与原版相同：卡留到你下一回合开始，再按上面的规则在回合开始的结算之后移除。 |

## 安装

1. 二选一：
   - 在创意工坊订阅（链接见本页开头）；
   - 或从 [Releases](https://github.com/bingyang1132/civ6-policy-expiry-fix/releases) 下载 `PolicyExpiry-1.2.0.zip`，把里面的 `PolicyExpiry` 文件夹解压到游戏的 Mods 文件夹（`文档\My Games\Sid Meier's Civilization VI\Mods\`）。
2. 在游戏的“额外内容”里启用 “政策卡掉卡修复（兼容版）”。
3. 开一局（新游戏或读档都行）。第一次会自动装好加载器 Civ6DllLoader 并提示重启游戏，重启一次即可，以后加载器会自动更新。主菜单右上角齿轮面板里的“启用游戏核心插件”要勾上。
4. 已经装过加载器的（主菜单右上角有齿轮按钮）：启用后完全退出游戏，再重新启动。

## 兼容性和注意事项

- 需要“风云变幻”。只支持当前游戏版本；游戏更新后，插件发现版本不对会自动不生效、写一行日志，游戏按原版运行。
- 可与“和而不同”（HD）一起使用；可与 [文明6性能优化](https://steamcommunity.com/sharedfiles/filedetails/?id=3856548311) 和 [文明6性能优化-可选插件](https://steamcommunity.com/sharedfiles/filedetails/?id=3856548507) 同时启用，也可与 [城市范围扩展（兼容版）](https://github.com/bingyang1132/civ6-expanded-city-range) 同时启用。
- **不要与同功能的其他模组同时启用**（例如创意工坊的 [Policy Obsolescence Tweaks](https://steamcommunity.com/sharedfiles/filedetails/?id=3673097433)）。如果同功能的另一个插件已经先生效，本插件不生效，并在日志里写明可能和另一个同功能模组同时启用了。
- **与不基于 Civ6DllLoader 的 DLL 模组（整体替换游戏核心的模组）不保证兼容；基于 Civ6DllLoader 的 DLL 模组原则上都兼容。遇到 bug 时，请优先检查是否启用了不基于 Civ6DllLoader 的 DLL 模组。**
- 多人游戏：本模组改变移除政策卡的时机，所有玩家需启用相同的模组。多人游戏没有测试过。
- 存档：本模组不往存档里写任何东西，开着模组存的档关掉模组也能读，反之亦然。
- 实机测试（2026-12-16）：单独启用、与文明6性能优化的插件同时启用，功能均正常，加载器日志里没有冲突或拒载。1.2.0 新增的加槽不掉产出还没有实机测试，欢迎反馈。

日志：游戏用户文件夹（文档下的文明6文件夹）里的 `Logs\Civ6DllLoader_Loader.log`。正常时有 `[PolicyExpiry] version 1.2.0 loading` 和 `[PolicyExpiry] active: …` 两行；出问题时，日志里会写明原因。

## 致谢

感谢 PhantomJ_M 对模组社区的贡献。PhantomJ_M 的 [Policy Obsolescence Tweaks](https://steamcommunity.com/sharedfiles/filedetails/?id=3673097433) 和新的 Civ6DllLoader 框架不兼容。本模组是完全独立的实现，目的是兼容 Civ6DllLoader，让大家可以同时启用性能优化和这个功能。独立实现的说明见 [CLEANROOM.md](CLEANROOM.md)，功能需求见 [REQUIREMENTS.md](REQUIREMENTS.md)。

Civ6DllLoader 的薄壳和加载器本体经加载器作者同意随附（原样未改，见 [THIRD_PARTY_Civ6DllLoader.txt](THIRD_PARTY_Civ6DllLoader.txt)）：<https://github.com/sociometry/Civ6DllLoader>。

感谢 Claude 的帮助。

## 从源码构建

需要：Visual Studio 2022 或 Build Tools（C++ x64）、Python 3（不用装额外的包）、[Civ6DllLoader 1.5.5](https://github.com/sociometry/Civ6DllLoader/releases) 的发布包（解压即可；`SDK\HookAPI.h` 不随本仓库分发，sha256 `e1c74f2e8800b07c107e499a3d6ce1c6ed8f7fd94d319995619b354b016ae8f5`）。

```
build.cmd <解压目录>\SDK
```

`build.cmd` 核对加载器文件的 sha256，检查模组 id 与加载器接入的 SQL 一致，编译插件，组装 `out\Mods\PolicyExpiry\`（复制到游戏的 Mods 文件夹即可）。本仓库不含测试。

## 目录

| 路径 | 内容 |
|---|---|
| `PolicyExpiry/src/` | 插件源码和版本资源 |
| `PolicyExpiry/mod/` | 模组文件夹模板：modinfo、开局设置、中英文文字、加载器接入用的 `Config/PolicyExpiry_LoaderShell.sql` |
| `common/` | 和姊妹模组共用的代码：日志、版本核对、读取开局设置 |
| `scripts/check_mod_ids.py` | 构建时检查模组 id |
| `REQUIREMENTS.md` | 功能需求 |
| `CLEANROOM.md` | 独立实现说明 |

## 许可

本模组与 Firaxis Games、2K 没有关联，也未经其认可；仓库和发布包里不含任何游戏文件。

MIT（[LICENSE](LICENSE)）。不包括随附的两个 Civ6DllLoader 文件，见 [THIRD_PARTY_Civ6DllLoader.txt](THIRD_PARTY_Civ6DllLoader.txt)。

源码对应实现仓库的提交 `7b9f9c1`（2026-12-16）。
