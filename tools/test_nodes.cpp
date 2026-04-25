#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "assert.hpp"
#include "nodes.hpp"

using namespace std;

void test_fromVec() {
    vector<int> values{1, 2, 3};
    ListNode* list = ListNode::fromVec(values);
    ListNode* expected = new ListNode(1, new ListNode(2, new ListNode(3)));
    ASSERT_CLONE(list, expected);
}

void test_listnode_equality() {
    ListNode* a = ListNode::fromVec({1, 2, 3});
    ListNode* b = ListNode::fromVec({1, 2, 3});
    ListNode* c = ListNode::fromVec({1, 2, 4});

    ASSERT_TRUE(*a == *b);
    ASSERT_FALSE(*a == *c);
}

void test_listnode_random_clone() {
    ListNode* a = new ListNode(1);
    ListNode* b = new ListNode(2);
    ListNode* c = new ListNode(3);
    a->next = b;
    b->next = c;
    a->random = c;
    b->random = a;
    c->random = b;

    ListNode* x = new ListNode(1);
    ListNode* y = new ListNode(2);
    ListNode* z = new ListNode(3);
    x->next = y;
    y->next = z;
    x->random = z;
    y->random = x;
    z->random = y;

    ASSERT_CLONE(a, x);
}

void test_listnode_stream() {
    ListNode* list = ListNode::fromVec({4, 5});
    ostringstream oss;
    oss << list;
    ASSERT_EQ(oss.str(), string("[4 -> 5]"));
}

int main() {
    test_fromVec();
    test_listnode_equality();
    test_listnode_random_clone();
    test_listnode_stream();
    return 0;
}
