// demos/demo-story.cpp - stand-alone window for the story slice. Run: make demo-story
// Owner: B. It shows the real story screen and a small control panel:
//   - a switch "Have Moon Key" (fake player: the locked Gate choice opens or closes)
//   - a Restart button (Navigator::start builds a fresh tree)
//   - the tree statistics (must be 44 nodes, height 8, 20 leaves) and the live-node counter.
// No raygui is used (the buttons come from ui.h), so RAYGUI_IMPLEMENTATION is not needed here.
#include <cstdio>
#include <string>
#include "raylib.h"
#include "shared/ui.h"
#include "story/navigator.h"
#include "story/story-screen.h"

int main() {
    ui::init("demo-story");

    Navigator nav;
    bool hasKey = false;      // fake player: does the player own the Moon Key?
    std::printf("Story tree: %d nodes, height %d, %d leaves (expected 44 / 8 / 20)\n",
                nav.treeNodes(), nav.treeHeight(), nav.treeLeaves());

    while (!WindowShouldClose()) {
        ui::begin();
        ui::drawBackdrop();

        // ---- the story screen: it only reports clicks, the demo moves the Navigator ----
        StoryAction act = drawStoryScreen(nav, hasKey, ui::MAIN_AREA);
        if (act.choice >= 0) nav.choose(act.choice, hasKey);
        if (act.back) nav.goBack();

        // ---- control panel (right, top) ----
        const Rectangle P = ui::PLAYER_AREA;
        ui::drawPanel(P);
        ui::drawHeading("Demo controls", P.x + 18, P.y + 14, 26);
        if (ui::button(Rectangle{P.x + 18, P.y + 74, P.width - 36, 48},
                       hasKey ? "Have Moon Key: YES" : "Have Moon Key: NO"))
            hasKey = !hasKey;
        if (ui::button(Rectangle{P.x + 18, P.y + 134, P.width - 36, 48}, "Restart story"))
            nav.start();
        ui::text("Moon Key opens the Gate shortcut.", P.x + 18, P.y + 196, ui::FONT_SMALL, ui::COL_DIM);

        // ---- statistics (right, bottom) ----
        const Rectangle Q = ui::QUEST_AREA;
        ui::drawPanel(Q);
        ui::drawHeading("Tree statistics", Q.x + 18, Q.y + 12, 22);
        const std::string lines[5] = {
            "Nodes: " + std::to_string(nav.treeNodes()) + "  (expected 44)",
            "Height: " + std::to_string(nav.treeHeight()) + "  (expected 8)",
            "Leaves: " + std::to_string(nav.treeLeaves()) + "  (expected 20)",
            "Live nodes: " + std::to_string(SceneNode::liveNodes),
            "Scene id: " + std::to_string(nav.current()->id) + "   Path: " + std::to_string(nav.depth())};
        for (int i = 0; i < 5; ++i)
            ui::text(lines[i], Q.x + 18, Q.y + 52 + (float)i * 26.0f, ui::FONT_SMALL, ui::COL_TEXT);

        // ---- help text (bottom) ----
        ui::drawPanel(ui::LOG_AREA);
        ui::drawWrappedText(
            "Click a choice to move through the story. Back returns to the previous scene. "
            "Switch the Moon Key on to open the Hidden Postern at the Fortress Gate. "
            "Try the routes: Stealth, Force, Mercy and No key. "
            "Statistics must read 44 / 8 / 20 and the live nodes must stay at 44 after Restart.",
            Rectangle{ui::LOG_AREA.x + 18, ui::LOG_AREA.y + 14, ui::LOG_AREA.width - 36, ui::LOG_AREA.height - 20},
            ui::FONT_BODY, ui::COL_DIM);

        ui::end();
    }

    ui::shutdown();
    return 0;
}
