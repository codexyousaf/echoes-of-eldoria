# Demo Script

Total time: about 8 to 10 minutes. Build first with `make` and test once before the presentation.

## 0. Before you start (1 min)

- Say what the game is and show the architecture slide (four slices, one glue).
- Mention: 7 data structures, no STL containers, 44 / 8 / 20 tree.

## 1. Console proof (1 min)

Run `make test-game`. Point out:
- the tree statistics line: 44 nodes, height 8, 20 leaves
- all routes reach their endings
- "All Game tests passed."

## 2. Title screen (30 s)

`make run`. Show New Game, Codex and Exit. Open the Codex once to show it is empty at the start, then Close.

## 3. Stealth route (2 min)

Village, Forge (Iron Sword and potion appear in the inventory, the quest list shrinks), Forest.
- Wolf battle: show the turn order strip (queue), Attack and Use Potion.
- Hermit's Hut (Moon Key), Fortress Gate, Ice Troll.
- Use the Moon Key, Hidden Postern, Steal quietly, Ending 1.

Say while playing:
- inventory = array, log = circular queue, Back = stack, turn order = queue, quests = linked list.

## 4. Back button and one-time rewards (1 min)

Go back a few scenes and enter again. Gold, items and fights do not repeat. Path length changes on screen.

## 5. Locked choice and other endings (2 min)

Play again. Take the Stream instead of the Hermit: the Postern button is greyed out ("locked"). Storm the main gate, fight the Warden and show one of Force or Mercy.

## 6. Codex (30 s)

Open the Codex from the ending screen. Entries appear in A to Z order (BST in-order walk). Close returns to the ending.

## 7. Game Over (30 s)

Lose a fight on purpose. Show Game Over, then Try again.

## 8. Closing (1 min)

- Show the GitHub history: feature branches, pull requests and the review ring.
- Mention the independence rule: no slice includes another slice's folder.

## Backup plan

If the live game fails, run `make test-game` and the slice demos (`make demo-story`, `make demo-battle`, `make demo-codex`, `make demo-quest`, `make demo-menus`).