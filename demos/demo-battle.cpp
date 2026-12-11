// demos/demo-battle.cpp - stand-alone window for the battle slice. Run: make demo-battle
#include <cstdlib>
#include <ctime>
#include "raylib.h"
#include "shared/ui.h"
#include "shared/balance.h"
#include "battle/battle.h"
#include "battle/battle-screen.h"

int main() {
    ui::init("demo-battle");
    std::srand((unsigned)std::time(nullptr));

    Battle battle;
    bool hasSword = true;
    int potions = 2;
    int enemy = ENEMY_WOLF;

    // a fake player: full HP, sword and potions as set by the buttons
    auto startFight = [&]() {
        BattleSetup s = { enemy, balance::PLAYER_MAX_HP, balance::PLAYER_MAX_HP,
                          hasSword ? 4 : 0, potions };
        battle.start(s);
    };
    startFight();

    while (!WindowShouldClose()) {
        ui::begin();
        ui::drawBackdrop();

        BattleAction act = drawBattleScreen(battle, ui::MAIN_AREA);
        if (act.attack) battle.playerAttack();
        if (act.potion) battle.playerUsePotion();

        // test controls on the right side
        float x = 912, y = 70;
        if (ui::button(Rectangle{x, y,       356, 44}, "Wolf"))   { enemy = ENEMY_WOLF;   startFight(); }
        if (ui::button(Rectangle{x, y + 54,  356, 44}, "Troll"))  { enemy = ENEMY_TROLL;  startFight(); }
        if (ui::button(Rectangle{x, y + 108, 356, 44}, "Warden")) { enemy = ENEMY_WARDEN; startFight(); }
        if (ui::button(Rectangle{x, y + 180, 356, 44},
                       hasSword ? "Sword: yes" : "Sword: no")) { hasSword = !hasSword; startFight(); }
        if (ui::button(Rectangle{x, y + 234, 356, 44},
                       TextFormat("Potions: %d (click +1)", potions))) { potions = (potions + 1) % 4; startFight(); }
        if (ui::button(Rectangle{x, y + 306, 356, 44}, "Restart fight")) startFight();

        ui::end();
    }

    ui::shutdown();
    return 0;
}