#include <stack>
#include "assert.hpp"
#include "nodes.hpp"
using namespace std;

ListNode* reverseKGroup(ListNode* head, int k);

int main() {
    ListNode *list, *expected;
    
    list = ListNode::fromVec({1, 2, 3, 4, 5});
    expected = ListNode::fromVec({2, 1, 4, 3, 5});
    ASSERT_CLONE(reverseKGroup(list, 2), expected);

    list = ListNode::fromVec({1, 2, 3, 4, 5});
    expected = ListNode::fromVec({3, 2, 1, 4, 5});
    ASSERT_CLONE(reverseKGroup(list, 3), expected);
}