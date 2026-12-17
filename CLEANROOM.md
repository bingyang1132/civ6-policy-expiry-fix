# 独立实现说明 / Independent implementation

[中文](#中文) | [English](#english)

## 中文

本模组（政策卡掉卡修复（兼容版））和姊妹模组 [城市范围扩展（兼容版）](https://github.com/bingyang1132/civ6-expanded-city-range) 都是完全独立的实现。

- **实现**：由 AI 代理（Claude）在隔离环境中端到端完成。这个环境无法接触任何参考资料：没有其他模组，也没有同类功能的其他实现。它唯一的需求依据是功能需求说明 [REQUIREMENTS.md](REQUIREMENTS.md)。
- **需求**：由作者一方编写。作者一方见过同类功能的早期实现，所以只写描述玩家可见行为的需求，不参与实现。
- **访问限制**：由工具强制执行，每一次工具调用都有记录。
- **可核验**：全过程的完整记录已归档，经得起检验。需要核验的话，请在本仓库开 issue 联系作者。

本仓库的源码对应实现仓库的提交 `7b9f9c1`（2026-12-16）。

## English

This mod (Policy Card Expiry Fix (Compatible)) and its sister mod [Expanded City Range (Compatible)](https://github.com/bingyang1132/civ6-expanded-city-range) are completely independent implementations.

- **Implementation**: done end to end by an AI agent (Claude) in an isolated environment with no access to any reference material: no other mods and no other implementations of the same features. Its only source of requirements was the functional requirements description [REQUIREMENTS.md](REQUIREMENTS.md) (Chinese).
- **Requirements**: written by the author's side, which had seen earlier implementations of the same features and therefore wrote requirements describing only player-visible behaviour and did not take part in the implementation.
- **Access limits**: enforced by tooling; every tool call was logged.
- **Verifiable**: the full trace of the process is archived and available for verification. To ask for it, open an issue in this repository.

The source in this repository corresponds to commit `7b9f9c1` (2026-12-16) of the implementation repository.
