// tests/test-game-console.cpp - plays the whole game through the Game class, with no GUI. Owner: D
// Run: make test-game
#include <cstdlib>
#include <iostream>
#include <string>
#include "app/game.h"

static int failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::cout << "  FAIL line " << __LINE__ << ": " #cond "\n"; ++failures; } } while (0)

// Fights the current battle until it ends. Drinks a potion when HP is low.
static void fight(Game& g, std::string seen[], int& seenCount) {
    if (seenCount < 5) seen[seenCount++] = g.battle().enemyName();
    while (g.state() == BATTLE) {
        if (g.battle().playerHp() < 22 && g.battle().potionsLeft() > 0) g.playerUsePotion();
        else g.playerAttack();
    }
}

// Takes the choices one by one. Returns 1 = reached the end of the route, 0 = the player died, -1 = a choice was refused.
static int walk(Game& g, const int choices[], int n, std::string seen[], int& seenCount) {
    for (int i = 0; i < n; ++i) {
        if (!g.makeChoice(choices[i])) return -1;
        if (g.state() == BATTLE) fight(g, seen, seenCount);
        if (g.state() == GAME_OVER) return 0;
    }
    return 1;
}

static bool contains(const std::string& s, const char* part) { return s.find(part) != std::string::npos; }

// Plays one route and tries again (up to 3000 times) if the player dies in a fight.
// expectEnding: part of the ending title. expectFights: names of the battles, in order.
static void route(const char* name, const int choices[], int n, const char* expectEnding,
                  int expectFights, int expectQuestsLeft, bool expectKey) {
    std::cout << "Route: " << name << "\n";
    Game g;
    std::string seen[5];
    int seenCount = 0;
    int result = 0;
    int tries = 0;
    while (result == 0 && tries < 3000) {
        g.newGame();
        seenCount = 0;
        result = walk(g, choices, n, seen, seenCount);
        ++tries;
    }
    CHECK(result == 1);
    if (result != 1) return;
    CHECK(g.state() == ENDING);
    CHECK(g.story().current()->isEnding);
    CHECK(contains(g.story().current()->title, expectEnding));
    CHECK(seenCount == expectFights);                          // every enemy appeared exactly once
    CHECK(g.quests().count() == expectQuestsLeft);             // the main quest is completed at an ending
    CHECK(!g.quests().hasQuest(QUEST_MAIN));
    CHECK(g.player().hasItem("Moon Key") == expectKey);
    CHECK(g.player().messages().count() <= 6);                 // the circular queue keeps at most 6
    // the codex is A to Z
    CodexEntry list[16];
    int c = g.codex().entries(list, 16);
    for (int i = 1; i < c; ++i) CHECK(list[i - 1].name < list[i].name);
    CHECK(g.codex().entries(list, 16) == g.codex().count());
    std::cout << "  ending: " << g.story().current()->title << ", tries: " << tries
              << ", gold: " << g.player().gold() << ", codex entries: " << c << "\n";
}

int main() {
    std::srand(12345);                                          // the same dice every run
    std::cout << "=== Game console test ===\n";

    // ---- the story tree ----
    {
        Game g;
        std::cout << "Story tree: " << g.story().treeNodes() << " nodes, height " << g.story().treeHeight()
                  << ", " << g.story().treeLeaves() << " leaves\n";
        CHECK(g.story().treeNodes() == 44);
        CHECK(g.story().treeHeight() == 8);
        CHECK(g.story().treeLeaves() == 20);
        CHECK(SceneNode::liveNodes == 44);
        CHECK(g.state() == STORY);
        CHECK(g.story().current()->id == 1);                    // the Village
        CHECK(g.quests().count() == 2);                         // two quests start in the Village
        g.newGame();
        CHECK(SceneNode::liveNodes == 44);                      // the old tree was deleted, not kept
    }
    CHECK(SceneNode::liveNodes == 0);                           // no leaks after the Game is destroyed
    CHECK(PathStack::liveLinks == 0);

    // ---- the routes (choice numbers: Village 0 Forge, 1 Forest; Forest 0 Hermit, 1 Stream; Gate 0 Postern, 1 Storm) ----
    {
        const int stealth[]       = {0, 0, 0, 0, 0, 0};         // Forge, Forest, Hermit, Gate, Postern, Steal quietly
        const int stealthNoForge[] = {1, 0, 0, 0, 0};           // Forest, Hermit, Gate, Postern, Steal quietly
        const int force[]         = {0, 0, 0, 0, 1, 0};         // ... Gate, Storm, Seize
        const int mercy[]         = {0, 0, 0, 0, 1, 1};         // ... Gate, Storm, Spare him
        const int posternDuel[]   = {0, 0, 0, 0, 0, 1, 1};      // ... Postern, Confront, Spare him
        const int noKey[]         = {1, 1, 0, 1, 0};            // Forest, Stream, Gate, Storm, Seize (no Forge, no Hermit)
        route("Stealth (Ending 1)",                 stealth,        6, "Silent Hero",  2, 0, true);
        route("Stealth without the Forge (Ending 1)", stealthNoForge, 5, "Silent Hero",  2, 1, true);   // Find a weapon stays open
        route("Force (Ending 2)",                   force,          6, "Dawn Restored", 3, 0, true);
        route("Mercy (Ending 3)",                   mercy,          6, "Truth Behind", 3, 0, true);
        route("Postern then Duel (Ending 3)",       posternDuel,    7, "Truth Behind", 3, 0, true);
        route("No key (Ending 2)",                  noKey,          5, "Dawn Restored", 3, 1, false);
    }

    // ---- the locked choice ----
    std::cout << "Locked choice\n";
    {
        Game g;
        std::string seen[5]; int sc = 0;
        int toGate[] = {1, 1, 0};                               // Forest, Stream, Gate (no Moon Key)
        int tries = 0, r = 0;
        while (r != 1 && tries < 3000) { g.newGame(); sc = 0; r = walk(g, toGate, 3, seen, sc); ++tries; }
        CHECK(r == 1);
        CHECK(g.state() == STORY);
        CHECK(g.story().current()->id == 6);
        CHECK(!g.story().isChoiceAvailable(0, g.hasMoonKey()));   // the Postern is locked
        CHECK(!g.makeChoice(0));                                  // and it really refuses
        CHECK(g.story().current()->id == 6);                      // nothing changed
        CHECK(!g.makeChoice(7));                                  // an invalid index is refused too
        CHECK(g.makeChoice(1));                                   // the main gate is open
    }

    // ---- Back never repeats rewards or fights ----
    std::cout << "Back button\n";
    {
        Game g;
        CHECK(!g.goBack());                                       // at the Village there is nothing to go back to
        CHECK(g.makeChoice(0));                                   // Forge
        CHECK(g.player().inventory().count() == 2);               // Iron Sword + Healing Potion
        CHECK(g.player().hasItem("Iron Sword"));
        CHECK(g.quests().count() == 1);                           // Find a weapon is completed
        CHECK(g.goBack());                                        // back to the Village
        CHECK(g.makeChoice(0));                                   // the Forge again
        CHECK(g.player().inventory().count() == 2);               // no second sword, no second potion
        CHECK(g.quests().count() == 1);
        CHECK(g.makeChoice(0));                                   // Forest: the wolf
        CHECK(g.state() == BATTLE);
        CHECK(!g.goBack());                                       // no Back during a battle
        CHECK(!g.makeChoice(0));                                  // and no choices either
        std::string seen[5]; int sc = 0;
        fight(g, seen, sc);
        if (g.state() == GAME_OVER) {
            std::cout << "  (the player died to the wolf, rest of this test skipped)\n";
        } else {
            int gold = g.player().gold();
            CHECK(gold == 5);                                     // the wolf drops 5 gold
            CHECK(g.goBack());                                    // Forge
            CHECK(g.goBack());                                    // Village
            CHECK(g.makeChoice(1));                               // the other Forest copy
            CHECK(g.state() == STORY);                            // the wolf does not come back
            CHECK(g.player().gold() == gold);                     // and no second gold
        }
    }

    // ---- Game Over and restart ----
    std::cout << "Game over and restart\n";
    {
        Game g;
        bool died = false;
        for (int attempt = 0; attempt < 300 && !died; ++attempt) {
            g.newGame();
            if (!g.makeChoice(1)) break;                          // Forest: the wolf
            while (g.state() == BATTLE) g.playerAttack();         // never drinks, no sword
            if (g.state() == GAME_OVER) { died = true; break; }
            if (!g.makeChoice(1)) break;                          // Stream
            if (!g.makeChoice(0)) break;                          // Gate: the troll
            while (g.state() == BATTLE) g.playerAttack();
            if (g.state() == GAME_OVER) { died = true; break; }
            if (!g.makeChoice(1)) break;                          // Storm the main gate: the Warden
            while (g.state() == BATTLE) g.playerAttack();
            if (g.state() == GAME_OVER) died = true;
        }
        CHECK(died);
        if (died) {
            CHECK(g.state() == GAME_OVER);
            CHECK(!g.makeChoice(0));                              // nothing works in Game Over
            CHECK(!g.goBack());
            g.newGame();                                          // restart
            CHECK(g.state() == STORY);
            CHECK(g.story().current()->id == 1);
            CHECK(g.player().hp() == g.player().maxHp());
            CHECK(g.player().gold() == 0);
            CHECK(g.player().inventory().count() == 0);
            CHECK(g.quests().count() == 2);
            CHECK(g.codex().count() == 0);
            CHECK(g.story().depth() == 0);
        }
    }
    CHECK(SceneNode::liveNodes == 0);

    if (failures == 0) std::cout << "\nAll Game tests passed.\n";
    else std::cout << "\n" << failures << " check(s) FAILED.\n";
    return failures == 0 ? 0 : 1;
}
