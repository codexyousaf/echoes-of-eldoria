# Array-Based Inventory System

## 1. Introduction

The Inventory system in Echoes of Eldoria uses a fixed-size array to store the items collected by the player throughout the game.

The inventory allows the player to collect weapons, potions, keys, and other useful objects. It has a maximum capacity of 6 items.

The implementation uses a simple array rather than STL containers such as vectors, following the project's data structure requirements.

## 2. Data Structure Used

**Array**

An array is a collection of elements stored in consecutive memory locations. Each element can be accessed using its index.

In our inventory system, an array of type `Item` is used to store the player's items.

The `Item` structure is defined in `types.h` and contains:

- `name`: Name of the item.
- `type`: Category of the item (weapon, potion, key).
- `value`: Numerical value associated with the item.

## 3. Class Design

The inventory is implemented using a class named `Inventory`.

It contains the following private members:

| Variable | Purpose |
|---|---|
| `MAX_ITEMS` | Defines the maximum inventory capacity (6). |
| `items[MAX_ITEMS]` | Array that stores the player's items. |
| `itemCount` | Keeps track of the number of currently stored items. |

The array has a fixed capacity, while `itemCount` helps distinguish occupied positions from empty positions.

## 4. Inventory Operations

### 4.1 Adding an Item – `addItem()`

This function adds a new item to the inventory if space is available.

**How it works:**

1. Checks whether the inventory is full.
2. If all six positions are occupied, it returns `false`.
3. Otherwise, it inserts the item at index `itemCount`.
4. Increments `itemCount`.
5. Returns `true` to indicate successful insertion.

**Time Complexity:** O(1)

### 4.2 Removing an Item – `removeItem()`

This function removes the first item matching the given name.

**How it works:**

1. Searches the occupied positions of the array.
2. Compares each item's name with the requested name.
3. When a match is found, the remaining items are shifted one position to the left.
4. Decreases `itemCount`.
5. Resets the last occupied position to an empty `Item`.
6. Returns `true`.

If the item is not found, the function returns `false`.

**Time Complexity:** O(n), because the function may need to search the entire inventory and shift multiple elements.

### 4.3 Searching for an Item – `hasItem()`

This function checks whether an item with a particular name exists in the inventory.

**How it works:**

1. Iterates through the occupied positions.
2. Compares each item's name with the requested name.
3. Returns `true` if a match is found.
4. Otherwise, returns `false`.

**Time Complexity:** O(n)

### 4.4 Counting Items – `count()`

Returns the current number of items stored in the inventory using `itemCount`.

**Time Complexity:** O(1)

### 4.5 Retrieving an Item – `getAt()`

This function retrieves an item using its array index.

**How it works:**

1. Checks whether the given index is valid.
2. If the index is negative or outside the occupied range, it returns `nullptr`.
3. Otherwise, it returns a pointer to the item at that index.

The function returns a pointer to a constant `Item`, meaning the retrieved item cannot be modified through this pointer.

**Time Complexity:** O(1)

### 4.6 Clearing the Inventory – `clear()`

This function removes all stored items.

**How it works:**

1. Loops through the currently occupied positions.
2. Resets each position to an empty `Item`.
3. Sets `itemCount` back to zero.

**Time Complexity:** O(1) for this implementation because the inventory has a fixed maximum capacity of six items.

## 5. Example of Inventory Usage

Consider the following items:

| Index | Item | Type |
|---|---|---|
| 0 | Iron Sword | Weapon |
| 1 | Healing Potion | Potion |
| 2 | Moon Key | Key |

The inventory count is 3.

If the Healing Potion is removed, the remaining elements shift to the left:

| Index | Item |
|---|---|
| 0 | Iron Sword |
| 1 | Moon Key |

The inventory count becomes 2.

## 6. Time Complexity Summary

| Operation | Time Complexity |
|---|---|
| `addItem()` | O(1) |
| `removeItem()` | O(n) |
| `hasItem()` | O(n) |
| `count()` | O(1) |
| `getAt()` | O(1) |
| `clear()` | O(1) |

Here, n represents the number of currently stored items.

## 7. Application in the Game

The inventory system allows the player to collect and manage items throughout the adventure.

For example:

- Weapons can be collected and used during battles.
- Healing potions can restore the player's health.
- Keys can unlock special story paths or locations.

The fixed-size array ensures that the player cannot carry more than six items at a time.

## 8. Advantages of This Implementation

- Simple and efficient implementation.
- Constant-time insertion when space is available.
- Direct access to items through array indices.
- Easy tracking of inventory capacity.
- Follows the project requirement of implementing data structures without STL containers.

## 9. Conclusion

The Inventory system demonstrates the practical application of arrays in C++.

It provides essential operations such as insertion, deletion, searching, retrieval, counting, and clearing. By using a fixed-size array, the system maintains a simple and predictable structure for managing the player's collected items.