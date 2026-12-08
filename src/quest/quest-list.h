// src/quest/quest-list.h - Singly Linked List of the active quests. Owner: D
// A quest is added when it starts and removed when it is completed.
// Only plain pointers are used (no std::list, no std::vector).
#pragma once
#include "shared/types.h"

class QuestList {
    struct Node {
        Quest quest;
        Node* next;
    };
    Node* head_ = nullptr;
    Node* tail_ = nullptr;     // tail pointer makes addQuest O(1)
    int count_ = 0;

public:
    QuestList() = default;
    ~QuestList() { clear(); }
    QuestList(const QuestList&) = delete;              // two lists must never own the same nodes
    QuestList& operator=(const QuestList&) = delete;

    // pushBack: O(1), because we keep a tail pointer.
    void addQuest(int id, const string& title) {
        Node* n = new Node{Quest{id, title}, nullptr};
        if (tail_ == nullptr) {        // empty list: the new node is head and tail
            head_ = n;
            tail_ = n;
        } else {
            tail_->next = n;
            tail_ = n;
        }
        ++count_;
    }

    // removeAt (by quest id): O(n), we walk the list and remember the node before.
    // Three cases: head, middle, tail. Returns false if the quest is not in the list.
    bool completeQuest(int id) {
        Node* prev = nullptr;
        Node* cur = head_;
        while (cur != nullptr && cur->quest.id != id) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr) return false;     // not found
        if (prev == nullptr) {
            head_ = cur->next;                // head case: head moves forward
        } else {
            prev->next = cur->next;           // middle or tail case: skip the node
        }
        if (cur == tail_) tail_ = prev;       // tail case: tail moves back (nullptr if list is now empty)
        delete cur;
        --count_;
        return true;
    }

    // Traversal: O(n).
    bool hasQuest(int id) const {
        for (const Node* p = head_; p != nullptr; p = p->next)
            if (p->quest.id == id) return true;
        return false;
    }

    // O(1): the size is kept in count_.
    int count() const { return count_; }

    // Traversal to position i (0 = first quest): O(n). nullptr if i is out of range. Used by the GUI.
    const Quest* getAt(int i) const {
        if (i < 0 || i >= count_) return nullptr;
        const Node* p = head_;
        while (i-- > 0) p = p->next;
        return &p->quest;
    }

    // Delete every node: O(n).
    void clear() {
        while (head_ != nullptr) {
            Node* next = head_->next;
            delete head_;
            head_ = next;
        }
        tail_ = nullptr;
        count_ = 0;
    }
};
