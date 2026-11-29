// tests/test-story-tree.cpp - console test for StoryTree + story-data. Run: make test-story-tree
#include <iostream>
#include <string>
#include "story/story-tree.h"

static int failures = 0;
#define CHECK(cond) do { if (!(cond)) { ++failures; \
    std::cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } } while (0)

// Collect every node pointer (pre-order) into out[]. Plain array, no STL container.
static void collect(const SceneNode* n, const SceneNode* out[], int& count, int max) {
    if (n == nullptr || count >= max) return;
    out[count++] = n;
    for (int i = 0; i < n->choiceCount; ++i) collect(n->choices[i].next, out, count, max);
}

// Follow a list of choice indexes from the root; returns the final node (or nullptr).
static const SceneNode* walk(const SceneNode* root, const int path[], int len) {
    const SceneNode* cur = root;
    for (int i = 0; i < len && cur != nullptr; ++i) {
        if (path[i] < 0 || path[i] >= cur->choiceCount) return nullptr;
        cur = cur->choices[path[i]].next;
    }
    return cur;
}

int main() {
    CHECK(SceneNode::liveNodes == 0);
    {
        StoryTree tree;
        const SceneNode* root = tree.getRoot();

        // 1. The three statistics required by the guide
        CHECK(tree.nodeCount() == 44);
        CHECK(tree.height() == 8);
        CHECK(tree.leaves() == 20);
        CHECK(SceneNode::liveNodes == 44);          // exactly 44 nodes allocated

        // 2. Root
        CHECK(root != nullptr && root->id == 1 && root->title == "Village of Eldoria");
        CHECK(root->choiceCount == 2);

        // 3. It is a TRUE tree: every node appears once (no node has two parents)
        const SceneNode* all[64]; int n = 0;
        collect(root, all, n, 64);
        CHECK(n == 44);
        bool distinct = true;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) if (all[i] == all[j]) distinct = false;
        CHECK(distinct);

        // 4. Structure rules on every node
        int perId[12] = {0};
        bool rulesOk = true;
        for (int i = 0; i < n; ++i) {
            const SceneNode* s = all[i];
            if (s->id < 1 || s->id > 11) { rulesOk = false; continue; }
            ++perId[s->id];
            if (s->choiceCount > 3 || s->choiceCount < 0) rulesOk = false;      // max 3 children
            if (s->effectCount > 3) rulesOk = false;
            if (s->title.empty() || s->text.empty()) rulesOk = false;
            for (int c = 0; c < s->choiceCount; ++c)
                if (s->choices[c].next == nullptr || s->choices[c].label.empty()) rulesOk = false;
            if (s->isEnding != (s->choiceCount == 0)) rulesOk = false;          // endings = leaves
            bool locked = false;
            for (int c = 0; c < s->choiceCount; ++c) if (s->choices[c].needsMoonKey) locked = true;
            if (locked != (s->id == 6)) rulesOk = false;                         // only the Gate is locked
        }
        CHECK(rulesOk);

        // 5. How many copies of each scene (matches the table in section 1.4)
        CHECK(perId[1] == 1 && perId[2] == 1 && perId[3] == 2 && perId[4] == 2);
        CHECK(perId[5] == 2 && perId[6] == 4 && perId[7] == 4 && perId[8] == 8);
        CHECK(perId[9] == 4 && perId[10] == 8 && perId[11] == 8);

        // 6. The routes of the guide (choice indexes from the Village)
        const int stealth[] = {0, 0, 0, 0, 0, 0};   // Forge, Forest, Hermit, Gate, Postern, Steal
        const SceneNode* e1 = walk(root, stealth, 6);
        CHECK(e1 && e1->id == 9 && e1->isEnding);
        const int force[] = {0, 0, 0, 0, 1, 0};     // ... Gate, Storm, Seize
        const SceneNode* e2 = walk(root, force, 6);
        CHECK(e2 && e2->id == 10 && e2->isEnding);
        const int mercy[] = {0, 0, 0, 0, 1, 1};     // ... Gate, Storm, Spare him
        const SceneNode* e3 = walk(root, mercy, 6);
        CHECK(e3 && e3->id == 11 && e3->isEnding);
        const int nokey[] = {1, 1, 0, 1};           // Forest, Stream, Gate, Storm -> Duel
        const SceneNode* duel = walk(root, nokey, 4);
        CHECK(duel && duel->id == 8 && duel->enemyId == ENEMY_WARDEN);
        const int mid[] = {0, 0, 1, 0};             // Forge, Forest, Stream, Gate
        const SceneNode* gate = walk(root, mid, 4);
        CHECK(gate && gate->id == 6 && gate->choices[0].needsMoonKey && !gate->choices[1].needsMoonKey);
        CHECK(gate && gate->choices[0].next && gate->choices[0].next->id == 7);
        CHECK(gate && gate->choices[1].next && gate->choices[1].next->id == 8);

        // 7. Scene data from the contract table (section 4.5)
        const int toForge[] = {0};
        const SceneNode* forge = walk(root, toForge, 1);
        CHECK(forge && forge->id == 2 && forge->effectCount == 3);
        CHECK(forge && forge->effects[0].type == EFF_GIVE_ITEM && forge->effects[0].name == "Iron Sword");
        CHECK(forge && forge->effects[1].type == EFF_GIVE_ITEM && forge->effects[1].name == "Healing Potion");
        CHECK(forge && forge->effects[2].type == EFF_COMPLETE_QUEST && forge->effects[2].value == QUEST_WEAPON);
        CHECK(root->effectCount == 2 && root->effects[0].type == EFF_START_QUEST
              && root->effects[0].value == QUEST_MAIN && root->effects[1].value == QUEST_WEAPON);
        const int toForest[] = {1};
        const SceneNode* forest = walk(root, toForest, 1);
        CHECK(forest && forest->id == 3 && forest->enemyId == ENEMY_WOLF);
        CHECK(forest && forest->effects[0].type == EFF_START_QUEST && forest->effects[0].value == QUEST_FORTRESS);
        const int toHermit[] = {1, 0};
        const SceneNode* hermit = walk(root, toHermit, 2);
        CHECK(hermit && hermit->id == 4 && hermit->effectCount == 2 && hermit->effects[0].name == "Moon Key");
        const int toStream[] = {1, 1};
        const SceneNode* stream = walk(root, toStream, 2);
        CHECK(stream && stream->id == 5 && stream->effects[0].type == EFF_HEAL
              && stream->effects[0].value == balance::STREAM_HEAL);
        CHECK(gate && gate->enemyId == ENEMY_TROLL && gate->effects[0].type == EFF_COMPLETE_QUEST
              && gate->effects[0].value == QUEST_FORTRESS);
        // only scenes 3, 6, 8 have a battle
        for (int i = 0; i < n; ++i) {
            bool battle = (all[i]->id == 3 || all[i]->id == 6 || all[i]->id == 8);
            CHECK((all[i]->enemyId != ENEMY_NONE) == battle);
        }
    }
    // 8. Post-order destructor: no node left alive
    CHECK(SceneNode::liveNodes == 0);

    // 9. Build and destroy several times (a new game builds a fresh tree)
    for (int round = 0; round < 5; ++round) {
        StoryTree t;
        CHECK(t.nodeCount() == 44 && SceneNode::liveNodes == 44);
    }
    CHECK(SceneNode::liveNodes == 0);

    // 10. Two trees at once do not share nodes
    {
        StoryTree a, b;
        CHECK(SceneNode::liveNodes == 88);
        CHECK(a.getRoot() != b.getRoot());
    }
    CHECK(SceneNode::liveNodes == 0);

    if (failures == 0)
        std::cout << "test-story-tree: ALL PASSED (44 nodes, height 8, 20 leaves, live nodes 0)\n";
    else
        std::cout << "test-story-tree: " << failures << " FAILED\n";
    return failures == 0 ? 0 : 1;
}
