#include "nodes.hpp"

int getLength(ListNode *start) {
    int length =0;
    while (start!=nullptr) {
        start = start->next;
        length++;
    }
    return length;
}

ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
    int lengthA = getLength(headA), lengthB = getLength(headB);
    int lengthMin = min(lengthA, lengthB);

    for (int i=0; i<lengthA-lengthMin; i++) headA = headA->next;
    for (int i=0; i<lengthB-lengthMin; i++) headB = headB->next;

    for (int i=0; i<lengthMin; i++) {
        if (headA==headB) return headA;
        else {
            headA = headA->next;
            headB = headB->next;
        }
    }
    
    return nullptr;
}

#include "0160.hpp"