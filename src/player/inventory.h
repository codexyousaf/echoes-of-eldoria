#pragma once

#include "../shared/types.h"

class Inventory {
private:
 static const int MAX_ITEMS = 6;
 Item items[MAX_ITEMS];
 int itemCount = 0;
 
public:

// Adds an item if there is space. O(1)
bool addItem(const Item& it) {
  if (itemCount == MAX_ITEMS) {
     return false; 
     }
  
     items[itemCount] = it;
     itemCount++;
     return true;
    }

 // Removes the first item with the given name. O(n)
bool removeItem(const string& name) {
   for (int i = 0; i < itemCount; i++) {
      if (items[i].name == name) {
      // Shift the remaining items one position to the left.
        for (int j = i; j < itemCount - 1; j++) {
             items[j] = items[j + 1];
                }
        itemCount--;
        items[itemCount] = Item{};
        return true;
            
    }
       }

    return false;
    }

// Checks whether an item with this name exists. O(n)
bool hasItem(const string& name) const {
    for (int i = 0; i < itemCount; i++) {
         if (items[i].name == name) {
            return true;
            }
        }

    return false;
    }

// Returns the number of items currently stored. O(1)
 int count() const {
    return itemCount;
    }

// Returns the item at the given index, or nullptr if invalid. O(1)
const Item* getAt(int i) const {
    if (i < 0 || i >= itemCount) {
         return nullptr;
        }

    return &items[i];
    }

 // Removes all items from the inventory. O(1)
void clear() {
    for (int i = 0; i < itemCount; i++) {
         items[i] = Item{};
        }

    itemCount = 0;
    }
};
