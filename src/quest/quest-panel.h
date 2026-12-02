// src/quest/quest-panel.h - GUI of the quest log. Owner: D
// It only draws. It reads the QuestList and never changes it.
#pragma once
#include "shared/ui.h"
#include "quest/quest-list.h"

// Draws the quest log inside 'area' (the layout rectangle is ui::QUEST_AREA).
inline void drawQuestPanel(const QuestList& quests, Rectangle area) {
    ui::drawPanel(area);
    ui::drawHeading("Quests", area.x + 18, area.y + 10);

    if (quests.count() == 0) {
        ui::text("No active quests.", area.x + 18, area.y + 62, ui::FONT_BODY, ui::COL_DIM);
        return;
    }

    float y = area.y + 60;
    for (int i = 0; i < quests.count(); ++i) {
        const Quest* q = quests.getAt(i);          // traversal: O(n) per call, fine for at most 3 quests
        if (q == nullptr) break;
        DrawCircleV(Vector2{area.x + 26, y + 12}, 4.0f, ui::COL_GOLD);
        ui::text(q->title, area.x + 42, y, ui::FONT_BODY, ui::COL_TEXT);
        y += 32;
        if (y > area.y + area.height - 30) break;  // never draw outside the panel
    }
}
