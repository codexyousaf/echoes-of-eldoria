// src/story/story-tree.h - StoryTree: the whole story as ONE N-ary tree.
// Owner: B. Each scene is a node, each choice an edge to a child (max 3).
// A scene that can be reached from several parents is built again for every
// parent (a fresh copy with the same scene id), so every node has exactly one
// parent. That makes it a true tree and not a graph: 44 nodes, height 8,
// 20 leaves. Includes only shared/*.h and its own folder. No raylib here.
#pragma once
#include "shared/types.h"
#include "story/story-data.h"

class StoryTree {
public:
    // Build the whole tree. Time O(n), n = 44 nodes.
    StoryTree() : root_(nullptr) { root_ = buildVillage(); }

    // Post-order destructor: delete the children first, then the node itself.
    // Time O(n). Afterwards SceneNode::liveNodes is back to its old value.
    ~StoryTree() { destroy(root_); root_ = nullptr; }

    // The tree owns its nodes, so copying would double-delete them.
    StoryTree(const StoryTree&) = delete;
    StoryTree& operator=(const StoryTree&) = delete;

    SceneNode* getRoot() { return root_; }                       // O(1)
    const SceneNode* getRoot() const { return root_; }           // O(1)

    // Height counted in levels (a single node has height 1). Recursive, O(n).
    // For the story: Village, Forge, Forest, Hermit, Gate, Postern, Duel, Ending = 8.
    int height() const { return heightOf(root_); }

    // Number of leaves (nodes without children = endings). Recursive, O(n).
    int leaves() const { return leavesOf(root_); }

    // Total number of nodes. Recursive, O(n).
    int nodeCount() const { return countOf(root_); }

private:
    SceneNode* root_;

    // ---------- recursive helpers (each one walks the tree once: O(n)) ----------
    static int heightOf(const SceneNode* n) {
        if (n == nullptr) return 0;
        int best = 0;
        for (int i = 0; i < n->choiceCount; ++i) {
            int h = heightOf(n->choices[i].next);
            if (h > best) best = h;
        }
        return 1 + best;
    }
    static int leavesOf(const SceneNode* n) {
        if (n == nullptr) return 0;
        if (n->choiceCount == 0) return 1;
        int sum = 0;
        for (int i = 0; i < n->choiceCount; ++i) sum += leavesOf(n->choices[i].next);
        return sum;
    }
    static int countOf(const SceneNode* n) {
        if (n == nullptr) return 0;
        int sum = 1;
        for (int i = 0; i < n->choiceCount; ++i) sum += countOf(n->choices[i].next);
        return sum;
    }
    // Post-order: children first, then the node.
    static void destroy(SceneNode* n) {
        if (n == nullptr) return;
        for (int i = 0; i < n->choiceCount; ++i) destroy(n->choices[i].next);
        delete n;
    }

    // ---------- builders: one fresh copy of a scene per call ----------
    static SceneNode* make(int sceneId) {
        SceneNode* n = new SceneNode();
        storydata::fillScene(n, sceneId);
        return n;
    }
    static SceneNode* buildEnding(int sceneId) { return make(sceneId); }

    static SceneNode* buildDuel() {                       // scene 8, 2 endings below
        SceneNode* n = make(storydata::SC_DUEL);
        n->choices[0].next = buildEnding(storydata::SC_END_FORCE);
        n->choices[1].next = buildEnding(storydata::SC_END_MERCY);
        return n;
    }
    static SceneNode* buildPostern() {                    // scene 7
        SceneNode* n = make(storydata::SC_POSTERN);
        n->choices[0].next = buildEnding(storydata::SC_END_STEALTH);
        n->choices[1].next = buildDuel();
        return n;
    }
    static SceneNode* buildGate() {                       // scene 6 (many copies)
        SceneNode* n = make(storydata::SC_GATE);
        n->choices[0].next = buildPostern();              // needs the Moon Key
        n->choices[1].next = buildDuel();
        return n;
    }
    static SceneNode* buildHermit() {                     // scene 4
        SceneNode* n = make(storydata::SC_HERMIT);
        n->choices[0].next = buildGate();
        return n;
    }
    static SceneNode* buildStream() {                     // scene 5
        SceneNode* n = make(storydata::SC_STREAM);
        n->choices[0].next = buildGate();
        return n;
    }
    static SceneNode* buildForest() {                     // scene 3 (2 copies)
        SceneNode* n = make(storydata::SC_FOREST);
        n->choices[0].next = buildHermit();
        n->choices[1].next = buildStream();
        return n;
    }
    static SceneNode* buildForge() {                      // scene 2
        SceneNode* n = make(storydata::SC_FORGE);
        n->choices[0].next = buildForest();
        return n;
    }
    static SceneNode* buildVillage() {                    // scene 1 = root
        SceneNode* n = make(storydata::SC_VILLAGE);
        n->choices[0].next = buildForge();
        n->choices[1].next = buildForest();
        return n;
    }
};
