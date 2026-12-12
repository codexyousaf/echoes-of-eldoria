# Viva Sheet: all 7 data structures

Every member should be able to answer these for every structure.

## Quick table

| Structure | Owner | File | Game feature | Main costs |
|---|---|---|---|---|
| Array | A | player/inventory.h | Inventory, 6 slots (also the applied[] and cleared[] flags in Game) | index O(1), add, search, remove O(n), n = 6 |
| Circular Queue | A | player/message-queue.h | Adventure log, last 6 events | enqueue, dequeue O(1), no shifting |
| N-ary Tree | B | story/story-tree.h | The scene and its choices | move to child O(1), height, leaves, node count O(n) |
| Stack | B | story/path-stack.h | Back button, path length | push, pop, peek O(1) |
| Queue | C | battle/battle-queue.h | Turn order strip | enqueue, dequeue O(1), peekAt O(n) |
| Binary Search Tree | C | codex/codex-bst.h | Codex A to Z | insert, find O(h), average O(log n), worst O(n), in-order O(n) |
| Singly Linked List | D | quest/quest-list.h | Quest log | pushBack O(1), removeAt O(n), traversal O(n) |

## One-minute answers

- **Array:** six fixed slots. Adding is at the end, removing shifts the later items one step left. Full means `addItem` returns false.
- **Circular queue:** an array of 6 with head, tail and count. Indexes wrap with modulo. When full, the next message overwrites the oldest one and head moves on.
- **N-ary tree:** each scene is a node with up to 3 children. Shared scenes are rebuilt per parent, so every node has one parent.
- **Stack:** a linked list where push and pop both work at the head. The Back button pops the previous scene. It stores pointers and does not own the scenes.
- **Queue:** a linked list with front and rear. It holds the turn order (0 player, 1 enemy). The actor at the front acts, then goes to the back.
- **BST:** nodes with left and right pointers, keyed by name. The in-order walk (left, node, right) gives A to Z.
- **Singly linked list:** head and tail pointers. Adding at the tail is O(1). Completing a quest removes a node at the head, middle or tail.

## Tree concepts the teacher will ask

- **Root, parent, child, leaf:** the Village is the root, endings are leaves.
- **Recursive height and leaf count:** StoryTree and CodexBST.
- **Post-order traversal:** the destructor deletes the children first, then the node, so there are no leaks. The live-node counter must be 0 afterwards.
- **In-order traversal:** the codex walk gives sorted output.
- **Tree versus graph:** shared scenes are rebuilt per parent, so it stays a tree.
- **Why 44 nodes and not 11:** see `docs/game-story.md`. 44 nodes, height 8, 20 leaves.

## Questions about the whole project

- **How does the GUI stay separate from the logic?** Logic and structure headers never include raylib. GUI headers take a const reference, draw, and return what was clicked. `main.cpp` turns clicks into calls on Game.
- **How did we avoid waiting for each other?** Vertical slices, one folder per member, frozen contracts in `shared/`, plain values between slices, and only Game as the meeting point.
- **How does one click travel?** The story screen reports the choice, `main.cpp` calls `game.makeChoice(i)`, Game asks the Navigator to move, `enterScene()` applies the effects once per scene id, then a battle, an ending or the story starts.
- **Why does Back not repeat rewards or fights?** `goBack()` pops the stack and never calls `enterScene()`. The flags `applied[]` and `cleared[]` are indexed by scene id.
- **Why no STL?** The project is about building the structures ourselves. Only `std::string` is allowed.

## Member D: the glue

Game owns Player, Navigator, Battle, Codex and QuestList plus the two flag arrays. It passes only plain numbers between slices (for example a `BattleSetup`). `main.cpp` runs the window loop and switches screens by game state.