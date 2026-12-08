
#include <iostream>
#include <cassert>
#include "../src/player/player.h"

using namespace std;

int main() {
    Player player;

    // Test initial values
    assert(player.hp() == 60);
    assert(player.maxHp() == 60);
    assert(player.gold() == 0);

    // Test healing
    player.setHp(30);
    player.heal(20);
    assert(player.hp() == 50);

    // Test maximum HP limit
    player.heal(20);
    assert(player.hp() == 60);

    // Test HP lower limit
    player.setHp(-10);
    assert(player.hp() == 0);

    // Test gold
    player.addGold(15);
    assert(player.gold() == 15);

    // Test giving items
    assert(player.giveItem("Iron Sword"));
    assert(player.giveItem("Healing Potion"));
    assert(player.giveItem("Moon Key"));
    assert(!player.giveItem("Magic Wand"));

    // Test item checking
    assert(player.hasItem("Iron Sword"));
    assert(!player.hasItem("Magic Wand"));

    // Test potion count
    assert(player.potionCount() == 1);

    // Test bonus damage
    assert(player.bonusDamage() == 4);

    // Test consuming potions
    player.consumePotions(1);
    assert(player.potionCount() == 0);

    // Test message log
    player.log("Welcome to Eldoria");
    assert(player.messages().count() == 1);
    assert(player.messages().getAt(0) == "Welcome to Eldoria");

    // Test reset
    player.reset();
    assert(player.hp() == 60);
    assert(player.gold() == 0);
    assert(player.inventory().count() == 0);
    assert(player.messages().count() == 0);

    cout << "All player tests passed!" << endl;

    
}
