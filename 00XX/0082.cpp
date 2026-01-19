#include "nodes.hpp"

ListNode* deleteDuplicates(ListNode* head) {
    if (head == nullptr or head->next == nullptr) return head;
    if (head->val==head->next->val) {
        // handle the first element has duplicates
        ListNode* ptr=head->next;
        while (ptr->val==head->val) {
            ptr=ptr->next;
            if (ptr==nullptr) return nullptr;
        }
        return deleteDuplicates(ptr);
    }
    head->next =deleteDuplicates(head->next);
    return head;
}

#include "assert.hpp"

int main() {
    {
        ListNode* head = new ListNode(1, new ListNode(2, new ListNode(3, new ListNode(3, new ListNode(4, new ListNode(4, new ListNode(5)))))));
        ListNode* result = deleteDuplicates(head);
        ASSERT_EQ(result->val, 1);
        ASSERT_EQ(result->next->val, 2);
        ASSERT_EQ(result->next->next->val, 5);
        ASSERT_EQ(result->next->next->next, nullptr);
    }
    {
        ListNode* head = new ListNode(1, new ListNode(1, new ListNode(1, new ListNode(2, new ListNode(3)))));
        ListNode* result = deleteDuplicates(head);
        ASSERT_EQ(result->val, 2);
        ASSERT_EQ(result->next->val, 3);
        ASSERT_EQ(result->next->next, nullptr);
    }
    {
        ListNode* head = new ListNode(1, new ListNode(1));
        ListNode* result = deleteDuplicates(head);
        ASSERT_EQ(result, nullptr);
    }
    return 0;
}