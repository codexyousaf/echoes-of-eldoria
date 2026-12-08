#pragma once
#include "../shared/types.h"
#include "../shared/balance.h"

// Returns the information of an item using its name.
inline Item getItemData(const string& name) {

 if (name == "Iron Sword") {
     return {"Iron Sword", "weapon", 4};
    }

if (name == "Healing Potion") {
    return {"Healing Potion", "potion", balance::POTION_HEAL};
    }

if (name == "Moon Key") {
    return {"Moon Key", "key", 0};
    }

// Return an empty item if the name is not found.
return {"", "", 0};
}
