// demos/demo-quest.cpp - stand-alone window for the quest slice. Run: make demo-quest
// Start and complete quests with the buttons and watch the quest panel change.
#include "raylib.h"
#include "shared/ui.h"
#include "quest/quest-data.h"
#include "quest/quest-list.h"
#include "quest/quest-panel.h"

int main() {
    ui::init("demo-quest");
    QuestList quests;
    const int ids[3] = { QUEST_MAIN, QUEST_WEAPON, QUEST_FORTRESS };

    // a tiny message log (newest first), like the one in the real game
    std::string logLines[4];
    int logCount = 0;
    auto say = [&](const std::string& msg) {
        for (int i = 3; i > 0; --i) logLines[i] = logLines[i - 1];
        logLines[0] = msg;
        if (logCount < 4) ++logCount;
    };
    say("Demo ready. Start a quest to begin.");

    while (!WindowShouldClose()) {
        ui::begin();
        ui::drawBackdrop(false);

        // ---------- top bar ----------
        ui::drawPanel(ui::TOP_BAR);
        ui::drawHeading("Echoes of Eldoria", 18, 8, 28);
        ui::textCentered("Quest slice demo    |    F11: full screen / window",
                         Rectangle{ui::WIN_W - 640.0f, 0, 622, ui::TOP_BAR.height}, ui::FONT_SMALL, ui::COL_DIM);

        // ---------- main area: the controls ----------
        ui::drawPanel(ui::MAIN_AREA);
        float x  = ui::MAIN_AREA.x + 22;
        float y0 = ui::MAIN_AREA.y;
        float colW = 410;
        float col2 = x + colW + 14;

        ui::drawHeading("Quest list demo", x, y0 + 14);
        ui::textCentered(TextFormat("Quests in the list: %d", quests.count()),
                         Rectangle{col2, y0 + 14, colW, 40}, ui::FONT_BODY, ui::COL_GOLD);
        ui::text("Start quests in order, then try removing the first, the middle and the last one.",
                 x, y0 + 64, ui::FONT_BODY, ui::COL_TEXT);

        ui::drawHeading("Start a quest", x, y0 + 112, 24);
        ui::drawHeading("Complete a quest", col2, y0 + 112, 24);

        for (int i = 0; i < 3; ++i) {
            float y = y0 + 156 + i * 66;
            std::string name = questTitle(ids[i]);
            bool inList = quests.hasQuest(ids[i]);
            if (ui::button(Rectangle{x, y, colW, 52}, name, !inList)) {
                quests.addQuest(ids[i], name);
                say("Started: " + name);
            }
            if (ui::button(Rectangle{col2, y, colW, 52}, name, inList)) {
                quests.completeQuest(ids[i]);
                say("Completed: " + name);
            }
        }
        if (ui::button(Rectangle{x + (colW * 2 + 14 - 300) * 0.5f, y0 + 372, 300, 52}, "Clear all", quests.count() > 0)) {
            quests.clear();
            say("Cleared all quests.");
        }

        // ---------- side: how to use ----------
        ui::drawPanel(ui::PLAYER_AREA);
        ui::drawHeading("How to use", ui::PLAYER_AREA.x + 18, ui::PLAYER_AREA.y + 10);
        ui::drawWrappedText("Start adds a quest at the end of the list. Complete removes it from anywhere: "
                            "the head, the middle or the tail. A button is greyed out when it cannot be used.",
                            Rectangle{ui::PLAYER_AREA.x + 18, ui::PLAYER_AREA.y + 62, ui::PLAYER_AREA.width - 36, 180},
                            ui::FONT_SMALL + 2, ui::COL_TEXT);

        // ---------- the real quest panel ----------
        drawQuestPanel(quests, ui::QUEST_AREA);

        // ---------- log ----------
        ui::drawPanel(ui::LOG_AREA);
        ui::drawHeading("Log", ui::LOG_AREA.x + 18, ui::LOG_AREA.y + 8, 24);
        for (int i = 0; i < logCount; ++i) {
            ui::text(logLines[i], ui::LOG_AREA.x + 22, ui::LOG_AREA.y + 46 + i * 28, ui::FONT_BODY,
                     i == 0 ? ui::COL_TEXT : ui::COL_DIM);
        }

        ui::end();
    }

    ui::shutdown();
    return 0;
}

