
#pragma once
#include <string>
using std::string;

class MessageQueue {

private:
static const int MAX_MESSAGES = 6;

string messages[MAX_MESSAGES];

int head = 0;
int tail = 0;
int messageCount = 0;

public:

// Adds a message. Overwrites the oldest if full. O(1)
void enqueue(const string& msg) {

messages[tail] = msg;
tail = (tail + 1) % MAX_MESSAGES;

if (messageCount < MAX_MESSAGES) {
    messageCount++;
        } 
else {
    head = (head + 1) % MAX_MESSAGES;
        }
    }

// Removes and returns the oldest message. O(1)
string dequeue() {
if (messageCount == 0) {
    return "";
        }

string oldest = messages[head];
head = (head + 1) % MAX_MESSAGES;
messageCount--;

return oldest;
    }

// Returns the number of messages. O(1)
int count() const {
return messageCount;
    }

// Returns the message at an index, where 0 is oldest. O(1)
const string& getAt(int i) const {
    static const string emptyMessage = "";

    if (i < 0 || i >= messageCount) {
        return emptyMessage;
        }

    int index = (head + i) % MAX_MESSAGES;
    return messages[index];
    }

// Removes all messages. O(1)
void clear() {
    for (int i = 0; i < MAX_MESSAGES; i++) {
      messages[i].clear();
        }

    head = 0;
    tail = 0;
    messageCount = 0;
    }
};
