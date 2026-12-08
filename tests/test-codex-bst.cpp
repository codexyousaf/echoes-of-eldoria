// tests/test-codex-bst.cpp - console test for CodexBST. Owner: C
#include <cassert>
#include <iostream>
#include "codex/codex-bst.h"

int main() {
    // 1. Empty tree defaults
    {
        CodexBST tree;
        assert(tree.count() == 0);
        assert(tree.height() == 0);
        assert(tree.find("Wolf") == nullptr);

        CodexEntry out[5];
        assert(tree.inOrder(out, 5) == 0);
    }

    // 2. Insert, find, and duplicate rejection
    {
        CodexBST tree;
        tree.insert({"Wolf", "monster", "A fierce forest predator."});
        tree.insert({"Moon Key", "item", "Unlocks the fortress gate."});
        tree.insert({"Wolf", "monster", "Duplicate entry should be ignored."});

        assert(tree.count() == 2);
        const CodexEntry* found = tree.find("Wolf");
        assert(found != nullptr);
        assert(found->kind == "monster");
        assert(found->description == "A fierce forest predator.");
        assert(tree.find("Troll") == nullptr);
    }

    // 3. In-order traversal returns entries sorted A-to-Z and respects max limit
    {
        CodexBST tree;
        tree.insert({"Warden", "monster", "Guardian of the keep."});
        tree.insert({"Apple", "item", "Restores small HP."});
        tree.insert({"Troll", "monster", "Heavy club attacker."});
        tree.insert({"Moon Key", "item", "Opens locked doors."});

        CodexEntry out[4];
        int n = tree.inOrder(out, 4);
        assert(n == 4);
        assert(out[0].name == "Apple");
        assert(out[1].name == "Moon Key");
        assert(out[2].name == "Troll");
        assert(out[3].name == "Warden");

        // Test buffer cap (max = 2)
        CodexEntry smallOut[2];
        assert(tree.inOrder(smallOut, 2) == 2);
        assert(smallOut[0].name == "Apple");
        assert(smallOut[1].name == "Moon Key");
    }

    // 4. Height calculation (balanced vs skewed)
    {
        CodexBST balanced;
        balanced.insert({"B", "item", ""});
        balanced.insert({"A", "item", ""});
        balanced.insert({"C", "item", ""});
        assert(balanced.height() == 2);

        CodexBST skewed;
        skewed.insert({"A", "item", ""});
        skewed.insert({"B", "item", ""});
        skewed.insert({"C", "item", ""});
        assert(skewed.height() == 3);
    }

    // 5. Clear resets tree completely and allows reuse
    {
        CodexBST tree;
        tree.insert({"Wolf", "monster", "Fast."});
        tree.insert({"Troll", "monster", "Strong."});
        tree.clear();

        assert(tree.count() == 0);
        assert(tree.height() == 0);
        assert(tree.find("Wolf") == nullptr);

        tree.insert({"Warden", "monster", "Boss."});
        assert(tree.count() == 1);
        assert(tree.find("Warden") != nullptr);
    }

    std::cout << "All 5 CodexBST tests passed\n";
    return 0;
}
