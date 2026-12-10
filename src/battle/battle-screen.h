// src/battle/battle-screen.h - battle screen, GUI only. Owner: C
#pragma once
#include "raylib.h"
#include "shared/ui.h"
#include "battle/battle.h"

// What the player clicked this frame. main.cpp decides what to do with it.
struct BattleAction {
    bool attack = false;
    bool potion = false;
};

// Draws the fight inside `area`. It takes a const Battle&, so it can only
// draw and report clicks, never change the battle.
inline BattleAction drawBattleScreen(const Battle& battle, Rectangle area) {
    BattleAction act;

    ui::drawPanel(area);
    ui::drawHeading(battle.enemyName(), area.x + 24, area.y + 16);

    // ---- enemy HP ----
    ui::text("Enemy", area.x + 24, area.y + 66, ui::FONT_BODY, ui::COL_TEXT);
    ui::drawBar(Rectangle{area.x + 24, area.y + 96, area.width - 48, 28},
                battle.enemyHp(), battle.enemyMaxHp(), ui::COL_ENEMY);

    // ---- player HP ----
    ui::text("You", area.x + 24, area.y + 136, ui::FONT_BODY, ui::COL_TEXT);
    ui::drawBar(Rectangle{area.x + 24, area.y + 166, area.width - 48, 28},
                battle.playerHp(), battle.playerMaxHp(), ui::COL_HP);

    // ---- turn order strip (the queue): first box = who acts next ----
    ui::text("Turn order", area.x + 24, area.y + 212, ui::FONT_BODY, ui::COL_TEXT);
    const BattleQueue& q = battle.turnOrder();
    for (int i = 0; i < q.size(); ++i) {
        int who = q.peekAt(i);                          // 0 = player, 1 = enemy
        Rectangle box = {area.x + 24 + i * 170, area.y + 244, 160, 36};
        DrawRectangleRounded(box, 0.3f, 8, ui::COL_BG);
        DrawRectangleRoundedLinesEx(box, 0.3f, 8,
                                    i == 0 ? 3.0f : 1.5f,
                                    i == 0 ? ui::COL_GOLD : ui::COL_BORDER);
        ui::textCentered(who == 0 ? std::string("You") : battle.enemyName(),
                         box, ui::FONT_SMALL, ui::COL_TEXT);
    }

    // ---- last 4 battle lines, oldest first ----
    for (int i = 0; i < battle.logCount(); ++i) {
        ui::text(battle.logAt(i), area.x + 24, area.y + 296 + i * 22,
                 ui::FONT_SMALL, ui::COL_DIM);
    }

    // ---- buttons (only usable while the fight is on) ----
    bool fighting = (battle.result() == BATTLE_ONGOING);
    Rectangle attackBtn = {area.x + 24,  area.y + area.height - 64, 200, 44};
    Rectangle potionBtn = {area.x + 244, area.y + area.height - 64, 260, 44};

    if (ui::button(attackBtn, "Attack", fighting)) act.attack = true;

    bool canDrink = fighting && battle.potionsLeft() > 0;
    if (ui::button(potionBtn,
                   TextFormat("Use Potion (%d)", battle.potionsLeft()),
                   canDrink)) {
        act.potion = true;
    }

    // ---- result text ----
    if (battle.result() == BATTLE_WON) {
        ui::text("Victory!", area.x + 540, area.y + area.height - 58,
                 ui::FONT_TITLE, ui::COL_GOLD);
    } else if (battle.result() == BATTLE_LOST) {
        ui::text("Defeat...", area.x + 540, area.y + area.height - 58,
                 ui::FONT_TITLE, ui::COL_ENEMY);
    }

    return act;
}