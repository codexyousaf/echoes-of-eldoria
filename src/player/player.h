
#pragma once
#include "../shared/balance.h"
#include "inventory.h"
#include "message-queue.h"
#include "item-data.h"

class Player {

private:
    
int currentHp = balance::PLAYER_MAX_HP;
int maximumHp = balance::PLAYER_MAX_HP;
int playerGold = 0;
Inventory bag;
MessageQueue messageLog;

public:

// Resets the player for a new game.
void reset() {

 currentHp = maximumHp;
 playerGold = 0;
 bag.clear();
 messageLog.clear();
    }

// Returns the player's current HP.
int hp() const {
    return currentHp;
    }

// Returns the maximum HP.
int maxHp() const {
    return maximumHp;
    }

 // Returns the player's gold.
int gold() const {
    return playerGold;
    }

// Heals the player without exceeding maximum HP.
void heal(int amount) {
    setHp(currentHp + amount);
    }

// Sets HP within the range of 0 to maximum HP.
void setHp(int hp) {
    if (hp < 0) {
         currentHp = 0;
        } 
    else if (hp > maximumHp) {
        currentHp = maximumHp;
        } 
    else {
        currentHp = hp;
        }
    }

// Adds gold to the player's total.
void addGold(int g) {
    playerGold += g;
    }

// Looks up an item by name and adds it to the inventory.
bool giveItem(const string& name) {
    Item item = getItemData(name);

    if (item.name == "") {
         return false;
        }

    return bag.addItem(item);
    }

// Checks whether the player owns an item.
bool hasItem(const string& name) const {
    return bag.hasItem(name);
    }

// Counts the healing potions in the inventory.
int potionCount() const {
    int total = 0;

    for (int i = 0; i < bag.count(); i++) {
        
        const Item* item = bag.getAt(i);

        if (item->type == "potion") {
          total++;
            }
        }

    return total;
    }

// Calculates the total bonus damage from weapons.
int bonusDamage() const {
    int bonus = 0;

    for (int i = 0; i < bag.count(); i++) {
        const Item* item = bag.getAt(i);

        if (item->type == "weapon") {
            bonus += item->value;
            }
        }

    return bonus;
    }

// Removes the specified number of potions.
void consumePotions(int n) {
    int consumed = 0;

    while (consumed < n) {
        bool found = false;

        for (int i = 0; i < bag.count(); i++) {
            const Item* item = bag.getAt(i);

            if (item->type == "potion") {
                bag.removeItem(item->name);
                consumed++;
                found = true;
                break;
                }
            }

        if (!found) {
            break;
            }
        }
    }

// Adds a message to the message queue.
void log(const string& msg) {
    messageLog.enqueue(msg);
    }

// Provides read-only access to the inventory.
const Inventory& inventory() const {
    return bag;
    }

// Provides read-only access to the message queue.
const MessageQueue& messages() const {
    return messageLog;
    }
};
