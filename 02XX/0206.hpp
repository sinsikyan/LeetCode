#include <stack>
#include "nodes.hpp"

using namespace std;

ListNode* reverseList(ListNode* head);

#include "assert.hpp"

int main() {
    ListNode *head, *output;

    head = ListNode::fromVec({1,2,3,4,5});
    output = ListNode::fromVec({5,4,3,2,1});
    ASSERT_CLONE(reverseList(head), output);

    head = ListNode::fromVec({1,2});
    output = ListNode::fromVec({2,1});
    ASSERT_CLONE(reverseList(head), output);

    head = nullptr;
    output = nullptr;
    ASSERT_CLONE(reverseList(head), output);
}