# StoryTree: N-ary Tree

Owner: Member B
Files: src/story/story-tree.h (the tree), src/story/story-data.h (the text and data of each scene), tests/test-story-tree.cpp, tests/test-navigator.cpp, tests/test-navigator-extra.cpp (the tests)

## What it is

StoryTree holds the whole story as one N-ary tree. Every scene is a node. Every choice is an edge from a scene to one of its children. A scene has at most three children, and the story itself uses at most two.

    Village (root)
    |- Forge
    |   `- Forest
    |       |- Hermit -> Gate -> ...
    |       `- Stream -> Gate -> ...
    `- Forest
        |- Hermit -> Gate -> ...
        `- Stream -> Gate -> ...

    Gate
    |- Postern (needs the Moon Key)
    |   |- Ending 1: The Silent Hero
    |   `- Duel
    |       |- Ending 2: Dawn Restored
    |       `- Ending 3: The Truth Behind the Shadow
    `- Duel
        |- Ending 2: Dawn Restored
        `- Ending 3: The Truth Behind the Shadow

Each node is a SceneNode (shared/types.h). It holds the scene id, the title, the text, a fixed array of three Choice objects, the number of choices, the enemy of the scene, an isEnding flag and the one-time effects.
Each Choice holds a label, the pointer to the child (next) and a needsMoonKey flag.

## Why a tree for the story

- The story branches: every choice leads to a different scene.
- The player never goes back to a scene by walking forward, so there are no cycles.
- A tree shows the story as it is: one start (the root), many paths, and three endings (the leaves).

## Why the tree has 44 nodes and not 11

The story has 11 scenes, but some scenes can be reached from several parents. For example, the Fortress Gate is reached from the Hermit and from the Stream. If both parents pointed to the same node, it would be a graph and not a tree.
So a build function creates a fresh copy of the scene for each parent. Every node then has exactly one parent. All copies of a scene share the same scene id.

| Scene | Copies |
|---|---|
| 1 Village | 1 |
| 2 Forge | 1 |
| 3 Forest | 2 |
| 4 Hermit | 2 |
| 5 Stream | 2 |
| 6 Gate | 4 |
| 7 Postern | 4 |
| 8 Duel | 8 |
| 9 Ending 1 (The Silent Hero) | 4 |
| 10 Ending 2 (Dawn Restored) | 8 |
| 11 Ending 3 (The Truth Behind the Shadow) | 8 |
| Total | 44 |

- Height is 8: Village, Forge, Forest, Hermit, Gate, Postern, Duel, Ending. Height is counted in levels, so a single node has height 1.
- Leaves are 20: only three different endings, repeated in several branches (4 + 8 + 8).
- A battle belongs to a node (its enemyId). So the Ice Troll adds no node and does not change these numbers.

Because the copies are separate nodes, "this already happened" cannot be stored in the node. The Game stores the one-time flags by scene id (applied and cleared). That way a reward is given only once, even when the player reaches another copy of the same scene.

## Operations and time complexity

n is the number of nodes (44).

| Operation | What it does | Time |
|---|---|---|
| StoryTree() | builds the whole tree | O(n) |
| ~StoryTree() | deletes every node, post-order | O(n) |
| getRoot() | returns the root pointer | O(1) |
| move to a child | follows choices[i].next (done by the Navigator) | O(1) |
| height() | recursive: 1 plus the tallest child | O(n) |
| leaves() | recursive: a node with no choices counts 1 | O(n) |
| nodeCount() | recursive: 1 plus the sum of the children | O(n) |

The three recursive functions visit every node once. The tree does not change while a game is running, so the results only need to be calculated once.

## Tree concepts in our code

- Root: the Village of Eldoria (scene 1).
- Parent and child: a scene and the scenes its choices lead to (choices[i].next).
- Leaf: a node with choiceCount equal to 0. These are the endings.
- Recursive height and leaf count: the height of a node is 1 plus the largest height of its children. A null pointer has height 0. A node without choices counts as one leaf.
- Post-order traversal: the destructor deletes the children first and the node last.
- Tree versus graph: shared scenes are rebuilt for each parent, so every node has one parent.

The destructor:

    static void destroy(SceneNode* n) {
        if (n == nullptr) return;
        for (int i = 0; i < n->choiceCount; ++i) destroy(n->choices[i].next);  // children first
        delete n;                                                              // then the node
    }

SceneNode::liveNodes counts the nodes that are alive. It is 44 after the tree is built and must be 0 after the tree is destroyed.

## Where the game uses it

- The story screen shows the current node: its title, its text and one button for each choice.
- Clicking a choice moves the player to that child (the Navigator follows the pointer).
- Three scenes carry a battle (Forest: Starving Wolf, Gate: Ice Troll, Duel: Shadow Warden). Their enemy is stored in the node.
- The scene effects (items, healing, quests) are stored in the node. The Game applies them once per scene id.
- The three endings are the leaves.

## Design decisions

- The children are kept in a fixed array of three Choice objects. The game rule says at most three choices per scene, and it needs no extra allocation.
- Only plain arrays and pointers are used. There is no std::vector or std::list. std::string is used only for the text.
- Copying the tree is disabled (= delete), so two trees can never own and delete the same nodes.
- The class is header-only and does not include any GUI code.
- StoryTree only builds, owns and counts the tree. The movement through it (choose, back) belongs to the Navigator, so each class has one job.
- The scene text and data are in story-data.h, separated from the tree code.

## How it is tested

tests/test-story-tree.cpp (run: make test-story-tree) checks:

- 44 nodes, height 8 and 20 leaves,
- the live-node counter is 0 after the tree is destroyed.

tests/test-navigator-extra.cpp (run: make test-navigator-extra) also checks the tree through the Navigator:

- with the Moon Key, a walk with choose and goBack reaches all 44 nodes and all 20 leaves, and the deepest path has 8 levels,
- without the key, the four Postern branches are closed, so it reaches 24 nodes and 8 leaves,
- the two Forest copies are different nodes with the same scene id,
- after 50 restarts the live-node counter is still 44, and after the Navigator is destroyed it is 0.

## Viva questions

**Why does the story tree have 44 nodes and not 11?**
Some scenes can be reached from several parents. We build a fresh copy of the scene for each parent, so every node has exactly one parent. That makes it a tree and not a graph.

**Which tree concepts appear in the code?**
Root (the Village), parent, child, leaf (the endings), recursive height and leaf counting, the post-order destructor, and tree versus graph.

**How is the height computed?**
Recursively: the height of a node is 1 plus the largest height among its children. A null pointer has height 0. For our story the result is 8.

**Why is the destructor post-order?**
A node can only be deleted after its children. If we deleted the node first, we would lose the pointers to the children and they would leak.

**Why a fixed array of three children?**
The game rule says at most three choices per scene. An array needs no extra allocation, and the C++ containers are not allowed.

**How do you know there are no memory leaks?**
Every node increases a live-node counter when it is created and decreases it when it is deleted. After the tree is destroyed, the counter is 0.

**What is the time complexity?**
Moving to a child is O(1). Building the tree, deleting it, and counting height, leaves or nodes are O(n), because each node is visited once.

**Where does the player see the tree?**
On the story screen: the current scene with one button for each child. The three endings are the leaves.
