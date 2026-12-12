# Circular Queue-Based Message History

## 1. Introduction

The Message Queue system in Echoes of Eldoria uses a circular queue to maintain the player's recent in-game messages.

Throughout the adventure, the game displays messages related to events such as collecting items, defeating enemies, completing quests, and restoring health.

Instead of storing every message indefinitely, the system maintains only the latest six messages.

When the queue becomes full, the oldest message is automatically overwritten by the newest message.

## 2. Data Structure Used

**Circular Queue**

A circular queue is a linear data structure in which the last position connects back to the first position.

Unlike a regular queue, a circular queue reuses previously occupied positions instead of permanently moving towards the end of an array.

It follows the FIFO (First In, First Out) principle.

However, our implementation has an additional feature: when full, it overwrites the oldest message instead of rejecting the new message.

## 3. Class Design

The system is implemented using a class named `MessageQueue`.

It contains the following private members:

| Variable | Purpose |
|---|---|
| `MAX_MESSAGES` | Defines the maximum capacity (6). |
| `messages[MAX_MESSAGES]` | Array that stores the messages. |
| `head` | Points to the oldest message. |
| `tail` | Points to the next position where a message will be inserted. |
| `messageCount` | Tracks the number of currently stored messages. |

These variables allow the queue to manage messages efficiently without shifting elements.

## 4. Circular Queue Operations

### 4.1 Adding a Message – `enqueue()`

This function adds a new message to the queue.

**How it works:**

1. Stores the new message at the position indicated by `tail`.
2. Moves `tail` forward using the modulo operator.
3. If the queue is not full, increments `messageCount`.
4. If the queue is already full, advances `head` because the oldest message has been overwritten.

The modulo operator ensures that the index returns to zero after reaching the end of the array.

**Time Complexity:** O(1)

### 4.2 Removing a Message – `dequeue()`

This function removes and returns the oldest message.

**How it works:**

1. Checks whether the queue is empty.
2. If empty, returns an empty string.
3. Otherwise, stores the oldest message in a temporary variable.
4. Moves `head` to the next position.
5. Decreases `messageCount`.
6. Returns the removed message.

**Time Complexity:** O(1)

### 4.3 Counting Messages – `count()`

Returns the number of messages currently stored in the queue.

It simply returns the value of `messageCount`.

**Time Complexity:** O(1)

### 4.4 Retrieving a Message – `getAt()`

This function retrieves a message using its logical index, where index 0 represents the oldest message.

**How it works:**

1. Checks whether the requested index is valid.
2. If invalid, returns a reference to a static empty string.
3. Otherwise, calculates the actual array position using:

`(head + i) % MAX_MESSAGES`

4. Returns the message stored at that position.

The calculation is necessary because the logical order of messages may wrap around the end of the array.

**Time Complexity:** O(1)

### 4.5 Clearing the Queue – `clear()`

This function removes all messages from the queue.

**How it works:**

1. Loops through the array and clears every stored string.
2. Resets `head` to 0.
3. Resets `tail` to 0.
4. Sets `messageCount` to 0.

**Time Complexity:** O(1) for this implementation because the array always contains exactly six positions.

## 5. Understanding the Circular Queue

The circular queue uses the modulo operator (`%`) to wrap around the array.

For example:

`tail = (tail + 1) % MAX_MESSAGES;`

If `tail` is currently 5:

`(5 + 1) % 6 = 0`

This means the next insertion happens at index 0.

The queue can therefore reuse array positions without shifting existing messages.

## 6. Example of Queue Operations

Assume the queue has a capacity of six messages.

Initially, the queue is empty.

After inserting six messages:

| Position | Message |
|---|---|
| 0 | Welcome to Eldoria |
| 1 | You entered the forest |
| 2 | You found a sword |
| 3 | A wolf appeared |
| 4 | You defeated the wolf |
| 5 | You received 10 gold |

The queue is now full.

Suppose a new message arrives:

`You discovered a hidden path`

The oldest message, `Welcome to Eldoria`, is overwritten.

The logical message order becomes:

| Logical Index | Message |
|---|---|
| 0 | You entered the forest |
| 1 | You found a sword |
| 2 | A wolf appeared |
| 3 | You defeated the wolf |
| 4 | You received 10 gold |
| 5 | You discovered a hidden path |

The queue still contains six messages.

## 7. Time Complexity Summary

| Operation | Time Complexity |
|---|---|
| `enqueue()` | O(1) |
| `dequeue()` | O(1) |
| `count()` | O(1) |
| `getAt()` | O(1) |
| `clear()` | O(1) |

All operations have constant time complexity for this fixed-size implementation.

## 8. Application in the Game

The Message Queue maintains a short history of recent events during gameplay.

Examples include:

- Player collects an item.
- Player receives damage.
- Player defeats an enemy.
- Player completes a quest.
- Player discovers a new location.

By keeping only the latest six messages, the game can display recent events without requiring unlimited storage.

## 9. Advantages of This Implementation

- Efficient use of a fixed-size array.
- No need to shift elements when adding messages.
- Constant-time insertion and removal.
- Automatically overwrites the oldest message when full.
- Maintains messages in chronological order.
- Simple implementation using the modulo operator.

## 10. Conclusion

The Message Queue demonstrates the practical implementation of a circular queue in C++.

It provides efficient insertion, removal, counting, retrieval, and clearing operations. Its ability to overwrite the oldest message makes it suitable for maintaining a limited history of recent game events.