# Echoes of Eldoria: Project Proposal

Course: CSC211 Data Structures
Language and tools: C++17, raylib 6.0 with raygui 5.0, GitHub
Team: group of four

| Member | Name | Package |
|---|---|---|
| A | <name> | Player: inventory, message log, player stats |
| B | <name> | Story: story tree, path history, navigation |
| C | <name> | Battle and Codex |
| D | <name> | Quests, menus and the game glue |

## 1. Idea

Echoes of Eldoria is a story game with a graphical window. The Dawn Crystal has been stolen from the village of Eldoria. The player makes choices, fights three enemies and reaches one of three endings.
The game is built to show seven data structures in a real program, not in isolated examples. Every structure has a visible job in the game.

## 2. Objectives

- Implement seven data structures from scratch, without STL containers.
- Show each structure in the game, so that its use can be seen and explained.
- Keep the game logic separate from the graphics, so the whole game can be tested in a console.
- Work as a team on GitHub with branches, pull requests and reviews.

## 3. The game in short

- 8 playable scenes and 3 ending scenes.
- 3 battles: Starving Wolf, Ice Troll and Shadow Warden.
- 3 endings: The Silent Hero, Dawn Restored and The Truth Behind the Shadow.
- Items (Iron Sword, Healing Potion, Moon Key), quests, a message log and a codex of everything the player discovers.
- A locked choice: the hidden postern opens only with the Moon Key.
- A Back button that never gives the same reward or fight twice.

## 4. Data structures

| Structure | Where it is used in the game | Owner |
|---|---|---|
| Array | Inventory with 6 slots, and the one-time flags for scenes | A |
| Circular Queue | Message log that keeps the last 6 events and overwrites the oldest | A |
| N-ary Tree | The whole story: scenes are nodes, choices are edges, endings are leaves | B |
| Stack | Path history: a choice pushes the scene, Back pops it | B |
| Queue | Turn order in a battle | C |
| Binary Search Tree | Codex of items and monsters, shown from A to Z by in-order traversal | C |
| Singly Linked List | Quest log: quests are added at the end and removed when completed | D |

The story tree has 44 nodes, height 8 and 20 leaves. Shared scenes are copied for each parent, so every node has one parent and the structure stays a real tree.

## 5. Design

The program has three layers. A layer only calls the layer below it.

1. GUI layer: draws the window and reports what the player clicked.
2. Game layer: rules, battles and scene flow.
3. Structure layer: our seven data structures.

The work is divided into four vertical slices. Each member writes the data structures, the logic and the screens of their own slice, in their own folder, and tests it with their own demo window. Only the Game class and main.cpp connect the slices, through a small fixed set of shared types. This means nobody has to wait for another member.

## 6. Plan (about 14 days)

| Days | Work |
|---|---|
| 1 | Setup of tools, repository and shared files |
| 2 to 8 | Each member builds their own slice and tests it alone |
| 9 | Integration of all slices into the Game class and main.cpp |
| 10 to 11 | Connecting every screen to the game |
| 12 to 13 | Testing, bug fixing, balance and documentation |
| 14 | Final merge into main and rehearsal of the demo |

## 7. Testing

- A console test for every data structure.
- A stand-alone demo window for every slice.
- A console test that plays all routes through the Game class without any graphics.
- A manual checklist for the whole game: all endings reachable, locked choice, no repeated rewards after Back, message log overwrite, codex order, and no memory leaks.

## 8. Expected outcome

A complete, playable game in which every one of the seven data structures has a clear role, a working test and a short explanation that each team member can give in the viva.
