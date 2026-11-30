// tests/test-quest-list.cpp - console test for QuestList. Run: make test-quest-list
#include <iostream>
#include "quest/quest-list.h"

static int failures = 0;
#define CHECK(cond) do { if (!(cond)) { std::cout << "FAIL line " << __LINE__ << ": " #cond "\n"; ++failures; } } while (0)

int main() {
    QuestList q;

    // empty list
    CHECK(q.count() == 0);
    CHECK(q.getAt(0) == nullptr);
    CHECK(!q.hasQuest(1));
    CHECK(!q.completeQuest(1));

    // add three quests (pushBack keeps the order)
    q.addQuest(1, "Recover the Dawn Crystal");
    q.addQuest(2, "Find a weapon");
    q.addQuest(3, "Find a way into the fortress");
    CHECK(q.count() == 3);
    CHECK(q.getAt(0)->id == 1);
    CHECK(q.getAt(1)->id == 2);
    CHECK(q.getAt(2)->id == 3);
    CHECK(q.getAt(2)->title == "Find a way into the fortress");
    CHECK(q.getAt(3) == nullptr);
    CHECK(q.getAt(-1) == nullptr);
    CHECK(q.hasQuest(2));

    // remove the MIDDLE quest
    CHECK(q.completeQuest(2));
    CHECK(q.count() == 2);
    CHECK(!q.hasQuest(2));
    CHECK(q.getAt(0)->id == 1 && q.getAt(1)->id == 3);

    // remove the TAIL quest, then add again (the tail pointer must have moved back)
    CHECK(q.completeQuest(3));
    CHECK(q.count() == 1);
    q.addQuest(4, "New quest");
    CHECK(q.count() == 2);
    CHECK(q.getAt(0)->id == 1 && q.getAt(1)->id == 4);

    // remove the HEAD quest
    CHECK(q.completeQuest(1));
    CHECK(q.count() == 1);
    CHECK(q.getAt(0)->id == 4);

    // remove the only quest (head and tail at the same time), then add again
    CHECK(q.completeQuest(4));
    CHECK(q.count() == 0);
    CHECK(q.getAt(0) == nullptr);
    q.addQuest(5, "After empty");
    CHECK(q.count() == 1 && q.getAt(0)->id == 5);

    // removing something that is not there changes nothing
    CHECK(!q.completeQuest(99));
    CHECK(q.count() == 1);

    // clear
    q.addQuest(6, "x");
    q.clear();
    CHECK(q.count() == 0);
    CHECK(q.getAt(0) == nullptr);

    if (failures == 0) std::cout << "All QuestList tests passed.\n";
    else std::cout << failures << " test(s) FAILED.\n";
    return failures == 0 ? 0 : 1;
}
