// src/main.cpp - window loop and screen switching. Owner: D
// This is the only place that calls the draw functions of all four slices.
// The screens only report clicks; main.cpp turns them into calls on Game.
// No raygui is used anywhere (the buttons come from ui.h), so RAYGUI_IMPLEMENTATION is not needed.
#include "raylib.h"
#include "shared/ui.h"
#include "app/game.h"
#include "app/menu-screens.h"
#include "player/player-panel.h"
#include "story/story-screen.h"
#include "battle/battle-screen.h"
#include "codex/codex-screen.h"
#include "quest/quest-panel.h"

// Which page of the program we are on. GameState (in types.h) only knows the game itself,
// so the title page and the codex page are kept here and Game stays untouched.
enum Screen { SCREEN_TITLE, SCREEN_PLAY, SCREEN_CODEX };

// Top bar of the play screens: game name, a Menu button and the F11 hint. Returns true if Menu was clicked.
static bool drawTopBar() {
    ui::drawPanel(ui::TOP_BAR);
    ui::drawHeading("Echoes of Eldoria", ui::TOP_BAR.x + 18, ui::TOP_BAR.y + 7, 24);
    ui::textCentered("F11: full screen", Rectangle{760, 0, 340, 48}, ui::FONT_SMALL, ui::COL_DIM);
    return ui::button(Rectangle{1280 - 12 - 140, 7, 140, 34}, "Menu");
}

int main() {
    ui::init("Echoes of Eldoria");

    Game game;                                  // starts a new game in the Village
    Screen screen = SCREEN_TITLE;
    Screen codexFrom = SCREEN_TITLE;            // where the Close button of the codex returns to
    int codexSelected = -1;
    bool quit = false;                          // set by the Exit buttons, so the loop ends cleanly

    const Rectangle full = {0, 0, (float)ui::WIN_W, (float)ui::WIN_H};

    while (!quit && !WindowShouldClose()) {
        ui::begin();
        ui::drawBackdrop();

        switch (screen) {

        // ---------------- title ----------------
        case SCREEN_TITLE: {
            int c = drawTitleScreen(full);
            if (c == 0) {                       // New Game
                game.newGame();
                screen = SCREEN_PLAY;
            } else if (c == 1) {                // Codex
                codexFrom = SCREEN_TITLE;
                codexSelected = -1;
                screen = SCREEN_CODEX;
            } else if (c == 2) {                // Exit
                quit = true;
            }
            break;
        }

        // ---------------- codex (full canvas) ----------------
        case SCREEN_CODEX: {
            if (drawCodexScreen(game.codex(), codexSelected, full)) screen = codexFrom;
            break;
        }

        // ---------------- the game ----------------
        case SCREEN_PLAY: {
            if (game.state() == GAME_OVER) {    // Game Over uses the full canvas, no side panels
                int c = drawGameOverScreen(full);
                if (c == 0) game.newGame();     // Try again
                else if (c == 1) quit = true;   // Exit
                break;
            }

            // side panels (slice A and D) are always visible while playing
            drawPlayerPanel(game.player(), ui::PLAYER_AREA);
            drawQuestPanel(game.quests(), ui::QUEST_AREA);
            drawMessageLog(game.player(), ui::LOG_AREA);

            // main area depends on the game state (draw first, act on the click after)
            switch (game.state()) {
            case STORY: {
                StoryAction a = drawStoryScreen(game.story(), game.hasMoonKey(), ui::MAIN_AREA);
                if (a.choice >= 0) game.makeChoice(a.choice);
                else if (a.back) game.goBack();
                break;
            }
            case BATTLE: {
                BattleAction a = drawBattleScreen(game.battle(), ui::MAIN_AREA);
                if (a.attack) game.playerAttack();
                else if (a.potion) game.playerUsePotion();
                break;
            }
            case ENDING: {
                int c = drawEndingScreen(*game.story().current(), ui::MAIN_AREA);
                if (c == 0) {                   // Play again
                    game.newGame();
                } else if (c == 1) {            // Codex
                    codexFrom = SCREEN_PLAY;
                    codexSelected = -1;
                    screen = SCREEN_CODEX;
                } else if (c == 2) {            // Back to the last scene
                    game.goBack();
                }
                break;
            }
            case GAME_OVER:
                break;                          // handled above
            }

            if (screen == SCREEN_PLAY && drawTopBar()) screen = SCREEN_TITLE;   // Menu button
            break;
        }
        }

        ui::end();
    }

    ui::shutdown();                             // unloads fonts + canvas, then CloseWindow()
    return 0;
}