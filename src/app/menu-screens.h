// src/app/menu-screens.h - Title, Ending and Game Over screens. Owner: D
// They only draw and report which button was clicked. They never change any game data.
// main.cpp draws ui::drawBackdrop() first, then calls the screen it needs.
#pragma once
#include <cmath>
#include <string>
#include "shared/types.h"
#include "shared/ui.h"

namespace menu {

// raylib only draws triangles whose corners go counter-clockwise on screen. This sorts the corners out.
inline void tri(Vector2 a, Vector2 b, Vector2 c, Color col) {
    float cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (cross > 0.0f) DrawTriangle(a, c, b, col);
    else              DrawTriangle(a, b, c, col);
}

// The Dawn Crystal, built from four triangles. fallen = true gives the dark, cracked one for Game Over.
inline void drawCrystal(float cx, float cy, float s, bool fallen) {
    float t = (float)GetTime();
    cy += fallen ? 0.0f : std::sin(t * 1.3f) * 6.0f;                 // it floats gently
    float pulse = 0.5f + 0.5f * std::sin(t * 1.8f);
    Color glow = fallen ? ui::COL_ENEMY : ui::COL_GOLD;
    DrawCircleGradient(Vector2{cx, cy + s * 0.2f}, s * (fallen ? 1.6f : 2.0f + 0.3f * pulse),
                       ColorAlpha(glow, fallen ? 0.18f : 0.30f), ColorAlpha(glow, 0.0f));

    Vector2 T = {cx, cy - s};
    Vector2 L = {cx - s * 0.62f, cy};
    Vector2 R = {cx + s * 0.62f, cy};
    Vector2 B = {cx, cy + s * 1.25f};
    Vector2 C = {cx, cy + s * 0.08f};                                // where the four facets meet
    tri(T, L, C, fallen ? Color{108, 112, 146, 255} : Color{255, 240, 200, 255});   // upper left catches the light
    tri(T, C, R, fallen ? Color{78, 82, 114, 255}   : Color{255, 205, 100, 255});
    tri(L, B, C, fallen ? Color{58, 60, 88, 255}    : Color{236, 150, 72, 255});
    tri(C, B, R, fallen ? Color{40, 42, 66, 255}    : Color{176, 84, 76, 255});

    Color edge = ColorAlpha(ui::COL_TEXT, fallen ? 0.25f : 0.55f);
    DrawLineEx(T, L, 1.5f, edge);  DrawLineEx(L, B, 1.5f, edge);
    DrawLineEx(B, R, 1.5f, edge);  DrawLineEx(R, T, 1.5f, edge);
    DrawLineEx(L, R, 1.0f, ColorAlpha(edge, 0.5f));

    if (fallen) {                                                    // a crack from top to bottom
        Vector2 p1 = {cx + s * 0.12f, cy - s * 0.45f};
        Vector2 p2 = {cx - s * 0.10f, cy + s * 0.15f};
        Vector2 p3 = {cx + s * 0.14f, cy + s * 0.70f};
        Color crack = Color{10, 10, 24, 230};
        DrawLineEx(T, p1, 2.5f, crack);  DrawLineEx(p1, p2, 2.5f, crack);
        DrawLineEx(p2, p3, 2.5f, crack); DrawLineEx(p3, B, 2.5f, crack);
    }
}

// Splits text into lines that fit 'width'. Plain array, no STL. Returns how many lines were made.
inline int wrapLines(const std::string& str, float width, int size, std::string out[], int maxLines) {
    int n = 0;
    std::string line, word;
    for (size_t i = 0; i <= str.size(); ++i) {
        char c = (i < str.size()) ? str[i] : ' ';
        if (c == ' ' || c == '\n') {
            if (word.empty()) continue;
            std::string test = line.empty() ? word : line + " " + word;
            if (!line.empty() && ui::measure(test, size).x > width) {
                if (n < maxLines) out[n++] = line;
                line = word;
            } else {
                line = test;
            }
            word.clear();
        } else {
            word += c;
        }
    }
    if (!line.empty() && n < maxLines) out[n++] = line;
    return n;
}

// Wrapped text with every line centred in the box. Returns the y position after the last line.
inline float drawWrappedCentered(const std::string& str, Rectangle box, int size, Color color) {
    std::string lines[14];
    int n = wrapLines(str, box.width, size, lines, 14);
    float lineH = size * 1.5f;
    for (int i = 0; i < n; ++i) {
        float w = ui::measure(lines[i], size).x;
        ui::text(lines[i], box.x + (box.width - w) * 0.5f, box.y + i * lineH, size, color);
    }
    return box.y + n * lineH;
}

// Big text with a slowly pulsing glow in the colour you choose. It uses the body font, because that one is easy to read.
inline void glowText(const std::string& s, float centerX, float y, int size, Color glow) {
    Vector2 m = ui::measure(s, size);
    float x = centerX - m.x * 0.5f;
    float pulse = 0.18f + 0.08f * std::sin((float)GetTime() * 1.6f);
    for (int i = 0; i < 8; ++i) {
        float a = (float)i * 0.7853982f;
        DrawTextEx(ui::bodyFont(), s.c_str(), Vector2{x + std::cos(a) * 4.0f, y + std::sin(a) * 4.0f},
                   (float)size, ui::spacing(size), ColorAlpha(glow, pulse));
    }
    DrawTextEx(ui::bodyFont(), s.c_str(), Vector2{x, y}, (float)size, ui::spacing(size), ui::COL_TEXT);
}

}  // namespace menu

// ---------------------------------------------------------------------------------------------
// Title screen (use the full canvas as 'area').
// Returns 0 = New Game, 1 = Codex, 2 = Exit, -1 = nothing clicked.
inline int drawTitleScreen(Rectangle area) {
    float cx = area.x + area.width * 0.5f;
    menu::glowText("Echoes of Eldoria", cx, area.y + 70, 96, ui::COL_GOLD);
    ui::textCentered("A tale of choices, battles and one stolen dawn.",
                     Rectangle{area.x, area.y + 178, area.width, 34}, ui::FONT_BODY + 4, ui::COL_DIM);
    menu::drawCrystal(cx, area.y + 310, 58, false);

    static const char* labels[3] = {"New Game", "Codex", "Exit"};
    static const char* hints[3]  = {"Begin the journey.", "Read about everything you have discovered.", "Leave Eldoria."};
    int result = -1;
    int hovered = -1;
    Vector2 mouse = GetMousePosition();
    for (int i = 0; i < 3; ++i) {
        Rectangle r = {cx - 170, area.y + 408 + i * 68.0f, 340, 54};
        if (CheckCollisionPointRec(mouse, r)) hovered = i;
        if (ui::button(r, labels[i])) result = i;
    }
    if (hovered >= 0)                                                // a short hint for the button under the mouse
        ui::textCentered(hints[hovered], Rectangle{area.x, area.y + 616, area.width, 30}, ui::FONT_BODY, ui::COL_GOLD);

    ui::textCentered("CSC211 Data Structures project   |   C++ with raylib and our own seven data structures",
                     Rectangle{area.x, area.y + area.height - 40, area.width, 24}, ui::FONT_SMALL, ui::COL_DIM);
    return result;
}

// Ending screen (use ui::MAIN_AREA as 'area'). The ending title and text come from the story node.
// Returns 0 = Play again, 1 = Codex, 2 = Back, -1 = nothing clicked.
inline int drawEndingScreen(const SceneNode& node, Rectangle area) {
    ui::drawPanel(area);
    float cx = area.x + area.width * 0.5f;
    menu::drawCrystal(cx, area.y + 78, 30, false);
    menu::glowText(node.title, cx, area.y + 128, 46, ui::COL_GOLD);
    menu::drawWrappedCentered(node.text, Rectangle{area.x + 70, area.y + 204, area.width - 140, 130}, 24, ui::COL_TEXT);

    // "THE END" with a fading gold line on each side
    float ey = area.y + 330;
    ui::textCentered("THE END", Rectangle{cx - 100, ey, 200, 36}, 26, ui::COL_GOLD);
    DrawRectangleGradientH((int)(cx - 260), (int)(ey + 17), 150, 2, ColorAlpha(ui::COL_GOLD, 0.0f), ColorAlpha(ui::COL_GOLD, 0.9f));
    DrawRectangleGradientH((int)(cx + 110), (int)(ey + 17), 150, 2, ColorAlpha(ui::COL_GOLD, 0.9f), ColorAlpha(ui::COL_GOLD, 0.0f));

    static const char* labels[3] = {"Play again", "Codex", "Back"};
    int result = -1;
    float bw = 250, gap = 20;
    float x0 = area.x + (area.width - (3 * bw + 2 * gap)) * 0.5f;
    for (int i = 0; i < 3; ++i) {
        if (ui::button(Rectangle{x0 + i * (bw + gap), area.y + area.height - 78, bw, 52}, labels[i])) result = i;
    }
    return result;
}

// Game Over screen (use the full canvas as 'area').
// Returns 0 = Retry, 1 = Exit, -1 = nothing clicked.
inline int drawGameOverScreen(Rectangle area) {
    // the world turns dark red; the red fades out at the left and right edges, so it blends with the side bars
    Color red  = ColorAlpha(Color{36, 0, 12, 255}, 0.55f);
    Color none = ColorAlpha(Color{36, 0, 12, 255}, 0.0f);
    float fade = area.width * 0.18f;
    DrawRectangleGradientH((int)area.x, (int)area.y, (int)fade, (int)area.height, none, red);
    DrawRectangle((int)(area.x + fade), (int)area.y, (int)(area.width - 2 * fade), (int)area.height, red);
    DrawRectangleGradientH((int)(area.x + area.width - fade), (int)area.y, (int)fade, (int)area.height, red, none);
    float cx = area.x + area.width * 0.5f;
    menu::drawCrystal(cx, area.y + 215, 50, true);
    menu::glowText("You Have Fallen", cx, area.y + 296, 84, ui::COL_ENEMY);
    ui::textCentered("The valley will wait for another hero.",
                     Rectangle{area.x, area.y + 405, area.width, 34}, ui::FONT_BODY + 4, ui::COL_DIM);

    static const char* labels[2] = {"Try again", "Exit"};
    int result = -1;
    for (int i = 0; i < 2; ++i) {
        if (ui::button(Rectangle{cx - 170, area.y + 470 + i * 70.0f, 340, 54}, labels[i])) result = i;
    }
    return result;
}
