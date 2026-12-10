// tests/test-codex.cpp - console test for Codex. Owner: C
#include <cassert>
#include <iostream>
#include "codex/codex.h"

int main() {
    // 1. new codex is empty
    {
        Codex c;
        assert(c.count() == 0);
    }

    // TODO 2: discover("Moon Key") is true, count 1, same call again is false
    // TODO 3: discover("Dragon") is false, count unchanged
    // TODO 4: discover all 7, entries() comes out A to Z
    // TODO 5: "Ice Troll" has kind "monster" and a description
    // TODO 6: clear() then discover again works

    std::cout << "All Codex tests passed\n";
    return 0;
}