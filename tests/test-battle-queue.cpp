// tests/test-battle-queue.cpp - console test for BattleQueue. Owner: C
// Run from echoes-of-eldoria: make test-battle-queue
#include <cassert>
#include <iostream>
#include "D:\DSA_FINAL_PROJECT\echoes-of-eldoria\src\battle\battle-queue.h"

int main() {
    // 1. new queue is empty
    {
        BattleQueue q;
        assert(q.isEmpty());
        assert(q.size() == 0);
    }

    // 2. one in, one out
    {
        BattleQueue q;
        q.enqueue(0);
        assert(!q.isEmpty());
        assert(q.size() == 1);
        assert(q.dequeue() == 0);
        assert(q.isEmpty());
    }

    // 3. FIFO order: 0, 1, 0, 1
    {
        BattleQueue q;
        q.enqueue(0); q.enqueue(1); q.enqueue(0); q.enqueue(1);
        assert(q.size() == 4);
        assert(q.dequeue() == 0);
        assert(q.dequeue() == 1);
        assert(q.dequeue() == 0);
        assert(q.dequeue() == 1);
        assert(q.isEmpty());
    }

    // 4.. dequeue on an empty queue
    {
        BattleQueue q;
        assert(q.dequeue() == -1);
        assert(q.isEmpty());
        assert(q.size() == 0);
    }

    // 5.. destructor frees leftover nodes (leak check: run with a leak tool if you have one)
    {
        BattleQueue q;
        q.enqueue(0); q.enqueue(1); q.enqueue(0);
    }

    std::cout << "All BattleQueue tests passed\n";
    return 0;
}