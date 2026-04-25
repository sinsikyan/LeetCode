#include "nodes.hpp"

ListNode* partition(ListNode* head, int x) {
    ListNode fir =ListNode(), *firhead =&fir, *firptr =firhead;
    ListNode sec =ListNode(), *sechead =&sec, *secptr =sechead;

    ListNode *ptr =head;
    while(ptr!=nullptr) {
        if(ptr->val<x) {
            firptr->next =ptr;
            firptr =ptr;
        }else {
            secptr->next =ptr;
            secptr =ptr;
        }
        ptr =ptr->next;
    }
    firptr->next=sechead->next;
    secptr->next=nullptr;
    return firhead->next;
}

#include "assert.hpp"

int main() {
    ListNode *head, *expected;

    head = ListNode::fromVec({1, 4, 3, 2, 5, 2});
    expected = ListNode::fromVec({1, 2, 2, 4, 3, 5});
    ASSERT_CLONE(partition(head, 3), expected);

    head = ListNode::fromVec({2, 1});
    expected = ListNode::fromVec({1, 2});
    ASSERT_CLONE(partition(head, 2), expected);
}