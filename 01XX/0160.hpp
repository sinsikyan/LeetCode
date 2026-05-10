#include "nodes.hpp"
#include "assert.hpp"

ListNode *getIntersectionNode(ListNode *headA, ListNode *headB);

int main() {
    ListNode *headA, *headB, *intersect;

    intersect = ListNode::fromVec({8,4,5});
    headA = ListNode::fromVec({4,1})->append(intersect);
    headB = ListNode::fromVec({5,6,1})->append(intersect);
    ASSERT_EQ(getIntersectionNode(headA, headB)->val, 8);

    intersect = ListNode::fromVec({2,4});
    headA = ListNode::fromVec({1,9,1})->append(intersect);
    headB = ListNode::fromVec({3})->append(intersect);
    ASSERT_EQ(getIntersectionNode(headA, headB)->val, 2);

    headA = ListNode::fromVec({2,6,4});
    headB = ListNode::fromVec({1,5});
    ASSERT_EQ(getIntersectionNode(headA, headB), nullptr);
}