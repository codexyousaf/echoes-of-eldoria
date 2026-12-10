
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#include "../src/player/player.h"
#include "../src/player/player-panel.h"
#include "../src/shared/ui.h"

int main() {

    // Create the game window.
    ui::init("Echoes of Eldoria - Player Demo");

    // Create a player.
    Player player;
    player.reset();
    player.log("Welcome to Eldoria!");

    int messageNumber = 1;

    // Main game loop.
    while (!WindowShouldClose()) {

        ui::begin();

        // Draw the background.
        ui::drawBackdrop();

        // Draw the player information.
        drawPlayerPanel(player, ui::PLAYER_AREA);

        // Draw the message log.
        drawMessageLog(player, ui::LOG_AREA);

        // Draw the controls heading.
        ui::drawPanel(ui::MAIN_AREA);
        ui::drawHeading("Player Controls",
                        ui::MAIN_AREA.x + 20,
                        ui::MAIN_AREA.y + 20);

        // Button positions.
        float x = ui::MAIN_AREA.x + 30;
        float y = ui::MAIN_AREA.y + 100;
        float w = 240;
        float h = 48;
        float gap = 16;

        // Give Iron Sword.
        if (ui::button(Rectangle{x, y, w, h},
                       "Give Iron Sword")) {

            if (player.giveItem("Iron Sword")) {
                player.log("You received an Iron Sword!");
            } else {
                player.log("Inventory full or item unavailable.");
            }
        }

        // Give Healing Potion.
        if (ui::button(Rectangle{x, y + (h + gap), w, h},
                       "Give Potion")) {

            if (player.giveItem("Healing Potion")) {
                player.log("You received a Healing Potion!");
            } else {
                player.log("Inventory full or item unavailable.");
            }
        }

        // Give Moon Key.
        if (ui::button(Rectangle{x, y + 2 * (h + gap), w, h},
                       "Give Moon Key")) {

            if (player.giveItem("Moon Key")) {
                player.log("You received the Moon Key!");
            } else {
                player.log("Inventory full or item unavailable.");
            }
        }

        // Take 10 damage.
        if (ui::button(Rectangle{x + 300, y, w, h},
                       "Take 10 Damage")) {

            player.setHp(player.hp() - 10);
            player.log("You took 10 damage!");
        }

        // Heal 15 HP.
        if (ui::button(Rectangle{x + 300, y + (h + gap), w, h},
                       "Heal 15")) {

            player.heal(15);
            player.log("You recovered 15 HP!");
        }

        // Add gold.
        if (ui::button(Rectangle{x + 300, y + 2 * (h + gap), w, h},
                       "Add Gold")) {

            player.addGold(10);
            player.log("You received 10 gold!");
        }

        // Add a message.
        if (ui::button(Rectangle{x, y + 3 * (h + gap), w, h},
                       "Add Message")) {

            player.log("Adventure message " +
                       std::to_string(messageNumber));

            messageNumber++;
        }

        ui::end();
    }

    // Close the game window.
    ui::shutdown();

    return 0;
}
