// src/battle/battle-queue.h - Queue (linked list, front and rear). 
//This part is being done by member C
#pragma once

class BattleQueue {
    struct Node {
        int   id;       
        Node* next;
        Node(int id_) : id(id_), next(nullptr) {}
    };

    Node* front_;
    Node* rear_;
    int   size_;

public:
    BattleQueue() : front_(nullptr), rear_(nullptr), size_(0) {}


    ~BattleQueue() {
        while (!isEmpty()) {
            dequeue();
        }
    }

    void enqueue(int actorId) {
        Node* n = new Node(actorId);
        if (rear_ == nullptr) {         
            front_ = rear_ = n;
        } else {
            rear_->next = n;
            rear_ = n;
        }
        size_++;
    }

    int dequeue() {
        if (front_ == nullptr) return -1;
        Node* old = front_;
        int value = old->id;
        front_ = front_->next;
        if (front_ == nullptr) rear_ = nullptr;   
        delete old;
        --size_;
        return value;
    }

    bool isEmpty() const { return size_ == 0; }

    
    int size() const { return size_; }

    int peekAt(int i) const {
        if (i < 0 || i >= size_) return -1;
        const Node* cur = front_;
        for (int k = 0; k < i; ++k) cur = cur->next;
        return cur->id;
    }
};