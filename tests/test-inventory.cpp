
#include <iostream>
using namespace std;
#include <cassert>
#include "../src/player/inventory.h"

int main() {
    Inventory bag;

    Item sword = {"Iron Sword", "weapon", 4};
    Item potion = {"Healing Potion", "potion", 25};
    Item key = {"Moon Key", "key", 0};

    // Test adding items
    assert(bag.addItem(sword));
    assert(bag.addItem(potion));
    assert(bag.addItem(key));
    assert(bag.count() == 3);

    // Test searching
    assert(bag.hasItem("Moon Key"));
    assert(!bag.hasItem("Dawn Crystal"));

    // Test retrieving an item
    assert(bag.getAt(0)->name == "Iron Sword");
    assert(bag.getAt(10) == nullptr);

    // Test removing an item
    assert(bag.removeItem("Healing Potion"));
    assert(!bag.hasItem("Healing Potion"));
    assert(bag.count() == 2);

    // Test maximum capacity
    assert(bag.addItem(potion));
    assert(bag.addItem(sword));
    assert(bag.addItem(key));
    assert(bag.addItem(potion)); // 6 items
    assert(!bag.addItem(potion));
    assert(bag.count() == 6);

    // Test clearing
    bag.clear();
    assert(bag.count() == 0);
    assert(!bag.hasItem("Iron Sword"));

    cout<<"All inventory tests passed!"<<endl;
}
    
