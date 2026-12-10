// src/codex/codex-data.h - the 7 codex entries. Owner: C
#pragma once
#include <string>
#include "shared/types.h"

const int CODEX_TABLE_SIZE = 7;

inline const CodexEntry* codexTable() {
    static const CodexEntry table[CODEX_TABLE_SIZE] = {
        { "Iron Sword",     "item",    "A sturdy blade from Brannoch's forge. Adds 4 damage." },
        { "Healing Potion", "item",    "Restores some health when drunk in battle." },
        { "Moon Key",       "item",    "A silver key that opens the hidden postern of the fortress." },
        { "Dawn Crystal",   "item",    "The stolen crystal that brings the sunrise to Eldoria." },
        { "Starving Wolf",  "monster", "A thin, desperate wolf that guards the forest path." },
        { "Ice Troll",      "monster", "A frost-covered brute blocking the fortress road." },
        { "Shadow Warden",  "monster", "The keeper of the fortress, bound by a dark curse." }
    };
    return table;
}

// O(n), n = 7: find the description of a name, nullptr if it is unknown
inline const CodexEntry* findCodexData(const string& name) {
    const CodexEntry* t = codexTable();
    for (int i = 0; i < CODEX_TABLE_SIZE; ++i) {
        if (t[i].name == name) return &t[i];
    }
    return nullptr;
}