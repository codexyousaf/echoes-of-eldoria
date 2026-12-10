// demos/demo-codex.cpp - stand-alone window for the codex slice. Run: make demo-codex
#include "raylib.h"
#include "shared/ui.h"
#include "codex/codex.h"
#include "codex/codex-screen.h"

int main() {
    ui::init("demo-codex");

    Codex codex;
    int selected = -1;
    int next = 0;                      // which table entry to discover next

    while (!WindowShouldClose()) {
        ui::begin();
        ui::drawBackdrop();

        Rectangle area = {40, 30, 1200, 560};
        if (drawCodexScreen(codex, selected, area)) selected = -1;   // Close

        if (ui::button(Rectangle{40, 620, 280, 48}, "Discover next entry")) {
            if (next < CODEX_TABLE_SIZE) {
                codex.discover(codexTable()[next].name);
                next++;
            }
        }
        if (ui::button(Rectangle{340, 620, 180, 48}, "Clear")) {
            codex.clear();
            next = 0;
            selected = -1;
        }

        ui::end();
    }

    ui::shutdown();
    return 0;
}