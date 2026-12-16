# Echoes of Eldoria

**A graphical C++ story game built on seven hand-written data structures | CSC211 Data Structures**

COMSATS University Islamabad, Lahore Campus | Semester Fall 2026

Echoes of Eldoria is a story game with a graphical window (C++17 and raylib). The Dawn Crystal has been stolen from the temple of the village of Eldoria and the valley sleeps under a grey sky. The player makes choices by clicking buttons, fights three enemies and reaches one of three endings. Every choice is an edge of a tree, so the whole story is one N-ary tree.

The goal of the project is to show seven data structures, all written from scratch without STL containers, each doing a visible job inside one real program.

## Screenshots

See the Appendix of the project report for screenshots of the title screen, story screen, battle screen, ending screen and codex.

## Data structures

| Data structure | Class (file) | Where the player sees it | Main costs |
|---|---|---|---|
| Array | `Inventory` (`player/inventory.h`) | Six-slot bag; one-time flags in `Game` | index, add O(1); search, remove O(n), n = 6 |
| Circular queue | `MessageQueue` (`player/message-queue.h`) | Adventure log, last 6 events | enqueue, dequeue O(1) |
| N-ary tree | `StoryTree` (`story/story-tree.h`) | The whole story and its choices | move to child O(1); height, leaves, count O(n) |
| Stack | `PathStack` (`story/path-stack.h`) | Back button and path length | push, pop, peek O(1) |
| Queue | `BattleQueue` (`battle/battle-queue.h`) | Turn order strip in battles | enqueue, dequeue O(1) |
| Binary search tree | `CodexBST` (`codex/codex-bst.h`) | Codex, entries from A to Z | insert, find O(h); in-order O(n) |
| Singly linked list | `QuestList` (`quest/quest-list.h`) | Quest log | add at end O(1); remove O(n) |

### Tree concepts shown in the code

- Root, parent, child and leaf (the Village is the root, endings are leaves)
- Recursive height and recursive leaf counting
- Post-order traversal in the destructors, so there are no memory leaks
- In-order traversal of the codex, which gives sorted A to Z output
- Tree versus graph: scenes reachable from several parents are rebuilt once per parent

The story tree has exactly **44 nodes, height 8 and 20 leaves** (not 11 nodes, because shared scenes are copied per parent so every node has one parent).

## The game

- 8 playable scenes and 3 ending scenes, at most 3 choices per scene
- 3 turn-based battles: Starving Wolf (Forest), Ice Troll (Fortress Gate), Shadow Warden (Duel)
- A locked choice: the hidden postern needs the Moon Key from the Hermit's Hut
- Inventory, quest log, adventure log and a codex that fills as the player discovers things
- Title screen, ending screen and Game Over screen
- Resizable window, F11 for full screen

| Ending | How to reach it |
|---|---|
| The Silent Hero | Stealth: Hermit, Gate, Postern, steal the crystal quietly |
| Dawn Restored | Force: storm the main gate, defeat the Warden, seize the crystal |
| The Truth Behind the Shadow | Mercy: lower your weapon and ask the Warden why |

## Architecture

The code is split into four vertical slices, one per member. A slice has structure headers, logic headers, GUI headers and a stand-alone demo window. Slices never include each other. They meet only in the `Game` class and `main.cpp`, through shared types that were fixed on Day 1.

| Slice | Folders | Content |
|---|---|---|
| A: Player | `src/player/` | Inventory, MessageQueue, Player, item table, player panel and log |
| B: Story | `src/story/` | StoryTree, PathStack, Navigator, scene data, story screen |
| C: Battle and Codex | `src/battle/`, `src/codex/` | BattleQueue, Battle, enemy table, CodexBST, Codex, battle and codex screens |
| D: Quests, menus, glue | `src/quest/`, `src/app/`, `src/shared/ui.h`, `src/shared/types.h`, `src/main.cpp` | QuestList, Game class, title/ending/game over screens, window loop |

Shared files in `src/shared/`: `types.h` (plain types and ids), `balance.h` (game numbers) and `ui.h` (window, colours, layout and drawing helpers).

Rules that never break:

1. Each scene has at most 3 children.
2. Rewards, quests and discoveries apply once per scene id.
3. Going Back never repeats rewards, gold or fights.
4. A won battle is marked as cleared and never repeats.
5. Gold is only a score (dropped by the wolf and the troll).
6. No STL containers for the seven structures (only `std::string` is allowed).
7. Game logic never includes graphics code, so the whole game can run in a console.
8. Every tree node is deleted (post-order destructor) and the live-node counter returns to 0.

## Project structure

```text
echoes-of-eldoria/
|-- Makefile
|-- README.md
|-- assets/fonts/          fonts used by the game
|-- libs/                  raylib and raygui (committed, nothing to install)
|-- docs/                  proposal, story, viva sheet, demo script, structure docs
|-- demos/                 one stand-alone demo window per slice
|-- tests/                 14 console tests and a set-up check
`-- src/
    |-- main.cpp           window loop and screen switching
    |-- shared/            types.h, balance.h, ui.h
    |-- player/            slice A
    |-- story/             slice B
    |-- battle/            slice C
    |-- codex/             slice C
    |-- quest/             slice D
    `-- app/               slice D: game.h, menu-screens.h
```

## Getting started (Windows)

Requirements: Git, **w64devkit 2.11.0** (g++, make, gdb) with `C:\w64devkit\bin` in PATH, and VS Code with the C/C++ extension (optional). raylib 6.0 and raygui 5.0 are already in `libs/`.

```powershell
git clone https://github.com/codexyousaf/echoes-of-eldoria.git
cd echoes-of-eldoria
make run
```

| Command | What it does |
|---|---|
| `make` | Build the game (`build/eldoria.exe`) |
| `make run` | Build and start the game |
| `make test-game` | Play the whole game in the console, no graphics |
| `make test-story-tree` | One structure test (also `test-inventory`, `test-codex`, and so on) |
| `make demo-story` | One slice demo window (also `demo-player`, `demo-battle`, `demo-codex`, `demo-quest`, `demo-menus`) |
| `make gui-check` | Set-up check window |
| `make clean` | Delete the `build/` folder |

## Testing and results

- 14 console tests, all passing, built with `-Wall -Wextra` without warnings
- Re-run with AddressSanitizer, UndefinedBehaviorSanitizer and LeakSanitizer: no errors, no leaks
- `test-game-console` plays six routes and reaches all three endings
- Story tree statistics: 44 nodes, height 8, 20 leaves, live nodes 0 after destruction

Balance (200,000 simulated runs per route):

| Route | Iron Sword | Win rate |
|---|---|---|
| Forge and Hermit | Yes | 100% |
| Forge and Stream | Yes | 100% |
| Hermit only | No | 6.97% |
| Skip both | No | 0.27% |

## Documentation

| File | Content |
|---|---|
| `docs/project-proposal.md` | Project overview, objectives and timeline |
| `docs/game-story.md` | Scenes, enemies, endings and routes |
| `docs/viva-sheet.md` | Viva cheat sheet for all seven structures |
| `docs/demo-script.md` | Presentation demo script |
| `docs/CONTRIBUTING.md` | Team collaboration guidelines |
| `docs/data-structures/story-tree.md` | N-ary tree |
| `docs/data-structures/path-stack.md` | Stack |
| `docs/data-structures/quest-list.md` | Singly linked list |
| `docs/battle-queue.md` | Queue |
| `docs/codex-bst.md` | Binary search tree |

## Team

| Member | Roll number |
|---|---|
| Khansa Khan | FA25-BCS-040 |
| Rao Ansar Shahzad | FA25-BCS-070 |
| Syeda Ume-Masooma | FA25-BCS-100 |
| Yousaf Arshad | FA25-BCS-172 |

Submitted to: Prof. Abdul Karim Shahid

Workflow: feature branches, pull requests into `main`, and a review ring (A reviews B, B reviews C, C reviews D, D reviews A). The project finished with 27 merged pull requests and 51 commits.

---

**Echoes of Eldoria: every choice shapes your journey.**