// src/codex/codex.h - the codex: BST + the description table. Owner: C
#pragma once
#include <string>
#include "shared/types.h"
#include "codex/codex-bst.h"
#include "codex/codex-data.h"

class Codex {
    CodexBST tree_;

public:
    // O(n) for the table lookup (n = 7) + O(h) for the tree.
    // Returns true only if the entry was new.
    bool discover(const string& name) {
        const CodexEntry* data = findCodexData(name);
        if (data == nullptr) return false;              // unknown name: ignore
        if (tree_.find(name) != nullptr) return false;  // already discovered
        tree_.insert(*data);                            // new: add with its description
        return true;
    }

    // O(n): fills out[] A to Z, returns how many
    int entries(CodexEntry out[], int max) const {
        return tree_.inOrder(out, max);
    }

    // O(1)
    int count() const { return tree_.count(); }

    // O(n)
    void clear() { tree_.clear(); }
};