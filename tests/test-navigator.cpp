// tests/test-navigator.cpp - console test for Navigator. Run: make test-navigator
#include <iostream>
#include "story/navigator.h"

static int failures = 0;
#define CHECK(cond) do { if (!(cond)) { ++failures; \
    std::cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } } while (0)

// Take choice i (with or without the key) and expect success, landing on scene `id`.
static bool go(Navigator& nav, int i, bool key, int id) {
    return nav.choose(i, key) && nav.current() && nav.current()->id == id;
}

int main() {
    CHECK(SceneNode::liveNodes == 0);
    {
        Navigator nav;

        // 1. Initial state
        CHECK(nav.current() != nullptr && nav.current()->id == 1);
        CHECK(nav.depth() == 0);
        CHECK(nav.treeNodes() == 44 && nav.treeHeight() == 8 && nav.treeLeaves() == 20);
        CHECK(SceneNode::liveNodes == 44);
        CHECK(!nav.goBack());                          // nothing to go back to
        CHECK(nav.depth() == 0 && nav.current()->id == 1);

        // 2. Invalid choice indexes change nothing
        const SceneNode* village = nav.current();
        CHECK(!nav.isChoiceAvailable(-1, true));
        CHECK(!nav.isChoiceAvailable(2, true));        // the Village has only 2 choices
        CHECK(!nav.isChoiceAvailable(3, true));
        CHECK(!nav.isChoiceAvailable(99, true));
        CHECK(!nav.choose(-1, true) && !nav.choose(2, true) && !nav.choose(99, true));
        CHECK(nav.current() == village && nav.depth() == 0);
        CHECK(nav.isChoiceAvailable(0, false) && nav.isChoiceAvailable(1, false));

        // 3. Stealth route WITH the key: Forge, Forest, Hermit, Gate, Postern, Ending 1
        CHECK(go(nav, 0, false, 2));                   // Forge
        CHECK(go(nav, 0, false, 3));                   // Forest
        CHECK(go(nav, 0, false, 4));                   // Hermit (gives the Moon Key in the game)
        CHECK(go(nav, 0, false, 6));                   // Gate
        CHECK(nav.depth() == 4);
        const SceneNode* gate = nav.current();
        CHECK(!nav.isChoiceAvailable(0, false));       // locked without the key
        CHECK(!nav.choose(0, false));
        CHECK(nav.current() == gate && nav.depth() == 4);   // refused choice changes nothing
        CHECK(nav.isChoiceAvailable(0, true));         // open with the key
        CHECK(nav.isChoiceAvailable(1, false));        // storming the gate never needs the key
        CHECK(go(nav, 0, true, 7));                    // Postern
        CHECK(go(nav, 0, true, 9));                    // Ending 1: The Silent Hero
        CHECK(nav.current()->isEnding && nav.depth() == 6);
        CHECK(!nav.isChoiceAvailable(0, true) && !nav.choose(0, true));   // ending: no choices
        CHECK(nav.depth() == 6);

        // 4. Back from the ending returns through the same scenes, same pointers
        CHECK(nav.goBack() && nav.current()->id == 7);
        CHECK(nav.goBack() && nav.current() == gate && nav.current()->id == 6);
        CHECK(nav.goBack() && nav.current()->id == 4);
        CHECK(nav.goBack() && nav.current()->id == 3);
        CHECK(nav.goBack() && nav.current()->id == 2);
        CHECK(nav.goBack() && nav.current() == village);
        CHECK(!nav.goBack());                          // stack empty again
        CHECK(nav.depth() == 0);
        CHECK(SceneNode::liveNodes == 44);             // going back never builds or deletes scenes

        // 5. Re-entering a scene after Back gives the SAME node (no rebuild)
        CHECK(go(nav, 0, false, 2));
        const SceneNode* forge1 = nav.current();
        CHECK(nav.goBack());
        CHECK(go(nav, 0, false, 2) && nav.current() == forge1);
        CHECK(nav.goBack() && nav.depth() == 0);

        // 6. No-key route: Forest, Stream, Gate, Storm the gate, Duel, then both endings
        CHECK(go(nav, 1, false, 3));                   // Forest (directly)
        CHECK(go(nav, 1, false, 5));                   // Quiet Stream
        CHECK(go(nav, 0, false, 6));                   // Gate
        CHECK(!nav.choose(0, false));                  // stealth route is closed
        CHECK(go(nav, 1, false, 8));                   // Duel
        CHECK(nav.depth() == 4);
        CHECK(go(nav, 0, false, 10));                  // Ending 2: Dawn Restored (force)
        CHECK(nav.goBack() && nav.current()->id == 8);
        CHECK(go(nav, 1, false, 11));                  // Ending 3: The Truth (mercy)
        CHECK(nav.current()->isEnding);

        // 7. Confront the Warden from the Postern also leads to a Duel (scene 8)
        CHECK(nav.goBack() && nav.goBack() && nav.goBack() && nav.goBack() && nav.goBack());
        CHECK(nav.current() == village && nav.depth() == 0);
        CHECK(go(nav, 1, false, 3) && go(nav, 0, false, 4) && go(nav, 0, false, 6));
        CHECK(go(nav, 0, true, 7) && go(nav, 1, true, 8));
        CHECK(nav.depth() == 5);

        // 8. start() builds a fresh story: depth 0, Village, no leak of the old tree
        nav.start();
        CHECK(nav.current()->id == 1 && nav.depth() == 0);
        CHECK(nav.current() != village);               // a brand-new tree
        CHECK(!nav.goBack());                          // the old trail is gone
        CHECK(SceneNode::liveNodes == 44);             // old 44 deleted, new 44 built
        CHECK(nav.treeNodes() == 44 && nav.treeHeight() == 8 && nav.treeLeaves() == 20);
        for (int i = 0; i < 5; ++i) nav.start();
        CHECK(SceneNode::liveNodes == 44);
    }
    // 9. Destructor deletes the tree: no node left alive
    CHECK(SceneNode::liveNodes == 0);

    // 10. Two navigators are independent
    {
        Navigator a, b;
        CHECK(SceneNode::liveNodes == 88);
        CHECK(a.choose(0, false));
        CHECK(a.current()->id == 2 && b.current()->id == 1);
        CHECK(a.depth() == 1 && b.depth() == 0);
    }
    CHECK(SceneNode::liveNodes == 0);

    if (failures == 0) std::cout << "test-navigator: ALL PASSED\n";
    else std::cout << "test-navigator: " << failures << " FAILED\n";
    return failures == 0 ? 0 : 1;
}
