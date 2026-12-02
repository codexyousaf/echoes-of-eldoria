// src/story/path-stack.h - PathStack: a Stack (LIFO) built as a singly linked list.
// Owner: B. Stores the scenes the player has visited so the Back button can
// return to the previous scene. It stores POINTERS to SceneNode and does NOT
// own them: the StoryTree owns and deletes the scenes.
// Includes only shared/types.h (independence rule 2). No raylib here.
#pragma once
#include "shared/types.h"

class PathStack {
public:
    // Debug counter: number of stack links currently allocated.
    // Used by tests to prove that pop/clear/destructor leave no leaks.
    inline static int liveLinks = 0;

    PathStack() : top_(nullptr), size_(0) {}
    ~PathStack() { clear(); }

    // A stack owns its links, so copying it would double-delete them.
    PathStack(const PathStack&) = delete;
    PathStack& operator=(const PathStack&) = delete;

    // push: add a scene on top. Time O(1) (new link becomes the head).
    void push(SceneNode* s) {
        Link* n = new Link{s, top_};
        top_ = n;
        ++size_;
        ++liveLinks;
    }

    // pop: remove and return the top scene; nullptr if the stack is empty.
    // Time O(1) (move the head one step).
    SceneNode* pop() {
        if (top_ == nullptr) return nullptr;
        Link* old = top_;
        SceneNode* s = old->scene;
        top_ = old->below;
        delete old;
        --size_;
        --liveLinks;
        return s;
    }

    // peek: return the top scene without removing it; nullptr if empty. Time O(1).
    SceneNode* peek() const { return top_ ? top_->scene : nullptr; }

    // isEmpty: true when no scene is stored. Time O(1).
    bool isEmpty() const { return top_ == nullptr; }

    // depth: number of stored scenes (the path length shown in the GUI).
    // Time O(1) because the size is counted on push and pop.
    int depth() const { return size_; }

    // clear: remove every scene (the SceneNodes themselves are not deleted).
    // Time O(n), n = depth().
    void clear() { while (top_ != nullptr) pop(); }

private:
    struct Link {
        SceneNode* scene;
        Link* below;
    };
    Link* top_;
    int size_;
};
