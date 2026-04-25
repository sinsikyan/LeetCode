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
    ListNode *head, *expected;

    head = ListNode::fromVec({1, 2, 3, 3, 4, 4, 5});
    expected = ListNode::fromVec({1, 2, 5});
    ASSERT_CLONE(deleteDuplicates(head), expected);

    head = ListNode::fromVec({1, 1, 2, 3});
    expected = ListNode::fromVec({2, 3});
    ASSERT_CLONE(deleteDuplicates(head), expected);

    head = ListNode::fromVec({1, 1});
    expected = nullptr;
    ASSERT_CLONE(deleteDuplicates(head), expected);

}