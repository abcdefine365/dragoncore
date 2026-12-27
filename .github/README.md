# DragonCore WotLK

DragonCore builds on AzerothCore and Playerbots for **Wrath of the Lich King 3.3.5a**.
Version **0.2.0** brings bots to the outdoor battle for Wintergrasp alongside six battlegrounds.

[Get DragonCore 0.2.0](#build-dragoncore) · [Configure Wintergrasp][dc-wg] · [Set up a bot match][dc-queue]

## New in 0.2.0

**Wintergrasp** recruits up to **40 eligible random bots per faction by default**. Attackers capture
workshops, build siege engines, escort the column and defend the southern towers. Defenders man
cannons, raid the towers and fall back toward the relic when the gates break.

With random bot autologin and Wintergrasp enabled, older configs without the new settings use the
same defaults. The module keeps a reserve of 20 places per side for players joining during the battle.
Set `Playerbots.WintergraspBotsPerTeam = 0` in `modules/playerbots.conf` to stop recruitment.
See the [configuration and upgrade guide][dc-wg] for limits and examples.

- **Isle of Conquest** registers riders on the moving gunship before the boarding teleport.
- **Battlegrounds** gain refreshment tables and soulwells during preparation. Bots delay departure
  while a connected player views the final scoreboard so both rosters remain visible.
- **Dungeon Finder** allows immediate requeue after declining a proposal or letting it expire.
  Existing run cooldowns and deserter penalties still apply.

## What changes in a match

| Battleground | What the bots do |
| --- | --- |
| **Alterac Valley** | Guard towers, capture mines and regroup with tanks and healers before pulling a general. |
| **Isle of Conquest** | Pick a gate together, escort siege vehicles and push toward the commander after a breach. |
| **Strand of the Ancients** | Ride ashore and escort demolishers. On defense, send reserves to the final gate. |
| **Warsong Gulch** | Split the team between escorting the carrier, recovering the flag and defending home base. |
| **Arathi Basin** | Reinforce simultaneous assaults while a guard stays at the banner until relief arrives. |
| **Eye of the Storm** | Weigh flag points against tower income and escort the carrier while reclaiming a tower. |

The [bot module][dc-tag-bots] handles tactics. The core fixes [gunship cannon impacts][dc-guns] on Isle of Conquest.
A gunship can move out of range while a shell is still in flight. For both factions, the server now checks
range and line of sight from the cannon's position at launch.

## What we tested

The Wintergrasp trials used normal recruitment and unscripted objectives on one accelerated world.
In three Horde attacks with 40, 80 and 120 players per side, 16 of 19, 14 of 18 and 20 of 22 siege
engines reached ram range. The 120-player stress test used a private build without the seat reserve.
The Alliance won all six final trials, including two as attacker. Faction balance remains an open question.

For **0.1.0**, we ran 26 accelerated matches across all six battlegrounds using normal queues and no scripted objectives.
All 26 started with full teams and recorded one final result each.

- **Strand** — All 15 attackers reached the beach in each of 12 rounds.
- **Isle** — Both factions dealt gate damage from gunships. Gunners repaired and remanned four cannons.
- **Warsong** — Teammates immediately replaced 17 of 20 lost escorts.

The 0.1.0 tests paired [core 6b4d753][dc-tested-core] with [module 74cba7e][dc-tested-bots].

## Build DragonCore

Use both `v0.2.0` tags to reproduce **DragonCore 0.2.0**. To follow ongoing updates, choose the two
branches from the same row. Keep stable and development builds in separate directories.

| Version | Server | Bot module |
| --- | --- | --- |
| 0.2.0 | [v0.2.0][dc-tag-core] | [v0.2.0][dc-tag-bots] |
| Stable | [Playerbot][dc-release-core] | [master][dc-release-bots] |
| Development | [dragon-dev][dc-core] | [dragon-dev][dc-bots] |

```sh
git clone -b v0.2.0 https://github.com/abcdefine365/dragoncore.git
cd dragoncore
git clone -b v0.2.0 https://github.com/abcdefine365/mod-playerbots.git modules/mod-playerbots
```

Install the [platform prerequisites][dc-install] and configure CMake with both repositories in place.
The [paired build][ci] records the exact revisions it compiles.

## Upstream projects

DragonCore takes updates from the Playerbots team's [stable core][dc-base-core] and [stable module][dc-base-bots].
Our former `test-staging` branches are frozen. Use the DragonCore commands above for this fork.
The build badges and installation instructions in the original README refer to upstream.

[dc-tag-core]: https://github.com/abcdefine365/dragoncore/tree/v0.2.0
[dc-tag-bots]: https://github.com/abcdefine365/mod-playerbots/tree/v0.2.0
[dc-wg]: https://github.com/abcdefine365/mod-playerbots/blob/v0.2.0/README.md#wintergrasp
[dc-core]: https://github.com/abcdefine365/dragoncore/tree/dragon-dev
[dc-bots]: https://github.com/abcdefine365/mod-playerbots/tree/dragon-dev
[dc-release-core]: https://github.com/abcdefine365/dragoncore/tree/Playerbot
[dc-release-bots]: https://github.com/abcdefine365/mod-playerbots/tree/master
[dc-base-core]: https://github.com/mod-playerbots/azerothcore-wotlk/tree/Playerbot
[dc-base-bots]: https://github.com/mod-playerbots/mod-playerbots/tree/master
[dc-install]: https://github.com/mod-playerbots/mod-playerbots/wiki/Installation-Guide
[ci]: https://github.com/abcdefine365/dragoncore/actions/workflows/core-build-playerbots.yml
[dc-queue]: https://github.com/abcdefine365/mod-playerbots/blob/v0.2.0/README.md#try-strand-of-the-ancients
[dc-guns]: https://github.com/abcdefine365/dragoncore/blob/v0.2.0/src/server/game/Spells/IsleGunship.h
[dc-tested-core]: https://github.com/abcdefine365/dragoncore/commit/6b4d753e2344b82aec5c00bf1988f628ac1a138b
[dc-tested-bots]: https://github.com/abcdefine365/mod-playerbots/commit/74cba7e45e6939c8fa3e2c2042002f932a03e2b5

<details>
<summary>Original AzerothCore README, credits and upstream links</summary>

---

# ![logo](https://raw.githubusercontent.com/azerothcore/azerothcore.github.io/master/images/logo-github.png) AzerothCore

[![Contributor Covenant](https://img.shields.io/badge/Contributor%20Covenant-2.1-4baaaa.svg)](CODE_OF_CONDUCT.md)
[![CodeFactor](https://www.codefactor.io/repository/github/azerothcore/azerothcore-wotlk/badge)](https://www.codefactor.io/repository/github/azerothcore/azerothcore-wotlk)
[![Discord](https://img.shields.io/discord/217589275766685707?logo=discord&logoColor=white)](https://discord.gg/gkt4y2x "Our community hub on Discord")

## Build Status

[![nopch-build](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/core-build-nopch.yml/badge.svg?branch=master)](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/core-build-nopch.yml?query=branch%3Amaster)
[![pch-build](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/core-build-pch.yml/badge.svg?branch=master)](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/core-build-pch.yml?query=branch%3Amaster)
[![core-modules-build](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/core_modules_build.yml/badge.svg?branch=master)](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/core_modules_build.yml?query=branch%3Amaster)
[![windows-build](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/windows_build.yml/badge.svg?branch=master)](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/windows_build.yml?query=branch%3Amaster)
[![macos-build](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/macos_build.yml/badge.svg?branch=master)](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/macos_build.yml?query=branch%3Amaster)
[![docker-build](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/docker_build.yml/badge.svg?branch=master)](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/docker_build.yml?query=branch%3Amaster)
[![tools-build](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/tools_build.yml/badge.svg?branch=master)](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/tools_build.yml?query=branch%3Amaster)
[![dashboard-ci](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/dashboard-ci.yml/badge.svg?branch=master)](https://github.com/azerothcore/azerothcore-wotlk/actions/workflows/dashboard-ci.yml?query=branch%3Amaster)

## Introduction

AzerothCore is an open-source game server application and framework designed for hosting massively multiplayer online role-playing games (MMORPGs). It is based on the popular MMORPG World of Warcraft (WoW) and seeks to recreate the gameplay experience of the original game from patch 3.3.5a.

The original code is based on MaNGOS, TrinityCore, and SunwellCore and has since then had extensive development to improve stability, in-game mechanics, and modularity to the game. AC has also grown into a community-driven project with a significant number of contributors and developers. It is written in C++ and provides a solid foundation for creating private servers that mimic the mechanics and behavior of the official WoW servers.

## Philosophy

Our main goal is to create a playable game server, offering a fully working in-game experience.

Here are the main points we focus on:

* Stability
  * We make sure all changes pass the CIs before being merged into the master branch.

* Blizzlike content
  * We strive to make all in-game content to be blizzlike. Therefore we have a high standard for fixes being made.

* Customization
  * It is easy to customize your experience using [modules](#modules).

* Community driven
  * AzerothCore has an active community of developers, contributors, and users who collaborate, share knowledge, and provide support through forums, Discord channels, and other communication platforms. 

### Modules

AzerothCore is designed to be highly modular, allowing developers to extend and customize the game to suit their preferences or create unique gameplay experiences. This flexibility enables the addition of custom features, content, and modifications.

We have a lot of modules already made by the community, many of which can be found in the [Module Catalogue](https://www.azerothcore.org/catalogue.html#/).

## Installation

Detailed installation instructions are available [here](http://www.azerothcore.org/wiki/installation).

## Contributing

AzerothCore can also serve as a learning resource for aspiring developers who want to understand how WoW servers work, how MMORPGs are structured, how game server emulators are created, or to improve their C++ and SQL knowledge.

If you want to contribute to the project, you will find a lot of resources that will guide you in our [wiki](https://www.azerothcore.org/wiki/contribute).

We also recommend you read our [Contributor Covenant Code of Conduct](https://github.com/azerothcore/azerothcore-wotlk/blob/master/.github/CODE_OF_CONDUCT.md).

Feel free to join our [Discord server](https://discord.gg/gkt4y2x).

🤖 If you use any AI agent to work on AzerothCore, please read our [AI Agentic Engineering guidelines](https://www.azerothcore.org/wiki/agentic-engineering).
Agent instructions for this repo live in [AGENTS.md](../AGENTS.md), with task-scoped guides in [.agents/docs/](../.agents/docs/); [.agents/README.md](../.agents/README.md) explains how to hook up your agent.

Click on the "⭐ Star" button to help us gain more visibility on GitHub!

## Authors & Contributors

The project was born in 2016 based on SunwellCore. Unfortunately, SunwellCore was published without any git history, so on git there are no credits for all the contributors before 2016.

You can check the [authors](https://github.com/azerothcore/azerothcore-wotlk/blob/master/AUTHORS) file for more details.

## Important Links

- [Doxygen documentation](https://www.azerothcore.org/pages/doxygen/index.html)
- [Website](http://www.azerothcore.org/)
- [AzerothCore catalogue](http://www.azerothcore.org/catalogue.html  "Modules, tools, and other stuff for AzerothCore") (modules, tools, etc...)
- [Our Discord server](https://discord.gg/gkt4y2x)
- [Our wiki](http://www.azerothcore.org/wiki "Easy to use and developed by AzerothCore founder")
- [Our forum](https://github.com/azerothcore/azerothcore-wotlk/discussions/)
- [Our Facebook page](https://www.facebook.com/AzerothCore/)
- [Our LinkedIn page](https://www.linkedin.com/company/azerothcore/)

## License

- The new AzerothCore source components are released under the [GNU AGPL v3](https://www.gnu.org/licenses/agpl-3.0.en.html)
- The old sources based on MaNGOS/TrinityCore are released under the [GNU GPL v2](https://www.gnu.org/licenses/old-licenses/gpl-2.0.en.html)

It's important to note that AzerothCore is not an official Blizzard Entertainment product, and it is not affiliated with or endorsed by World of Warcraft or Blizzard Entertainment. AzerothCore does not in any case sponsor nor support illegal public servers. If you use this project to run an illegal public server and not for testing and learning it is your own personal choice.

## Special thanks

[JetBrains](https://www.jetbrains.com/?from=AzerothCore) is providing free [open-source licenses](https://www.jetbrains.com/community/opensource/) to the AzerothCore developers.

[![JetBrains logo.](https://resources.jetbrains.com/storage/products/company/brand/logos/jetbrains.svg)](https://jb.gg/OpenSourceSupport)

</details>
