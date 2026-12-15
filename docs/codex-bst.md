# CodexBST (Binary Search Tree)

**Owner:** Member C
**Files:** `src/codex/codex-bst.h`, `src/codex/codex.h`, `src/codex/codex-data.h`,
`tests/test-codex-bst.cpp`, `tests/test-codex.cpp`

## What it is

A binary search tree (BST) keyed by the **name** of an entry.
Each node holds one `CodexEntry` (name, kind, description) and two pointers:

- `left`: names that are alphabetically smaller
- `right`: names that are alphabetically bigger

The tree also keeps `root_` (the top node, `nullptr` when empty) and `count_`.
Duplicate names are not stored.

## Where the game uses it

The **Codex** is the game's encyclopedia. It has 7 possible entries: Iron Sword, Healing Potion,
Moon Key, Dawn Crystal, Starving Wolf, Ice Troll, Shadow Warden.

- `Codex::discover(name)` looks the name up in the description table (`codex-data.h`) and inserts it
  into the tree only the first time. It returns `true` only for a new entry.
- Going Back to a scene never adds a second copy, because a known name is ignored.
- The codex screen shows the entries **A to Z** using an in-order walk of the tree, with no sorting step.

## Layers

| Layer | File | Job |
|---|---|---|
| Data structure | `codex-bst.h` | the BST itself, plain C++ |
| Logic | `codex.h` | BST + description table, `discover` |
| Data | `codex-data.h` | the 7 entries with descriptions |
| GUI | `codex-screen.h` | draws the list, reports clicks |

## Operations and time complexity

| Operation | What it does | Time |
|---|---|---|
| `insert(entry)` | add an entry (ignored if the name exists) | O(h), average O(log n), worst O(n) |
| `find(name)` | return the entry or `nullptr` | O(h), average O(log n), worst O(n) |
| `inOrder(out, max)` | write entries A to Z into an array | O(n) |
| `height()` | number of levels (empty tree = 0) | O(n) |
| `count()` | number of entries | O(1) |
| `clear()` / destructor | delete every node | O(n) |

h = height of the tree. The worst case happens when names arrive already sorted: the tree becomes a line,
with h = n.

## Tree concepts shown

- **Root, parent, child, leaf:** the first inserted entry is the root; nodes with no children are leaves.
- **Recursion:** `insert`, `find`, `height`, in-order and clear each do one step and call themselves
  on the left or right child. The base case is `nullptr`.
- **In-order traversal (left, node, right):** gives the entries in A to Z order.
- **Post-order traversal (left, right, node):** used to free memory. Children are deleted first,
  then the node. Deleting the node first would lose the pointers to its children and leak them.

## Example

Inserting Iron Sword, Healing Potion, Moon Key, Dawn Crystal, Starving Wolf, Ice Troll, Shadow Warden
(in this order) gives a tree with 7 nodes and height 4:

```
                 Iron Sword
                /          \
        Healing Potion      Moon Key
        /          \               \
  Dawn Crystal   Ice Troll      Starving Wolf
                                    /
                              Shadow Warden
```

The in-order walk gives: Dawn Crystal, Healing Potion, Ice Troll, Iron Sword, Moon Key,
Shadow Warden, Starving Wolf.

## Memory safety

- `clear()` and the destructor delete the tree in post-order, so nothing leaks.
- Copying is deleted (`= delete`), so two trees can never free the same nodes.
- No STL container is used (project rule 6).
- Names must start with a capital letter. Capital letters have smaller ASCII codes than small ones,
  so a lowercase name would sort after every capitalized one.

## Tests

`tests/test-codex-bst.cpp`
- empty tree
- insert, find (hit and miss), duplicate ignored
- in-order output is A to Z and respects the `max` limit
- height of a balanced tree (2) and a skewed tree (3)
- `clear` then reuse

`tests/test-codex.cpp`
- a new codex is empty
- `discover` returns true the first time and false for a repeat
- an unknown name is ignored
- all 7 entries come out A to Z
- `clear` then discover again

Run them with: `make test-codex-bst` and `make test-codex`

## Viva answers

**What is it and how did we implement it?**
A binary search tree with nodes that hold an entry and `left` and `right` pointers.

**Which game feature uses it?**
The codex of discovered items and monsters.

**Why a BST and not an array?**
The in-order walk gives sorted output for free, and `find` is O(log n) on average.

**Why post-order for deleting?**
Children must be freed before their parent, or their addresses are lost.

**What is the worst case?**
O(n), when entries are inserted in sorted order and the tree becomes a line.
