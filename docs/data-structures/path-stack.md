# PathStack: Stack

Owner: Member B
Files: src/story/path-stack.h (the stack), tests/test-path-stack.cpp, tests/test-navigator.cpp, tests/test-navigator-extra.cpp (the tests)

## What it is

PathStack is a stack built as a singly linked list. Every node (a Link) holds a pointer to one scene and a pointer to the link below it.
The stack keeps a top pointer (the newest scene) and a counter.
A stack follows the rule LIFO: the last item added is the first one removed.

    top_ -> [Fortress Gate | below] -> [Hermit's Hut | below] -> [Whispering Forest | below] -> [Village | below -> null]
            (top)                                                                                (bottom)

## Why a stack for the Back button

- When the player chooses a scene, the scene he leaves is pushed on the stack.
- When he presses Back, he must return to the scene he left most recently. That is the top of the stack.
- A stack gives exactly this order, and it works for any depth of path.
- A linked list has no fixed size and shifts nothing when we add or remove at the top.

## Operations and time complexity

n is the number of stored scenes (at most 7 in our story).

| Operation | What it does | Time |
|---|---|---|
| push(scene) | creates a link and makes it the new top | O(1) |
| pop() | removes the top link and returns its scene (nullptr if empty) | O(1) |
| peek() | returns the top scene without removing it (nullptr if empty) | O(1) |
| isEmpty() | true when top is null | O(1) |
| depth() | number of stored scenes | O(1), kept in a counter |
| clear() | pops every link | O(n) |

The destructor calls clear(), so there are no memory leaks.

## How the Back button works

The Navigator uses the stack like this:

- Choosing a scene pushes the scene the player is leaving.
- Back pops the stack, and the scene that comes out becomes the current scene.
- Going back only moves a pointer. It does not run the rewards or the fights of that scene again.

Example, the Stealth route (Village, Forest, Hermit, Gate, Postern, Ending 1):

| Player is now in | Stack (top on the right) | Depth |
|---|---|---|
| Village | empty | 0 |
| Whispering Forest | Village | 1 |
| Hermit's Hut | Village, Forest | 2 |
| Fortress Gate | Village, Forest, Hermit | 3 |
| Hidden Postern | Village, Forest, Hermit, Gate | 4 |
| Ending: The Silent Hero | Village, Forest, Hermit, Gate, Postern | 5 |

Pressing Back at the ending pops the Postern, so the player returns to the Postern and the depth is 4 again.
The longest path in the story has 8 scenes, so the stack never holds more than 7.

## Where the game uses it

- The Back button on the story screen. It is greyed out in the Village, where the stack is empty.
- The label "Path length: N" on the story screen is the depth of the stack.
- Back also works from an ending screen.

## Design decisions

- The stack stores pointers to SceneNode. It does not own the scenes. The StoryTree creates them and deletes them. The stack only owns its own links.
- The size is counted on every push and pop, so depth() does not need to walk the list.
- Copying is disabled (= delete), so two stacks can never own and delete the same links.
- Only plain pointers are used. There is no std::stack or std::vector.
- The class is header-only and does not include any GUI code.
- liveLinks is a counter for the tests. It goes up on every push and down on every pop, and must return to its start value.

## How it is tested

tests/test-path-stack.cpp (run: make test-path-stack) checks:

- push, pop and peek,
- the empty-stack cases (pop and peek on an empty stack return nullptr).

tests/test-navigator-extra.cpp (run: make test-navigator-extra) also checks the stack through the Navigator:

- Back on an empty stack returns false and changes nothing,
- Back returns to the very same node the player came from,
- the depth matches the length of the route, and the deepest path has 7 scenes on the stack,
- the link counter goes up with every choice, goes down with Back, and returns to its start value after the Navigator is destroyed.

## Viva questions

**What is a stack and how did we build it?**
A stack is a list where we add and remove only at the top (LIFO). We built it as a singly linked list with a top pointer and a size counter.

**Which game feature uses it?**
The Back button and the path length on the story screen.

**Why a stack and not another structure?**
Back must return to the most recent scene first. That is the LIFO rule.

**Why a linked list and not an array?**
The list has no fixed size, and adding or removing at the top does not shift anything.

**What is the time complexity?**
Push, pop, peek, isEmpty and depth are O(1). Only clear is O(n), because it removes every link.

**What happens when you pop an empty stack?**
pop returns nullptr and nothing changes. The Navigator checks isEmpty first, so Back simply does nothing in the Village.

**Does the stack delete the scenes?**
No. It stores pointers only. The StoryTree owns the scenes and deletes them.

**Why is the copy constructor deleted?**
A copy would share the same links, and both stacks would try to delete them. That would crash the program.
