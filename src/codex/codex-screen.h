// src/codex/codex-screen.h - codex screen, GUI only. Owner: C
#pragma once
#include "raylib.h"
#include "shared/ui.h"
#include "codex/codex.h"

// Draws the codex inside `area`. Returns true when Close was clicked.
// selected = index of the chosen entry in the A-Z list (-1 = none).
// It takes a const Codex&, so it can only draw and report clicks.
inline bool drawCodexScreen(const Codex& codex, int& selected, Rectangle area) {
    CodexEntry list[16];
    int n = codex.entries(list, 16);            // A to Z, from the BST in-order walk

    ui::drawPanel(area);
    ui::drawHeading("Codex", area.x + 24, area.y + 16);

    if (n == 0) {
        selected = -1;
        ui::text("Nothing discovered yet.", area.x + 24, area.y + 90,
                 ui::FONT_BODY, ui::COL_DIM);
    } else {
        // the list can shrink after clear(), so keep selected in range
        if (selected >= n) selected = n - 1;
        if (selected < -1) selected = -1;

        // ---- left column: one button per entry ----
        const float rowH = 44;
        const float gap = 8;
        const float listTop = area.y + 80;
        int maxRows = (int)((area.height - 80 - 70) / (rowH + gap));   // rows that fit
        int shown = (n < maxRows) ? n : maxRows;

        for (int i = 0; i < shown; ++i) {
            Rectangle row = {area.x + 24, listTop + i * (rowH + gap), 320, rowH};
            if (ui::button(row, list[i].name)) selected = i;
            if (i == selected) {                // gold outline on the chosen row
                DrawRectangleRoundedLinesEx(row, 0.2f, 8, 3.0f, ui::COL_GOLD);
            }
        }

        // ---- right column: details of the chosen entry ----
        float dx = area.x + 380;
        float dw = area.width - 380 - 24;

        if (selected >= 0) {
            const CodexEntry& e = list[selected];
            ui::drawHeading(e.name, dx, area.y + 80);
            ui::text("Type: " + e.kind, dx, area.y + 135,
                     ui::FONT_BODY, ui::COL_ARCANE);
            ui::drawWrappedText(e.description,
                                Rectangle{dx, area.y + 180, dw, 0},
                                ui::FONT_BODY, ui::COL_TEXT);
        } else {
            ui::text("Click an entry to read about it.", dx, area.y + 90,
                     ui::FONT_BODY, ui::COL_DIM);
        }
    }

    // ---- Close button, bottom right ----
    Rectangle closeBtn = {area.x + area.width - 164,
                          area.y + area.height - 60, 140, 44};
    return ui::button(closeBtn, "Close");
}