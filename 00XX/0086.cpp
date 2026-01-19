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
    {
        ListNode* head = new ListNode(1, new ListNode(4, new ListNode(3, new ListNode(2, new ListNode(5, new ListNode(2))))));
        int x = 3;
        ListNode* result = partition(head, x);
        ASSERT_EQ(result->val, 1);
        ASSERT_EQ(result->next->val, 2);
        ASSERT_EQ(result->next->next->val, 2);
        ASSERT_EQ(result->next->next->next->val, 4);
        ASSERT_EQ(result->next->next->next->next->val, 3);
        ASSERT_EQ(result->next->next->next->next->next->val, 5);
        ASSERT_EQ(result->next->next->next->next->next->next, nullptr);
    }
    {
        ListNode* head = new ListNode(2, new ListNode(1));
        int x = 2;
        ListNode* result = partition(head, x);
        ASSERT_EQ(result->val, 1);
        ASSERT_EQ(result->next->val, 2);
        ASSERT_EQ(result->next->next, nullptr);
    }
    return 0;
}