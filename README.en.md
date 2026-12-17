# Policy Card Expiry Fix (Compatible)

[中文](README.md)

A Civilization VI: Gathering Storm mod: fixes a base-game bug that costs you output: whenever a policy card becomes obsolete at the start of your turn, or you gain a policy slot then (for example by completing a wonder), you get none of the yield bonuses from any of your policy cards for that turn. A GameCore plugin for [Civ6DllLoader](https://github.com/sociometry/Civ6DllLoader); the loader is included.

Version 1.2.0. Steam Workshop: <https://steamcommunity.com/sharedfiles/filedetails/?id=3857527645>

## What it does

In the base game, when the turn-start processing takes a policy card out of its slot (for example because a civic just completed makes it obsolete), the card is removed before city yields and unit processing are computed, and for that turn you get none of the yield bonuses from any of your policy cards (a bug). This hurts a lot in the late game.

With this mod:

- Policy cards that the start of your turn takes out of their slots, **for any reason** (a civic or technology made them obsolete, a Dark or Golden Age began or ended, the card's last era has passed, or the card already became obsolete during the previous turn), still apply to that turn's city and unit processing. They are all removed after that processing, before the players and the AI act.
- Since 1.2.0: when turn-start processing gives you a policy slot, removes one or changes a slot's type (for example a wonder or building completed, or a civilization or leader ability), the base game takes all your cards out of their slots, which also loses that turn's output. With this mod such slot changes also wait until processing is done, before the players and the AI act. The result is the same as in the base game (new slot layout, cards out of their slots, the base game's ways to change policies still available); only that turn's output still counts your previous cards. This covers the vast majority of cases. Slots gained in the middle of your own turn, policy changes, a destroyed Government Plaza building and World Congress bans work as in the base game.
- When your turn begins, the obsolete cards are gone from the slots and you can change policies for free, as in the base game.
- Which cards become obsolete through which civic or technology, the free policy change rules, policy data and AI policy choices are unchanged; the AI follows the same rules as human players.

Game setup option (advanced options):

| Option | Default | Effect |
|---|---|---|
| Remove Obsolete Policies Immediately | Off | When a civic or technology is completed in the middle of a turn (inspiration, eureka, or granted by an effect or script), the cards it makes obsolete are removed at once. Off: as in the base game, the cards stay until the start of your next turn and are then removed after the turn-start processing as described above. |

## Install

1. Either:
   - subscribe on the Steam Workshop (link at the top of this page),
   - or download `PolicyExpiry-1.2.0.zip` from [Releases](https://github.com/bingyang1132/civ6-policy-expiry-fix/releases) and extract the `PolicyExpiry` folder into the game's Mods folder (`Documents\My Games\Sid Meier's Civilization VI\Mods\`).
2. Enable "Policy Card Expiry Fix (Compatible)" in Additional Content.
3. Start a game (new or loaded). The first time, the Civ6DllLoader loader installs itself and asks you to restart the game; restart once, and the loader updates itself from then on. In the gear panel at the top right of the main menu, "enable GameCore plugins" must be ticked.
4. Loader already installed (gear button at the top right of the main menu)? Quit the game completely after enabling the mod and start it again.

## Compatibility and notes

- Requires Gathering Storm. Current game version only; after a game update the plugin notices the mismatch, stays inactive and writes a log line, and the game runs as in the base game.
- Works with Harmony in Diversity (HD); can be enabled together with [Civ6 Performance](https://steamcommunity.com/sharedfiles/filedetails/?id=3856548311) and [Civ6 Performance - Optional Plugins](https://steamcommunity.com/sharedfiles/filedetails/?id=3856548507), and with [Expanded City Range (Compatible)](https://github.com/bingyang1132/civ6-expanded-city-range).
- **Do not enable it together with other mods that do the same thing** (for example [Policy Obsolescence Tweaks](https://steamcommunity.com/sharedfiles/filedetails/?id=3673097433) on the Workshop). If another plugin with the same function is already active, this plugin stays inactive and says in its log that another mod with the same function is probably enabled.
- **Not guaranteed to be compatible with DLL mods that do not use Civ6DllLoader (mods that replace the whole GameCore); DLL mods that use Civ6DllLoader are compatible in principle. If you run into a bug, first check whether a DLL mod that does not use Civ6DllLoader is enabled.**
- Multiplayer: the mod changes when policy cards are removed, so all players need the same mods. Multiplayer is untested.
- Saves: the mod writes nothing into saves; a save made with the mod loads without it and vice versa.
- In-game test (2026-12-16): alone and together with the Civ6 Performance plugins, everything worked; the loader log showed no conflict or rejection. The no-output-loss handling of slot changes added in 1.2.0 has not been tested in game yet; feedback is welcome.

Log: `Logs\Civ6DllLoader_Loader.log` in the game's user folder (the Civilization VI folder under Documents). When it works it has the lines `[PolicyExpiry] version 1.2.0 loading` and `[PolicyExpiry] active: …`; when something is wrong, the log says why.

## Thanks

Thanks to PhantomJ_M for their contributions to the mod community. PhantomJ_M's [Policy Obsolescence Tweaks](https://steamcommunity.com/sharedfiles/filedetails/?id=3673097433) is not compatible with the new Civ6DllLoader framework. This mod is a completely independent implementation whose purpose is compatibility with Civ6DllLoader, so that players can use the performance optimizations and this feature together. About the independent implementation: [CLEANROOM.md](CLEANROOM.md); functional requirements: [REQUIREMENTS.md](REQUIREMENTS.md).

Civ6DllLoader's shell and runtime are included with the loader author's permission (unchanged, see [THIRD_PARTY_Civ6DllLoader.txt](THIRD_PARTY_Civ6DllLoader.txt)): <https://github.com/sociometry/Civ6DllLoader>.

Thanks to Claude for its help.

## Building from source

Needs: Visual Studio 2022 or Build Tools (C++ x64), Python 3 (no extra packages), and the [Civ6DllLoader 1.5.5](https://github.com/sociometry/Civ6DllLoader/releases) release (extracted; `SDK\HookAPI.h` is not distributed with this repository, sha256 `e1c74f2e8800b07c107e499a3d6ce1c6ed8f7fd94d319995619b354b016ae8f5`).

```
build.cmd <extracted release>\SDK
```

`build.cmd` checks the sha256 of the loader files, checks that the mod id matches the loader SQL, builds the plugin and assembles `out\Mods\PolicyExpiry\` (copy it into the game's Mods folder). This repository contains no tests.

## Layout

| Path | Content |
|---|---|
| `PolicyExpiry/src/` | plugin source and version resource |
| `PolicyExpiry/mod/` | mod folder template: modinfo, setup option, Chinese and English text, `Config/PolicyExpiry_LoaderShell.sql` for the loader |
| `common/` | code shared with the sister mod: logging, version check, reading setup options |
| `scripts/check_mod_ids.py` | build-time mod id check |
| `REQUIREMENTS.md` | functional requirements (Chinese) |
| `CLEANROOM.md` | about the independent implementation |

## License

Not affiliated with or endorsed by Firaxis Games or 2K. No game files are included in this repository or the release packages.

MIT ([LICENSE](LICENSE)). The two bundled Civ6DllLoader files are not covered; see [THIRD_PARTY_Civ6DllLoader.txt](THIRD_PARTY_Civ6DllLoader.txt).

The source corresponds to commit `7b9f9c1` (2026-12-16) of the implementation repository.
