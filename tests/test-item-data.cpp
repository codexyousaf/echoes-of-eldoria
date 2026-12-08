
#include <iostream>
#include <cassert>
#include "../src/player/item-data.h"

using namespace std;

int main() {

    Item sword = getItemData("Iron Sword");
    assert(sword.name == "Iron Sword");
    assert(sword.type == "weapon");
    assert(sword.value == 4);

    Item potion = getItemData("Healing Potion");
    assert(potion.name == "Healing Potion");
    assert(potion.type == "potion");
    assert(potion.value == balance::POTION_HEAL);

    Item key = getItemData("Moon Key");
    assert(key.name == "Moon Key");
    assert(key.type == "key");
    assert(key.value == 0);

    Item unknown = getItemData("Magic Wand");
    assert(unknown.name == "");
    assert(unknown.type == "");
    assert(unknown.value == 0);

    cout << "All item data tests passed!" << endl;

    
}
