// src/quest/quest-data.h - the quest titles, by quest id. Owner: D
#pragma once
#include "shared/types.h"

inline const char* questTitle(int id) {
    switch (id) {
        case QUEST_MAIN:     return "Recover the Dawn Crystal";
        case QUEST_WEAPON:   return "Find a weapon";
        case QUEST_FORTRESS: return "Find a way into the fortress";
        default:             return "Unknown quest";
    }
}
