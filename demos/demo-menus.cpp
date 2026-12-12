// demos/demo-menus.cpp - stand-alone window for the menu screens. Run: make demo-menus
// Use the tabs at the top to switch screens. New Game on the title screen opens the game page.
#include "raylib.h"
#include "shared/ui.h"
#include "quest/quest-data.h"
#include "quest/quest-list.h"
#include "quest/quest-panel.h"
#include "app/menu-screens.h"

// The side panels that the real game shows next to the story and ending screens.
// Here they are stand-ins for the panels of the other slices.
static void drawSidePanels(int& hp, const QuestList& quests) {
    ui::drawPanel(ui::PLAYER_AREA);
    ui::drawHeading("Hero", ui::PLAYER_AREA.x + 18, ui::PLAYER_AREA.y + 10);
    ui::drawBar(Rectangle{ui::PLAYER_AREA.x + 18, ui::PLAYER_AREA.y + 62, 324, 28}, hp, 60, ui::COL_HP);
    ui::text("Gold: 5", ui::PLAYER_AREA.x + 18, ui::PLAYER_AREA.y + 102, ui::FONT_BODY, ui::COL_GOLD);
    if (ui::button(Rectangle{ui::PLAYER_AREA.x + 18, ui::PLAYER_AREA.y + 146, 156, 40}, "Take 10")) hp = (hp > 10) ? hp - 10 : 0;
    if (ui::button(Rectangle{ui::PLAYER_AREA.x + 186, ui::PLAYER_AREA.y + 146, 156, 40}, "Heal 10")) hp = (hp < 50) ? hp + 10 : 60;
    ui::text("Iron Sword, Healing Potion", ui::PLAYER_AREA.x + 18, ui::PLAYER_AREA.y + 204, ui::FONT_SMALL, ui::COL_DIM);

    drawQuestPanel(quests, ui::QUEST_AREA);

    ui::drawPanel(ui::LOG_AREA);
    ui::drawHeading("Log", ui::LOG_AREA.x + 18, ui::LOG_AREA.y + 8, 24);
    ui::text("You got: Iron Sword", ui::LOG_AREA.x + 22, ui::LOG_AREA.y + 46, ui::FONT_BODY, ui::COL_DIM);
    ui::text("You got: Healing Potion", ui::LOG_AREA.x + 22, ui::LOG_AREA.y + 74, ui::FONT_BODY, ui::COL_DIM);
    ui::text("Starving Wolf defeated.", ui::LOG_AREA.x + 22, ui::LOG_AREA.y + 102, ui::FONT_BODY, ui::COL_TEXT);
}

int main() {
    ui::init("demo-menus");

    // three fake ending nodes with the real ending texts (the story tree will provide them in the game)
    SceneNode* endings[3];
    for (int i = 0; i < 3; ++i) {
        endings[i] = new SceneNode();
        endings[i]->id = 9 + i;
        endings[i]->isEnding = true;
    }
    endings[0]->title = "The Silent Hero";
    endings[0]->text  = "You lift the crystal and the sky behind the windows turns gold. By the time the Warden notices, "
                        "you are gone. Dawn returns to Eldoria, and nobody learns how close it came to war.";
    endings[1]->title = "Dawn Restored";
    endings[1]->text  = "You raise the Dawn Crystal and light floods the hall, scattering the shadows. Eldoria cheers "
                        "as the sun climbs over the valley. The Warden is gone, and so is the threat.";
    endings[2]->title = "The Truth Behind the Shadow";
    endings[2]->text  = "The Warden kneels and his armour crumbles to dust. 'A curse bound me here. Only the crystal's "
                        "light could break it.' He hands you the Dawn Crystal himself, and together you carry the dawn home.";

    QuestList quests;
    quests.addQuest(QUEST_MAIN, questTitle(QUEST_MAIN));
    quests.addQuest(QUEST_WEAPON, questTitle(QUEST_WEAPON));
    int hp = 40;

    // pages: 0 title, 1 game, 2 to 4 endings, 5 game over
    int page = 0;
    const std::string idle = "Click a button to see what it reports.";
    std::string message = idle;
    static const char* tabs[6] = {"Title", "Game", "Ending 1", "Ending 2", "Ending 3", "Game over"};
    static const char* titleNames[3]  = {"New Game", "Codex", "Exit"};
    static const char* endingNames[3] = {"Play again", "Codex", "Back"};
    static const char* overNames[2]   = {"Try again", "Exit"};

    while (!WindowShouldClose()) {
        ui::begin();
        ui::drawBackdrop();

        Rectangle full = {0, 0, ui::WIN_W, ui::WIN_H};
        if (page == 0) {
            int c = drawTitleScreen(full);
            if (c >= 0) message = std::string("Clicked: ") + titleNames[c];
            if (c == 0) page = 1;                              // New Game opens the game page
        } else if (page == 1) {
            ui::drawPanel(ui::MAIN_AREA);
            float x = ui::MAIN_AREA.x + 22;
            float w = ui::MAIN_AREA.width - 44;
            ui::drawHeading("Village of Eldoria", x, ui::MAIN_AREA.y + 14);
            ui::drawWrappedText(
                "Dawn has not risen over Eldoria for three days. Someone stole the Dawn Crystal from the temple, "
                "and the valley sleeps under a grey sky. Elder Mira presses a worn map into your hand: "
                "'Only the fortress of the Shadow Warden could hide it. Choose your road, traveler.'",
                Rectangle{x, ui::MAIN_AREA.y + 70, w, 190}, ui::FONT_BODY + 2, ui::COL_TEXT);
            ui::button(Rectangle{x, ui::MAIN_AREA.y + 268, w, 46}, "Visit the blacksmith");
            ui::button(Rectangle{x, ui::MAIN_AREA.y + 324, w, 46}, "Enter the Whispering Forest");
            ui::button(Rectangle{x, ui::MAIN_AREA.y + 380, w, 46}, "Use the Moon Key on the hidden postern (locked)", false);
            ui::text("Esc: back to the title screen", x, ui::MAIN_AREA.y + ui::MAIN_AREA.height - 30, ui::FONT_SMALL, ui::COL_DIM);
            drawSidePanels(hp, quests);
            if (IsKeyPressed(KEY_ESCAPE)) page = 0;
        } else if (page <= 4) {
            drawSidePanels(hp, quests);                        // the ending sits in the main area, like in the game
            int c = drawEndingScreen(*endings[page - 2], ui::MAIN_AREA);
            if (c >= 0) message = std::string("Clicked: ") + endingNames[c];
        } else {
            int c = drawGameOverScreen(full);
            if (c >= 0) message = std::string("Clicked: ") + overNames[c];
        }

        // tabs on top of everything
        ui::drawPanel(ui::TOP_BAR);
        for (int i = 0; i < 6; ++i) {
            float x = 12 + i * 146.0f;
            if (ui::button(Rectangle{x, 7, 140, 34}, tabs[i])) {
                page = i;
                message = idle;
            }
            if (i == page) DrawRectangleRounded(Rectangle{x + 10, 43, 120, 3}, 1.0f, 4, ui::COL_GOLD);
        }
        ui::textCentered(message, Rectangle{890, 0, 380, 48}, ui::FONT_SMALL, ui::COL_ARCANE);

        ui::end();
    }

    for (int i = 0; i < 3; ++i) delete endings[i];
    ui::shutdown();
    return 0;
}
