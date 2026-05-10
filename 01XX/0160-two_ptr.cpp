#include "nodes.hpp"

ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
    ListNode *pA = headA, *pB = headB;
    while (pA != pB) {
        pA = (pA ? pA->next : headB);
        pB = (pB ? pB->next : headA);
    }
    return pA;
}

#include "0160.hpp"
