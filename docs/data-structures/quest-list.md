# QuestList: Singly Linked List

Owner: Member D
Files: src/quest/quest-list.h (the list), src/quest/quest-panel.h (the GUI), tests/test-quest-list.cpp (the test)

## What it is

QuestList is a singly linked list. Every node holds one quest (an id and a title) and a pointer to the next node.
The list also keeps a head pointer (the first node), a tail pointer (the last node) and a counter.

    head -> [id 1 | next] -> [id 2 | next] -> [id 3 | next -> null]
                                                  ^
    tail -------------------------------------------+

## Why a linked list for the quests

- A quest is added at the end when it starts.
- A quest is removed from anywhere when it is completed: the first, one in the middle, or the last.
- A linked list removes a node by changing one pointer. An array would have to shift every item after it.
- The number of quests is small and changes during the game, so a list that grows and shrinks fits well.

## Operations and time complexity

| Operation | What it does | Time |
|---|---|---|
| addQuest(id, title) | adds a node at the end (pushBack) | O(1), because of the tail pointer |
| completeQuest(id) | removes the quest with this id | O(n), walks the list |
| hasQuest(id) | checks if a quest is in the list | O(n) |
| getAt(i) | returns the i-th quest (used by the GUI) | O(n) |
| count() | number of quests | O(1), kept in a counter |
| clear() | deletes every node | O(n) |

The destructor calls clear(), so there are no memory leaks.

## The three removal cases

completeQuest walks the list and remembers the node before the current one (prev).

1. Head: the first quest is removed. head moves to the next node.
2. Middle: prev->next jumps over the removed node.
3. Tail: the last quest is removed. prev becomes the new tail.

If the list had only one quest, head and tail both become null.
It is important to move the tail pointer back in the tail case. If we forget it, the next addQuest would attach the new node to a node that was already deleted.

## Where the game uses it

- The Village starts two quests: Recover the Dawn Crystal, and Find a weapon.
- The Forest starts Find a way into the fortress.
- The Forge completes Find a weapon. The Fortress Gate completes Find a way into the fortress.
- Every ending completes the main quest, Recover the Dawn Crystal.
- The quest panel (drawQuestPanel) walks the list with getAt and shows the titles in the Quests box.

## Design decisions

- Copying is disabled (= delete), so two lists can never own and delete the same nodes.
- Only plain pointers are used. There is no std::list or std::vector.
- The class is header-only and does not include any GUI code.
- getAt is called inside a loop in the panel. That is O(n squared) in total, but there are at most three quests, so it is fast.

## How it is tested

tests/test-quest-list.cpp (run: make test-quest-list) checks:

- an empty list,
- adding three quests and reading them in order,
- removing the middle, the tail and the head,
- adding again after removing the tail (the tail pointer moved back correctly),
- removing the only quest, then adding again,
- removing a quest that is not in the list,
- clear.

The test was also run with AddressSanitizer: no leaks and no memory errors.

## Viva questions

**Why do you keep a tail pointer?**
So that adding at the end is O(1). Without it we would walk the whole list every time.

**What is the cost of completing a quest?**
O(n), because we must find the node first. Removing the node itself is O(1) once we have it.

**What happens when you remove the tail?**
prev->next becomes null and the tail pointer moves to prev. If the list becomes empty, head and tail are both null.

**Why not an array?**
Removing from the middle of an array shifts the items after it. A linked list only changes one pointer.

**Why is the copy constructor deleted?**
A copy would share the same nodes, and both lists would try to delete them. That would crash the program.

**Where is it used in the game?**
In the quest log: quests are added by scene effects and removed when they are completed.
