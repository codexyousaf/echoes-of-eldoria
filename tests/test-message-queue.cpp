
#include <iostream>
#include <cassert>
#include "../src/player/message-queue.h"
using namespace std;

int main() {
    MessageQueue queue;

    // Test adding messages
    queue.enqueue("Welcome to Eldoria");
    queue.enqueue("You found a sword");
    queue.enqueue("A wolf is nearby");

    assert(queue.count() == 3);

    // Test retrieving messages
    assert(queue.getAt(0) == "Welcome to Eldoria");
    assert(queue.getAt(1) == "You found a sword");
    assert(queue.getAt(2) == "A wolf is nearby");

    // Test removing the oldest message
    assert(queue.dequeue() == "Welcome to Eldoria");
    assert(queue.count() == 2);

    // Test circular queue capacity
    queue.enqueue("Message 4");
    queue.enqueue("Message 5");
    queue.enqueue("Message 6");
    queue.enqueue("Message 7");
    queue.enqueue("Message 8");

    assert(queue.count() == 6);

    // Oldest messages should have been overwritten
    assert(queue.getAt(0) == "A wolf is nearby");
    assert(queue.getAt(5) == "Message 8");

    // Test clearing
    queue.clear();

    assert(queue.count() == 0);
    assert(queue.getAt(0) == "");

    cout << "All message queue tests passed!" << endl;

}
