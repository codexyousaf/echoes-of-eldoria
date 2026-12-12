// tests/test-balance.cpp - win rates per route, no GUI. Owner: C
// Run: g++ -std=c++17 -Wall -Wextra -g -Isrc tests/test-balance.cpp -o build/test-balance.exe
#include <cstdlib>
#include <ctime>
#include <iostream>
#include "battle/battle.h"

struct Route {
    const char* name;
    int  bonus;       // Iron Sword bonus (0 or 4)
    int  potions;     // Forge gives 1, Hermit gives 1
    bool stream;      // Quiet Stream heals 15 HP before the troll
};

// Fights one enemy with a simple strategy: drink a potion when HP is low.
// Updates hp and potions. Returns true if the player won.
bool fight(int enemyId, int& hp, int& potions, int bonus) {
    Battle b;
    BattleSetup s = { enemyId, hp, balance::PLAYER_MAX_HP, bonus, potions };
    b.start(s);

    int guard = 0;   // safety: a fight can never run forever
    while (b.result() == BATTLE_ONGOING && guard++ < 500) {
        if (b.playerHp() < 20 && b.potionsLeft() > 0) b.playerUsePotion();
        else b.playerAttack();
    }
    hp = b.playerHp();
    potions -= b.potionsUsed();
    return b.result() == BATTLE_WON;
}

int main() {
    std::srand(42);   // fixed seed: same numbers every run
    const int RUNS = 1000;

    Route routes[4] = {
        { "Forge + Hermit",   4, 2, false },
        { "Forge + Stream",   4, 1, true  },
        { "Hermit only",      0, 1, false },
        { "Skip both (hard)", 0, 0, true  }
    };

    std::cout << "Route               wolf   troll  warden\n";
    for (const Route& r : routes) {
        int wolfWins = 0, trollWins = 0, wardenWins = 0;

        for (int run = 0; run < RUNS; ++run) {
            int hp = balance::PLAYER_MAX_HP;
            int potions = r.potions;

            if (!fight(ENEMY_WOLF, hp, potions, r.bonus)) continue;
            ++wolfWins;

            if (r.stream) {                              // Quiet Stream heals 15
                hp += balance::STREAM_HEAL;
                if (hp > balance::PLAYER_MAX_HP) hp = balance::PLAYER_MAX_HP;
            }

            if (!fight(ENEMY_TROLL, hp, potions, r.bonus)) continue;
            ++trollWins;

            if (!fight(ENEMY_WARDEN, hp, potions, r.bonus)) continue;
            ++wardenWins;
        }

        std::cout << r.name;
        for (int pad = (int)std::string(r.name).size(); pad < 20; ++pad) std::cout << ' ';
        std::cout << wolfWins * 100 / RUNS << "%    "
                  << trollWins * 100 / RUNS << "%    "
                  << wardenWins * 100 / RUNS << "%\n";
    }
    return 0;
}