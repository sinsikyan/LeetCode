#include "nodes.hpp"

ListNode* removeElements(ListNode* head, int val) {
    ListNode *dummy = new ListNode();
    dummy->next = head;
    ListNode *ptr = dummy;

    while (ptr && ptr->next) {
        if (ptr->next->val == val) {
            ptr->next = ptr->next->next;
        } else {
            ptr = ptr->next;
        }
        
    }
    return dummy->next;
}

#include "assert.hpp"

int main() {
    ListNode *head, *answer;

    head = ListNode::fromVec({1,2,6,3,4,5,6});
    answer = ListNode::fromVec({1,2,3,4,5});
    ASSERT_CLONE(removeElements(head, 6), answer);

    head = nullptr;
    answer = nullptr;
    ASSERT_CLONE(removeElements(head, 1), answer);

    head = ListNode::fromVec({7,7,7,7});
    answer = nullptr;
    ASSERT_CLONE(removeElements(head, 7), answer);
}