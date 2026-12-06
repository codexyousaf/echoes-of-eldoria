// tests/test-navigator.cpp - console test for Navigator. Run: make test-navigator
// Owner: B. No GUI. Checks movement, the Moon Key lock, Back, all routes,
// the tree statistics and that nothing leaks (SceneNode::liveNodes and
// PathStack::liveLinks come back to their old values).
#include <cstdio>
#include "story/navigator.h"

static int g_checks = 0;
static int g_failed = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        ++g_checks;                                                          \
        if (!(cond)) {                                                       \
            ++g_failed;                                                      \
            std::printf("  FAIL line %d: %s\n", __LINE__, #cond);            \
        }                                                                    \
    } while (0)

using namespace storydata;

// Take a list of choices one after another. True only if every step worked.
static bool walk(Navigator& nav, const int* path, int n, bool key) {
    for (int i = 0; i < n; ++i)
        if (!nav.choose(path[i], key)) return false;
    return true;
}

// Visit every reachable scene with choose/goBack only (depth-first).
// Counts scenes, leaves and the deepest path. Leaves the Navigator where it was.
static void explore(Navigator& nav, bool key, int& nodes, int& leaves, int& maxDepth) {
    ++nodes;
    if (nav.depth() > maxDepth) maxDepth = nav.depth();
    if (nav.current()->choiceCount == 0) ++leaves;
    for (int i = 0; i < 3; ++i) {
        if (nav.choose(i, key)) {
            explore(nav, key, nodes, leaves, maxDepth);
            nav.goBack();
        }
    }
}

static void testStart() {
    std::printf("start state\n");
    Navigator nav;
    CHECK(nav.current() != nullptr);
    CHECK(nav.current()->id == SC_VILLAGE);
    CHECK(nav.depth() == 0);
    CHECK(nav.treeNodes() == 44);
    CHECK(nav.treeHeight() == 8);
    CHECK(nav.treeLeaves() == 20);
    CHECK(nav.goBack() == false);            // nothing to go back to
    CHECK(nav.depth() == 0);
    CHECK(nav.current()->id == SC_VILLAGE);
}

static void testChoiceAvailability() {
    std::printf("isChoiceAvailable\n");
    Navigator nav;                           // in the Village: 2 choices
    CHECK(nav.isChoiceAvailable(0, false));
    CHECK(nav.isChoiceAvailable(1, false));
    CHECK(!nav.isChoiceAvailable(2, false)); // only 2 choices here
    CHECK(!nav.isChoiceAvailable(-1, false));
    CHECK(!nav.isChoiceAvailable(99, true));
    CHECK(nav.isChoiceAvailable(0, true));   // the key does not matter here

    // Walk to the Gate: Village(1) -> Forest(0) -> Hermit(0) -> Gate
    int toGate[] = {1, 0, 0};
    CHECK(walk(nav, toGate, 3, false));
    CHECK(nav.current()->id == SC_GATE);
    CHECK(!nav.isChoiceAvailable(0, false)); // Moon Key choice is locked
    CHECK(nav.isChoiceAvailable(0, true));   // ...and open with the key
    CHECK(nav.isChoiceAvailable(1, false));  // Storm the main gate is always open
    CHECK(!nav.isChoiceAvailable(2, true));
}

static void testInvalidChoiceChangesNothing() {
    std::printf("invalid choices change nothing\n");
    Navigator nav;
    const SceneNode* before = nav.current();
    CHECK(!nav.choose(-1, true));
    CHECK(!nav.choose(2, true));
    CHECK(!nav.choose(3, true));
    CHECK(!nav.choose(99, true));
    CHECK(nav.current() == before);
    CHECK(nav.depth() == 0);

    // A locked choice also changes nothing.
    int toGate[] = {1, 0, 0};
    CHECK(walk(nav, toGate, 3, false));
    const SceneNode* gate = nav.current();
    int depth = nav.depth();
    CHECK(!nav.choose(0, false));            // locked without the key
    CHECK(nav.current() == gate);
    CHECK(nav.depth() == depth);
    CHECK(nav.choose(0, true));              // works with the key
    CHECK(nav.current()->id == SC_POSTERN);
    CHECK(nav.depth() == depth + 1);
}

static void testBack() {
    std::printf("goBack\n");
    Navigator nav;
    const SceneNode* village = nav.current();
    CHECK(nav.choose(0, false));             // Forge
    const SceneNode* forge = nav.current();
    CHECK(forge->id == SC_FORGE);
    CHECK(nav.choose(0, false));             // Forest
    CHECK(nav.current()->id == SC_FOREST);
    CHECK(nav.depth() == 2);

    CHECK(nav.goBack());
    CHECK(nav.current() == forge);           // the very same node, not a copy
    CHECK(nav.depth() == 1);
    CHECK(nav.goBack());
    CHECK(nav.current() == village);
    CHECK(nav.depth() == 0);
    CHECK(!nav.goBack());                    // empty stack
    CHECK(nav.current() == village);

    // Going back and choosing again is possible (a different choice too).
    CHECK(nav.choose(1, false));             // Village -> Forest directly
    CHECK(nav.current()->id == SC_FOREST);
    CHECK(nav.depth() == 1);
}

static void testTreeNotGraph() {
    std::printf("shared scenes are separate nodes with the same id\n");
    Navigator nav;
    CHECK(nav.choose(0, false));             // Forge
    CHECK(nav.choose(0, false));             // Forest (copy 1, under the Forge)
    const SceneNode* forestViaForge = nav.current();
    CHECK(nav.goBack());
    CHECK(nav.goBack());
    CHECK(nav.choose(1, false));             // Forest (copy 2, under the Village)
    const SceneNode* forestViaVillage = nav.current();
    CHECK(forestViaForge != forestViaVillage);          // two nodes
    CHECK(forestViaForge->id == forestViaVillage->id);  // one scene id
    CHECK(forestViaVillage->id == SC_FOREST);
}

static void testEndingsAreDeadEnds() {
    std::printf("endings have no choices\n");
    Navigator nav;
    // Village -> Forest -> Hermit -> Gate -> Postern -> Ending 1
    int path[] = {1, 0, 0, 0, 0};
    CHECK(walk(nav, path, 5, true));
    CHECK(nav.current()->isEnding);
    CHECK(nav.current()->choiceCount == 0);
    int depth = nav.depth();
    for (int i = -1; i <= 3; ++i) CHECK(!nav.choose(i, true));
    CHECK(nav.depth() == depth);
    CHECK(nav.goBack());                     // Back works from an ending
    CHECK(nav.current()->id == SC_POSTERN);
}

static void testRoutes() {
    std::printf("routes from the guide\n");
    {   // Stealth: Village, Forest, Hermit, Gate, Postern, Steal quietly -> Ending 1
        Navigator nav;
        int p[] = {1, 0, 0, 0, 0};
        CHECK(walk(nav, p, 5, true));
        CHECK(nav.current()->id == SC_END_STEALTH);
        CHECK(nav.depth() == 5);
    }
    {   // Stealth with the Forge: one more step
        Navigator nav;
        int p[] = {0, 0, 0, 0, 0, 0};
        CHECK(walk(nav, p, 6, true));
        CHECK(nav.current()->id == SC_END_STEALTH);
        CHECK(nav.depth() == 6);
    }
    {   // Force: ... Gate, Storm the main gate, Duel, Seize the crystal -> Ending 2
        Navigator nav;
        // Forge(0) Forest(0) Hermit(0) Gate(0) Storm(1) Seize(0)
        int p[] = {0, 0, 0, 0, 1, 0};
        CHECK(walk(nav, p, 6, false));       // the key is not needed on this route
        CHECK(nav.current()->id == SC_END_FORCE);
    }
    {   // Mercy: ... Duel, Lower your weapon -> Ending 3
        Navigator nav;
        // Forest(1) Hermit(0) Gate(0) Storm(1) Spare him(1)
        int p[] = {1, 0, 0, 1, 1};
        CHECK(walk(nav, p, 5, true));
        CHECK(nav.current()->id == SC_END_MERCY);
    }
    {   // Postern, then Confront the Warden -> Duel -> Ending 3
        Navigator nav;
        int p[] = {1, 0, 0, 0, 1, 1};
        CHECK(walk(nav, p, 6, true));
        CHECK(nav.current()->id == SC_END_MERCY);
    }
    {   // No key: Forest, Stream, Gate, Storm, Duel (stealth route is closed)
        Navigator nav;
        int p[] = {1, 1, 0};                 // Forest, Stream, Gate
        CHECK(walk(nav, p, 3, false));
        CHECK(nav.current()->id == SC_GATE);
        CHECK(!nav.choose(0, false));        // Postern is closed
        CHECK(nav.choose(1, false));         // Storm the main gate
        CHECK(nav.current()->id == SC_DUEL);
        CHECK(nav.choose(0, false));
        CHECK(nav.current()->id == SC_END_FORCE);
    }
}

static void testExhaustive() {
    std::printf("exhaustive walk with choose/goBack\n");
    {   // With the key every scene is reachable: the whole tree.
        Navigator nav;
        const SceneNode* root = nav.current();
        int nodes = 0, leaves = 0, maxDepth = 0;
        explore(nav, true, nodes, leaves, maxDepth);
        CHECK(nodes == 44);
        CHECK(leaves == 20);
        CHECK(maxDepth + 1 == 8);            // 7 pushes = 8 levels = tree height
        CHECK(nav.current() == root);        // back at the start
        CHECK(nav.depth() == 0);
    }
    {   // Without the key the 4 Postern subtrees (5 nodes each) are closed.
        Navigator nav;
        int nodes = 0, leaves = 0, maxDepth = 0;
        explore(nav, false, nodes, leaves, maxDepth);
        CHECK(nodes == 44 - 4 * 5);          // 24
        CHECK(leaves == 20 - 4 * 3);         // 8
        CHECK(nav.depth() == 0);
    }
}

static void testRestartAndLeaks() {
    std::printf("restart and leaks\n");
    const int nodesBefore = SceneNode::liveNodes;
    const int linksBefore = PathStack::liveLinks;
    {
        Navigator nav;
        CHECK(SceneNode::liveNodes == nodesBefore + 44);
        CHECK(PathStack::liveLinks == linksBefore);

        int p[] = {1, 0, 0, 0, 1};
        CHECK(walk(nav, p, 5, true));
        CHECK(nav.depth() == 5);
        CHECK(PathStack::liveLinks == linksBefore + 5);

        nav.start();                         // new game in the middle of a run
        CHECK(nav.current()->id == SC_VILLAGE);
        CHECK(nav.depth() == 0);
        CHECK(SceneNode::liveNodes == nodesBefore + 44);   // old tree was deleted
        CHECK(PathStack::liveLinks == linksBefore);
        CHECK(nav.treeNodes() == 44);

        for (int i = 0; i < 50; ++i) nav.start();          // many restarts
        CHECK(SceneNode::liveNodes == nodesBefore + 44);
        CHECK(PathStack::liveLinks == linksBefore);

        // Walk down and back up: links come and go with the depth.
        int q[] = {0, 0, 0, 0};
        CHECK(walk(nav, q, 4, true));
        CHECK(PathStack::liveLinks == linksBefore + 4);
        for (int k = 0; k < 100 && nav.goBack(); ++k) {}   // bounded: a bug fails, not hangs
        CHECK(nav.depth() == 0);
        CHECK(PathStack::liveLinks == linksBefore);
    }
    CHECK(SceneNode::liveNodes == nodesBefore);            // tree destroyed: 0 leaked
    CHECK(PathStack::liveLinks == linksBefore);
}

int main() {
    std::printf("== Navigator tests ==\n");
    testStart();
    testChoiceAvailability();
    testInvalidChoiceChangesNothing();
    testBack();
    testTreeNotGraph();
    testEndingsAreDeadEnds();
    testRoutes();
    testExhaustive();
    testRestartAndLeaks();
    std::printf("\n%d checks, %d failed\n", g_checks, g_failed);
    std::printf(g_failed == 0 ? "ALL TESTS PASSED\n" : "SOME TESTS FAILED\n");
    return g_failed == 0 ? 0 : 1;
}
