#include "nodes.hpp"

ListNode* rotateRight(ListNode* head, int k) {
    if (head==nullptr or head->next==nullptr) return head;
    ListNode* ptr=head;
    int n=1;
    while(ptr->next!=nullptr){
        n++; ptr=ptr->next;
    }
    ptr->next=head;
    n-=(k%n)+1;
    ptr=head;
    while(n-->0) {
        ptr=ptr->next;
    }
    head=ptr->next;
    ptr->next=nullptr;
    return head;
}

#include "assert.hpp"

int main() {
    {
        ListNode* head = new ListNode(1, new ListNode(2, new ListNode(3, new ListNode(4, new ListNode(5)))));
        int k = 2;
        ListNode* result = rotateRight(head, k);
        ASSERT_EQ(result->val, 4);
        ASSERT_EQ(result->next->val, 5);
        ASSERT_EQ(result->next->next->val, 1);
        ASSERT_EQ(result->next->next->next->val, 2);
        ASSERT_EQ(result->next->next->next->next->val, 3);
        ASSERT_EQ(result->next->next->next->next->next, nullptr);
    }
    {
        ListNode* head = new ListNode(0, new ListNode(1, new ListNode(2)));
        int k = 4;
        ListNode* result = rotateRight(head, k);
        ASSERT_EQ(result->val, 2);
        ASSERT_EQ(result->next->val, 0);
        ASSERT_EQ(result->next->next->val, 1);
        ASSERT_EQ(result->next->next->next, nullptr);
    }
    return 0;
}