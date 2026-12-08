
#pragma once

#include "player.h"
#include "../shared/ui.h"

// Draws the player's HP, gold and inventory.
inline void drawPlayerPanel(const Player& player, Rectangle area) {

    // Draw the main panel.
    ui::drawPanel(area);

    // Panel heading.
    ui::drawHeading("Player", area.x + 16, area.y + 12);

    // Display health.
    ui::text("Health", area.x + 16, area.y + 55,
             ui::FONT_BODY, ui::COL_TEXT);

    ui::drawBar(
        Rectangle{area.x + 16, area.y + 86, area.width - 32, 25},
        player.hp(),
        player.maxHp(),
        ui::COL_HP
    );

    // Display gold.
    ui::text(
        TextFormat("Gold: %d", player.gold()),
        area.x + 16, area.y + 122,
        ui::FONT_BODY, ui::COL_GOLD
    );

    // Inventory heading.
    ui::text("Inventory", area.x + 16, area.y + 155,
             ui::FONT_BODY, ui::COL_TEXT);

    // Draw six inventory slots in two rows.
    const Inventory& bag = player.inventory();

    const int SLOT_WIDTH = 96;
    const int SLOT_HEIGHT = 34;
    const int GAP = 8;

    for (int i = 0; i < 6; i++) {

        int row = i / 3;
        int col = i % 3;

        Rectangle slot = {
            area.x + 16 + col * (SLOT_WIDTH + GAP),
            area.y + 185 + row * (SLOT_HEIGHT + GAP),
            (float)SLOT_WIDTH,
            (float)SLOT_HEIGHT
        };

        // Draw the slot background.
        DrawRectangleRounded(slot, 0.12f, 8, ui::COL_BG);
        DrawRectangleRoundedLinesEx(slot, 0.12f, 8,
                                    1.5f, ui::COL_BORDER);

        // Display the item if this slot is occupied.
        const Item* item = bag.getAt(i);

        if (item != nullptr) {
            ui::textCentered(item->name, slot,
                             ui::FONT_SMALL, ui::COL_TEXT);
        } else {
            ui::textCentered("Empty", slot,
                             ui::FONT_SMALL, ui::COL_DIM);
        }
    }
}


// Draws the last six messages in the player's message queue.
inline void drawMessageLog(const Player& player, Rectangle area) {

    // Draw the message panel.
    ui::drawPanel(area);

    // Heading.
    ui::drawHeading("Adventure Log",
                    area.x + 16, area.y + 10);

    const MessageQueue& messages = player.messages();

    // Display messages from oldest to newest.
    for (int i = 0; i < messages.count(); i++) {

        ui::text(
            messages.getAt(i),
            area.x + 20,
            area.y + 52 + i * 21,
            ui::FONT_SMALL,
            ui::COL_TEXT
        );
    }
}
