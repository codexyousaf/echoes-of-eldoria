// src/story/navigator.h - Navigator: the story flow logic the glue (Game) uses.
// Owner: B. It owns one StoryTree (the map) and one PathStack (the trail of
// visited scenes) and keeps a pointer to the current scene.
//   choose(i)  : push the current scene on the stack, move to child i  -> O(1)
//   goBack()   : pop the stack, the popped scene becomes current       -> O(1)
// Going back never builds anything again, so rewards and fights are never
// repeated by the Navigator (the glue also guards them with flags per scene id).
// Plain C++, no GUI. Includes only shared/*.h and its own folder.
#pragma once
#include "shared/types.h"
#include "story/path-stack.h"
#include "story/story-tree.h"

class Navigator {
public:
    // The constructor already starts a story, so current() is never null.
    Navigator() : tree_(nullptr), current_(nullptr) { start(); }
    ~Navigator() { delete tree_; }

    // The Navigator owns its tree, so copying would double-delete it.
    Navigator(const Navigator&) = delete;
    Navigator& operator=(const Navigator&) = delete;

    // New game: delete the old tree (post-order), build a fresh one, empty the
    // stack, current = Village (the root). Time O(n), n = 44 nodes.
    void start() {
        path_.clear();
        delete tree_;
        tree_ = nullptr;
        tree_ = new StoryTree();
        current_ = tree_->getRoot();
    }

    // The scene the player is in now. Time O(1).
    const SceneNode* current() const { return current_; }

    // Can choice i be taken now? False if i is not a valid choice of the current
    // scene, or if it needs the Moon Key and the player does not have it.
    // Time O(1). Used by the GUI to grey out a locked button.
    bool isChoiceAvailable(int i, bool hasMoonKey) const {
        if (current_ == nullptr) return false;
        if (i < 0 || i >= current_->choiceCount) return false;
        const Choice& c = current_->choices[i];
        if (c.next == nullptr) return false;
        if (c.needsMoonKey && !hasMoonKey) return false;
        return true;
    }

    // Take choice i: push the current scene on the PathStack and move to the
    // child. Returns false (and changes nothing) if the choice is not allowed.
    // Time O(1).
    bool choose(int i, bool hasMoonKey) {
        if (!isChoiceAvailable(i, hasMoonKey)) return false;
        path_.push(current_);
        current_ = current_->choices[i].next;
        return true;
    }

    // Back button: pop the previous scene and make it current. Returns false if
    // the stack is empty (we are at the Village). Time O(1).
    bool goBack() {
        if (path_.isEmpty()) return false;
        current_ = path_.pop();
        return true;
    }

    // Path length = number of scenes on the stack (0 at the Village). Time O(1).
    int depth() const { return path_.depth(); }

    // Tree statistics for the report (44 / 8 / 20). Each one is O(n).
    int treeNodes() const { return tree_->nodeCount(); }
    int treeHeight() const { return tree_->height(); }
    int treeLeaves() const { return tree_->leaves(); }

private:
    StoryTree* tree_;       // owned; rebuilt by start()
    PathStack path_;        // the trail used by the Back button
    SceneNode* current_;    // PathStack stores plain SceneNode*; exposed as const by current()
};
