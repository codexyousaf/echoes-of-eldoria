// src/battle/enemy-data.h - the 3 enemies. Owner: C
#pragma once
#include <string>
#include "shared/types.h"

struct EnemyInfo {
    string name;
    int hp;
    int minDmg;
    int maxDmg;
    int gold;
};

// O(1): look up an enemy by id (ENEMY_WOLF, ENEMY_TROLL, ENEMY_WARDEN)
inline const EnemyInfo& getEnemy(int enemyId) {
    static const EnemyInfo table[3] = {
        { "Starving Wolf", 20, 2, 5, 5 },
        { "Ice Troll",     35, 4, 8, 10 },
        { "Shadow Warden", 45, 5, 9, 0 }
    };
    if (enemyId < 0 || enemyId > 2) return table[0];   // safe fallback
    return table[enemyId];
}