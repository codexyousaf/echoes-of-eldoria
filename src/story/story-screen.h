// src/story/story-screen.h - the story screen: scene title, wrapped text, up to 3
// choice buttons (a locked one is greyed out), a Back button and the path length.
// Owner: B. GUI header: it DRAWS and REPORTS what the user clicked. It takes a
// const Navigator&, so it can never change the game. main.cpp decides what to do
// with the returned StoryAction (game.makeChoice / game.goBack).
// Includes only shared/ui.h and its own folder (independence rules 2 and 5).
// It uses ui::button, so RAYGUI_IMPLEMENTATION is not needed for this file.
#pragma once
#include <string>
#include "shared/ui.h"
#include "story/navigator.h"

// What the user clicked this frame (contract, section 4.9).
struct StoryAction {
    int  choice = -1;     // index of the clicked choice, -1 = none
    bool back   = false;  // true when Back was clicked
};

namespace storyscreen {

// ---------- layout constants (pixels on the 1280 x 720 canvas) ----------
const float PAD      = 24.0f;   // left and right margin inside the panel
const float TOP_Y    = 14.0f;   // heading starts this far below the panel top
const float TEXT_Y   = 66.0f;   // scene text starts this far below the panel top
const float CHOICE_H = 42.0f;   // height of one choice button
const float CHOICE_GAP = 8.0f;  // space between choice buttons
const float FOOTER_H = 40.0f;   // height of the Back button row
const float EDGE     = 12.0f;   // space between the footer and the panel bottom
const float BACK_W   = 140.0f;  // width of the Back button

struct Layout {
    Rectangle text;          // where the scene text may be drawn
    Rectangle choice[3];     // choice button i is always at the same place
    Rectangle back;          // Back button
    Rectangle path;          // "Path length" label
};

// Compute every rectangle from the area the glue gives us. Time O(1).
inline Layout makeLayout(Rectangle a) {
    Layout L;
    float footerY    = a.y + a.height - EDGE - FOOTER_H;
    float choicesH   = 3.0f * CHOICE_H + 2.0f * CHOICE_GAP;
    float choicesTop = footerY - 12.0f - choicesH;
    float textTop    = a.y + TEXT_Y;
    L.text = Rectangle{a.x + PAD, textTop, a.width - 2.0f * PAD, choicesTop - 10.0f - textTop};
    for (int i = 0; i < 3; ++i)
        L.choice[i] = Rectangle{a.x + PAD, choicesTop + (float)i * (CHOICE_H + CHOICE_GAP),
                                a.width - 2.0f * PAD, CHOICE_H};
    L.back = Rectangle{a.x + PAD, footerY, BACK_W, FOOTER_H};
    L.path = Rectangle{a.x + PAD + BACK_W + 16.0f, footerY, 320.0f, FOOTER_H};
    return L;
}

// Height that ui::drawWrappedText would use for this text, WITHOUT drawing it.
// Same line-breaking rule as ui::drawWrappedText, so the two always agree.
// Time O(n), n = number of characters.
inline float wrappedHeight(const std::string& str, float width, int fontSize) {
    float lineH = fontSize * 1.45f;
    int lines = 0;
    std::string line, word;
    for (size_t i = 0; i <= str.size(); ++i) {
        char c = (i < str.size()) ? str[i] : ' ';
        if (c == ' ' || c == '\n') {
            if (!word.empty()) {
                std::string test = line.empty() ? word : line + " " + word;
                if (!line.empty() && ui::measure(test, fontSize).x > width) {
                    ++lines;
                    line = word;
                } else {
                    line = test;
                }
                word.clear();
            }
            if (c == '\n' && !line.empty()) { ++lines; line.clear(); }
        } else {
            word += c;
        }
    }
    if (!line.empty()) ++lines;
    return (float)lines * lineH;
}

// Biggest font (22, 20 or 18) whose wrapped text fits into the box height.
// If even the smallest does not fit, the smallest is used. Time O(n).
inline int fitFontSize(const std::string& str, Rectangle box) {
    const int sizes[3] = {ui::FONT_BODY, 20, ui::FONT_SMALL};
    for (int i = 0; i < 3; ++i)
        if (wrappedHeight(str, box.width, sizes[i]) <= box.height) return sizes[i];
    return sizes[2];
}

// Biggest heading size (30, 26, 22 or 18) whose title fits into the given width.
// The title font is wide, so a long title (the third ending) shrinks a little.
inline int fitHeadingSize(const std::string& title, float width) {
    const int sizes[4] = {ui::FONT_TITLE, 26, 22, 18};
    for (int i = 0; i < 4; ++i)
        if (ui::measure(title, sizes[i], true).x <= width) return sizes[i];
    return sizes[3];
}

}  // namespace storyscreen

// Draw the story screen inside `area` and return what was clicked.
// hasMoonKey only decides which choices are greyed out (the Game passes
// player.hasItem("Moon Key")). Time O(n) per frame for wrapping the text (n < 400).
inline StoryAction drawStoryScreen(const Navigator& nav, bool hasMoonKey, Rectangle area) {
    StoryAction act;
    const SceneNode* s = nav.current();
    if (s == nullptr) return act;
    const storyscreen::Layout L = storyscreen::makeLayout(area);

    ui::drawPanel(area);
    ui::drawHeading(s->title, area.x + storyscreen::PAD, area.y + storyscreen::TOP_Y,
                    storyscreen::fitHeadingSize(s->title, area.width - 2.0f * storyscreen::PAD));

    int size = storyscreen::fitFontSize(s->text, L.text);
    ui::drawWrappedText(s->text, L.text, size, ui::COL_TEXT);

    for (int i = 0; i < s->choiceCount && i < 3; ++i) {
        bool ok = nav.isChoiceAvailable(i, hasMoonKey);
        if (ui::button(L.choice[i], s->choices[i].label, ok)) act.choice = i;
        if (!ok && s->choices[i].needsMoonKey) {          // small "locked" note at the left of the greyed button
            const std::string hint = "locked";
            Vector2 hm = ui::measure(hint, ui::FONT_SMALL);
            Vector2 lm = ui::measure(s->choices[i].label, ui::FONT_BODY);
            float hintRight = L.choice[i].x + 14.0f + hm.x;
            float labelLeft = L.choice[i].x + (L.choice[i].width - lm.x) * 0.5f;
            if (hintRight + 8.0f < labelLeft)               // never draw it on top of the label
                ui::text(hint, L.choice[i].x + 14.0f,
                         L.choice[i].y + (L.choice[i].height - hm.y) * 0.5f, ui::FONT_SMALL, ui::COL_DIM);
        }
    }

    if (ui::button(L.back, "Back", nav.depth() > 0)) act.back = true;

    const std::string pathText = "Path length: " + std::to_string(nav.depth());
    Vector2 pm = ui::measure(pathText, ui::FONT_BODY);
    ui::text(pathText, L.path.x, L.path.y + (L.path.height - pm.y) * 0.5f, ui::FONT_BODY, ui::COL_DIM);

    return act;
}
