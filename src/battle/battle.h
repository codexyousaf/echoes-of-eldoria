// src/battle/battle.h - turn-based battle logic. Owner: C
#pragma once
#include <cstdlib>
#include <string>
#include "shared/types.h"
#include "shared/balance.h"
#include "battle/battle-queue.h"
#include "battle/enemy-data.h"

// Everything a fight needs, as plain numbers (filled in by the glue).
struct BattleSetup {
    int enemyId;
    int playerHp;
    int playerMaxHp;
    int bonusDamage;    // from the Iron Sword (0 if none)
    int potions;        // Healing Potions in the bag
};

enum BattleResult { BATTLE_ONGOING, BATTLE_WON, BATTLE_LOST };

class Battle {
    BattleQueue turns_;          // turn order: front = who acts next (0 player, 1 enemy)

    string enemyName_;
    int enemyHp_ = 0;
    int enemyMaxHp_ = 0;
    int enemyMinDmg_ = 0;
    int enemyMaxDmg_ = 0;
    int gold_ = 0;

    int playerHp_ = 0;
    int playerMaxHp_ = 0;
    int bonusDamage_ = 0;
    int potions_ = 0;
    int potionsUsed_ = 0;

    BattleResult result_ = BATTLE_ONGOING;

    string log_[4];              // last 4 battle lines, 0 = oldest
    int logCount_ = 0;

    // random number from lo to hi (both included)
    int randRange(int lo, int hi) const {
        return lo + std::rand() % (hi - lo + 1);
    }

    // add a line to the log; when full, drop the oldest
    void addLog(const string& line) {
        if (logCount_ < 4) {
            log_[logCount_] = line;
            logCount_++;
        } else {
            for (int i = 0; i < 3; ++i) log_[i] = log_[i + 1];
            log_[3] = line;
        }
    }

    // the enemy hits the player
    void enemyTurn() {
        int dmg = randRange(enemyMinDmg_, enemyMaxDmg_);
        playerHp_ -= dmg;
        if (playerHp_ < 0) playerHp_ = 0;
        addLog(enemyName_ + " hits you for " + std::to_string(dmg) + ".");
        if (playerHp_ == 0) {
            result_ = BATTLE_LOST;
            addLog("You have fallen...");
        }
    }

    // the enemy's turn comes up in the queue, it acts, then goes to the back
    void enemyAnswers() {
        turns_.dequeue();        // enemy is at the front
        enemyTurn();
        turns_.enqueue(1);       // enemy waits at the back
    }

public:
    // O(1) plus emptying the queue (at most 2 nodes)
    void start(const BattleSetup& s) {
        const EnemyInfo& e = getEnemy(s.enemyId);
        enemyName_   = e.name;
        enemyHp_     = e.hp;
        enemyMaxHp_  = e.hp;
        enemyMinDmg_ = e.minDmg;
        enemyMaxDmg_ = e.maxDmg;
        gold_        = e.gold;

        playerHp_    = s.playerHp;
        playerMaxHp_ = s.playerMaxHp;
        bonusDamage_ = s.bonusDamage;
        potions_     = s.potions;
        potionsUsed_ = 0;
        result_      = BATTLE_ONGOING;
        logCount_    = 0;

        while (!turns_.isEmpty()) turns_.dequeue();   // clear old turns
        turns_.enqueue(0);       // player goes first
        turns_.enqueue(1);

        addLog(enemyName_ + " appears!");
    }

    // The player attacks, then the enemy answers if it is still alive.
    void playerAttack() {
        if (result_ != BATTLE_ONGOING) return;

        turns_.dequeue();        // player is at the front
        int dmg = randRange(balance::PLAYER_MIN_DMG, balance::PLAYER_MAX_DMG)
                  + bonusDamage_;
        enemyHp_ -= dmg;
        if (enemyHp_ < 0) enemyHp_ = 0;
        addLog("You hit " + enemyName_ + " for " + std::to_string(dmg) + ".");
        turns_.enqueue(0);       // player waits at the back

        if (enemyHp_ == 0) {
            result_ = BATTLE_WON;
            turns_.dequeue();    // enemy leaves the turn order
            addLog(enemyName_ + " is defeated!");
            return;
        }
        enemyAnswers();
    }

    // Drinking a potion uses the player's turn, so the enemy answers.
    void playerUsePotion() {
        if (result_ != BATTLE_ONGOING) return;
        if (potions_ - potionsUsed_ <= 0) {
            addLog("No potions left!");     // no turn is used
            return;
        }

        turns_.dequeue();        // player is at the front
        potionsUsed_++;
        playerHp_ += balance::POTION_HEAL;
        if (playerHp_ > playerMaxHp_) playerHp_ = playerMaxHp_;
        addLog("You drink a potion.");
        turns_.enqueue(0);

        enemyAnswers();
    }

    BattleResult result() const { return result_; }

    int playerHp() const { return playerHp_; }
    int playerMaxHp() const { return playerMaxHp_; }
    int enemyHp() const { return enemyHp_; }
    int enemyMaxHp() const { return enemyMaxHp_; }
    string enemyName() const { return enemyName_; }

    int potionsLeft() const { return potions_ - potionsUsed_; }
    int potionsUsed() const { return potionsUsed_; }
    int goldDrop() const { return gold_; }   // the glue adds it only after a win

    const BattleQueue& turnOrder() const { return turns_; }

    int logCount() const { return logCount_; }
    const string& logAt(int i) const { return log_[i]; }
};