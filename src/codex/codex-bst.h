// src/codex/codex-bst.h - BST for the codex. Owner: C
#pragma once
#include <string>
#include "shared/types.h"

class CodexBST {
    struct Node {
        CodexEntry entry;
        Node* left;
        Node* right;
        Node(const CodexEntry& e) : entry(e), left(nullptr), right(nullptr) {}
    };

    Node* root_;
    int   count_;

    // go left if smaller, right if bigger
    const CodexEntry* findRec(const Node* node, const string& name) const {
        if (node == nullptr) return nullptr;
        if (name == node->entry.name) return &node->entry;
        if (name < node->entry.name) return findRec(node->left, name);
        return findRec(node->right, name);
    }

    // go down until an empty spot, put the new node there
    Node* insertRec(Node* node, const CodexEntry& e) {
        if (node == nullptr) return new Node(e);
        if (e.name < node->entry.name)
            node->left = insertRec(node->left, e);
        else
            node->right = insertRec(node->right, e);
        return node;
    }

    // left, then this node, then right
    void inOrderRec(const Node* node, CodexEntry out[], int max, int& n) const {
        if (node == nullptr) return;
        inOrderRec(node->left, out, max, n);
        if (n < max) {
            out[n] = node->entry;
            n++;
        }
        inOrderRec(node->right, out, max, n);
    }

    // empty tree is 0
    int heightRec(const Node* node) const {
        if (node == nullptr) return 0;
        int l = heightRec(node->left);
        int r = heightRec(node->right);
        return 1 + (l > r ? l : r);
    }

    // delete children first, then the node
    void clearRec(Node* node) {
        if (node == nullptr) return;
        clearRec(node->left);
        clearRec(node->right);
        delete node;
    }

public:
    CodexBST() : root_(nullptr), count_(0) {}

    // no copying
    CodexBST(const CodexBST&) = delete;
    CodexBST& operator=(const CodexBST&) = delete;

    ~CodexBST() { clear(); }

    // O(h)
    void insert(const CodexEntry& e) {
        if (find(e.name) != nullptr) return;   // already in the tree
        root_ = insertRec(root_, e);
        count_++;
    }

    // O(h)
    const CodexEntry* find(const string& name) const {
        return findRec(root_, name);
    }

    // O(n), A to Z
    int inOrder(CodexEntry out[], int max) const {
        int n = 0;
        inOrderRec(root_, out, max, n);
        return n;
    }

    // O(n)
    int height() const { return heightRec(root_); }

    // O(1)
    int count() const { return count_; }

    // O(n)
    void clear() {
        clearRec(root_);
        root_ = nullptr;
        count_ = 0;
    }
};