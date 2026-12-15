# BattleQueue (Queue, linked list)

**Owner:** Member C
**Files:** `src/battle/battle-queue.h`, `tests/test-battle-queue.cpp`

## What it is

A queue is a first-in, first-out (FIFO) structure: the first item added is the first one removed.
`BattleQueue` is written as a **singly linked list with two pointers**:

- `front_` points to the next item to leave (the dequeue side)
- `rear_` points to the last item that arrived (the enqueue side)
- `size_` counts the items

Each node stores an actor id (`0` = player, `1` = enemy) and a `next` pointer.
Because the queue keeps a `rear_` pointer, adding at the back never needs to walk the list.

```
front_                       rear_
  |                            |
  v                            v
[ 0 ] -> [ 1 ] -> [ 0 ] -> [ 1 ] -> nullptr
 player   enemy   player   enemy
```

## Where the game uses it

It holds the **turn order** of a battle.

1. `Battle::start()` enqueues the player (0), then the enemy (1).
2. When someone acts, the actor is dequeued from the front, acts, and is enqueued again at the back.
3. The battle screen draws the "Turn order" strip by reading the queue with `peekAt(i)`.
   The first box (the actor who goes next) has a gold outline.
4. When the enemy is defeated, it is removed from the queue, so only the player remains.

## Operations and time complexity

| Operation | What it does | Time |
|---|---|---|
| `enqueue(id)` | add a node at the rear | O(1) |
| `dequeue()` | remove the front node, return its id (-1 if empty) | O(1) |
| `isEmpty()` | true when `size_ == 0` | O(1) |
| `size()` | number of items | O(1) |
| `peekAt(i)` | id at position i, counted from the front (-1 if invalid) | O(n) |
| destructor | frees every node | O(n) |

`peekAt` is O(n) because a linked list has no direct jump to index i: it walks i steps from the front.
The queue is tiny (at most 2 items in a battle), so this has no real cost.

## How it works

**enqueue**
- Empty queue (`rear_ == nullptr`): the new node is both `front_` and `rear_`.
- Otherwise: link it after the old rear (`rear_->next = n`), then move `rear_` to it.

**dequeue**
- Empty queue: return -1.
- Otherwise: save the front node, move `front_` to `front_->next`, delete the old node.
- If the queue is now empty, set `rear_ = nullptr`.
  Without this, `rear_` would point to a deleted node (a dangling pointer), the next `enqueue` would write into freed memory, and `front_` would stay `nullptr`, so the queue would look empty while holding data.

## Memory safety

- The destructor calls `dequeue()` until the queue is empty, so every node is freed and nothing leaks.
- Copying is deleted (`= delete`). With raw pointers, a copy would make two queues free the same nodes.
- No STL container is used (project rule 6).

## Tests (`tests/test-battle-queue.cpp`)

- a new queue is empty
- one element in, one out
- FIFO order for 0, 1, 0, 1
- enqueue after emptying (this catches the `rear_` bug)
- `peekAt` with valid and invalid indexes
- `dequeue` on an empty queue
- a long run of 100 enqueues and 100 dequeues

Run it with: `make test-battle-queue`

## Viva answers

**What is it and how did we implement it?**
A FIFO queue as a linked list with `front_` and `rear_` pointers.

**Which game feature uses it?**
The turn order of the battles.

**Why is `enqueue` O(1) but `peekAt` O(n)?**
`enqueue` uses `rear_` directly. `peekAt` must walk from the front.

**Why must `rear_` become `nullptr` when the queue empties?**
Otherwise it dangles, and the next enqueue breaks the list.
