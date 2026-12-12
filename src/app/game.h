// src/app/game.h - Game: the glue that connects the four slices. Owner: D
// It is the only class that knows Player (A), Navigator (B), Battle and Codex (C) and QuestList (D).
// The slices never talk to each other: Game passes plain values between them.
// Plain C++, no GUI. It includes only the logic headers of the slices, never raylib.
#pragma once
#include <string>
#include "shared/types.h"
#include "player/player.h"
#include "story/navigator.h"
#include "battle/battle.h"
#include "codex/codex.h"
#include "quest/quest-list.h"
#include "quest/quest-data.h"

class Game {
public:
    Game() { newGame(); }

    // The Game owns the whole game state, so copying it is not allowed.
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    // ---------- what the GUI (main.cpp) calls ----------

    // Start again from the Village. Time O(n): the story tree is rebuilt (44 nodes).
    void newGame() {
        player_.reset();
        story_.start();
        codex_.clear();
        quests_.clear();
        for (int i = 0; i < MAX_SCENES; ++i) {       // Array: the one-time flags, indexed by scene id
            applied_[i] = false;
            cleared_[i] = false;
        }
        state_ = STORY;
        enterScene();                                // the Village starts the two quests
    }

    // Take choice number `index` of the current scene. Time O(1) plus the scene effects.
    // False if the game is not in STORY, the index is invalid, or the choice is locked (no Moon Key).
    bool makeChoice(int index) {
        if (state_ != STORY) return false;
        if (!story_.choose(index, player_.hasItem("Moon Key"))) return false;
        enterScene();
        return true;
    }

    // Back button. Only in STORY or ENDING, never during a battle. Time O(1).
    // It does not call enterScene(), so rewards and fights are never repeated.
    bool goBack() {
        if (state_ != STORY && state_ != ENDING) return false;
        if (!story_.goBack()) return false;
        state_ = story_.current()->isEnding ? ENDING : STORY;
        return true;
    }

    // One battle action. The enemy answers by itself inside Battle.
    void playerAttack() {
        if (state_ != BATTLE) return;
        battle_.playerAttack();
        if (battle_.result() != BATTLE_ONGOING) finishBattle();
    }
    void playerUsePotion() {
        if (state_ != BATTLE) return;
        battle_.playerUsePotion();
        if (battle_.result() != BATTLE_ONGOING) finishBattle();
    }

    // ---------- what the GUI reads (read-only) ----------
    GameState state() const { return state_; }
    const Player&    player() const { return player_; }
    const Navigator& story()  const { return story_; }
    const Battle&    battle() const { return battle_; }
    const Codex&     codex()  const { return codex_; }
    const QuestList& quests() const { return quests_; }

    // Extra helper for the story screen: does the player own the Moon Key?
    bool hasMoonKey() const { return player_.hasItem("Moon Key"); }

private:
    static const int MAX_SCENES = 12;        // scene ids 1 to 11

    Player    player_;                       // slice A
    Navigator story_;                        // slice B
    Battle    battle_;                       // slice C
    Codex     codex_;                        // slice C
    QuestList quests_;                       // slice D
    bool applied_[MAX_SCENES];               // effects of this scene id were already given
    bool cleared_[MAX_SCENES];               // the battle of this scene id was already won
    GameState state_ = STORY;

    // The player has just arrived in story_.current(): give the effects once, then start a battle,
    // or show an ending, or just continue the story.
    void enterScene() {
        const SceneNode* s = story_.current();
        int id = s->id;
        bool known = (id >= 0 && id < MAX_SCENES);

        if (known && !applied_[id]) {
            applied_[id] = true;                         // set first, so the effects run only once per scene id
            for (int i = 0; i < s->effectCount; ++i) applyEffect(s->effects[i]);
        }

        if (s->enemyId != ENEMY_NONE && !(known && cleared_[id])) {
            startBattle(s->enemyId);
        } else if (s->isEnding) {
            if (quests_.completeQuest(QUEST_MAIN))
                player_.log(std::string("Quest complete: ") + questTitle(QUEST_MAIN));
            player_.log("Ending: " + s->title);
            state_ = ENDING;
        } else {
            state_ = STORY;
        }
    }

    // One scene effect: it goes to the slice that owns that kind of thing.
    void applyEffect(const Effect& e) {
        switch (e.type) {
            case EFF_GIVE_ITEM:
                if (player_.giveItem(e.name)) {
                    codex_.discover(e.name);
                    player_.log("You got: " + e.name);
                } else {
                    player_.log("Your bag is full. You leave the " + e.name + " behind.");
                }
                break;
            case EFF_HEAL: {
                int before = player_.hp();
                player_.heal(e.value);
                player_.log("You rest and recover " + std::to_string(player_.hp() - before) + " HP.");
                break;
            }
            case EFF_START_QUEST:
                if (!quests_.hasQuest(e.value)) {
                    quests_.addQuest(e.value, questTitle(e.value));
                    player_.log(std::string("New quest: ") + questTitle(e.value));
                }
                break;
            case EFF_COMPLETE_QUEST:
                if (quests_.completeQuest(e.value))
                    player_.log(std::string("Quest complete: ") + questTitle(e.value));
                break;
            case EFF_DISCOVER:
                codex_.discover(e.name);
                break;
        }
    }

    // Battle gets plain numbers (a BattleSetup), never the Player itself.
    void startBattle(int enemyId) {
        BattleSetup b = { enemyId, player_.hp(), player_.maxHp(), player_.bonusDamage(), player_.potionCount() };
        battle_.start(b);
        codex_.discover(battle_.enemyName());
        player_.log(battle_.enemyName() + " blocks your way!");
        state_ = BATTLE;
    }

    // The battle is over: copy the results back to the Player.
    void finishBattle() {
        player_.setHp(battle_.playerHp());
        player_.consumePotions(battle_.potionsUsed());
        if (battle_.result() == BATTLE_WON) {
            int id = story_.current()->id;
            if (id >= 0 && id < MAX_SCENES) cleared_[id] = true;   // this fight never happens again
            player_.addGold(battle_.goldDrop());                   // once, because the fight never repeats
            player_.log(battle_.enemyName() + " is defeated.");
            if (battle_.goldDrop() > 0) player_.log("You find " + std::to_string(battle_.goldDrop()) + " gold.");
            state_ = STORY;
        } else {
            player_.log("You have fallen.");
            state_ = GAME_OVER;
        }
    }
};
