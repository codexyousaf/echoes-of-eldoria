// tests/test-path-stack.cpp - console test for PathStack. Run: make test-path-stack
#include <iostream>
#include "story/path-stack.h"

static int failures = 0;
#define CHECK(cond) do { if (!(cond)) { ++failures; \
    std::cout << "FAIL line " << __LINE__ << ": " #cond "\n"; } } while (0)

static SceneNode* make(int id) { SceneNode* s = new SceneNode(); s->id = id; return s; }

int main() {
    // 1. Empty stack behaviour
    {
        PathStack st;
        CHECK(st.isEmpty());
        CHECK(st.depth() == 0);
        CHECK(st.peek() == nullptr);
        CHECK(st.pop() == nullptr);      // pop on empty must not crash
        CHECK(st.depth() == 0);          // and must not go negative
        st.clear();                      // clear on empty is safe
        CHECK(st.isEmpty());
    }
    // 2. LIFO order, peek does not remove, depth tracks size
    {
        PathStack st;
        SceneNode* a = make(1); SceneNode* b = make(2); SceneNode* c = make(3);
        st.push(a); CHECK(st.depth() == 1 && st.peek() == a);
        st.push(b); CHECK(st.depth() == 2 && st.peek() == b);
        st.push(c); CHECK(st.depth() == 3 && st.peek() == c);
        CHECK(st.peek() == c && st.depth() == 3);   // peek twice: unchanged
        CHECK(!st.isEmpty());
        CHECK(st.pop() == c); CHECK(st.depth() == 2);
        CHECK(st.pop() == b); CHECK(st.depth() == 1);
        CHECK(st.pop() == a); CHECK(st.depth() == 0);
        CHECK(st.isEmpty());
        CHECK(st.pop() == nullptr);                 // empty again
        delete a; delete b; delete c;
    }
    // 3. Same scene pushed twice, push after emptying, clear
    {
        PathStack st;
        SceneNode* a = make(1);
        st.push(a); st.push(a);
        CHECK(st.depth() == 2);
        CHECK(st.pop() == a && st.pop() == a && st.isEmpty());
        st.push(a);
        CHECK(st.depth() == 1 && st.peek() == a);
        st.clear();
        CHECK(st.isEmpty() && st.depth() == 0 && st.peek() == nullptr);
        CHECK(PathStack::liveLinks == 0);           // clear freed every link
        delete a;
    }
    // 4. Many pushes (stress), then destructor frees what is left
    {
        PathStack st;
        SceneNode* s = make(7);
        for (int i = 0; i < 10000; ++i) st.push(s);
        CHECK(st.depth() == 10000);
        for (int i = 0; i < 5000; ++i) st.pop();
        CHECK(st.depth() == 5000);
        CHECK(PathStack::liveLinks == 5000);
        // st goes out of scope here with 5000 links left: destructor must free them
        // (s is deleted after the block, since the stack does not own it)
        delete s;
    }
    CHECK(PathStack::liveLinks == 0);   // destructor freed the remaining links
    CHECK(SceneNode::liveNodes == 0);   // every scene created in this test was deleted

    if (failures == 0) std::cout << "test-path-stack: ALL PASSED\n";
    else std::cout << "test-path-stack: " << failures << " FAILED\n";
    return failures == 0 ? 0 : 1;
}
