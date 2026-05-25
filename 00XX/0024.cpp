#include "nodes.hpp"

ListNode* swapPairs(ListNode* head) {
    if (head==nullptr || head->next==nullptr) return head;

    ListNode* result = head->next;
    ListNode* tmp = swapPairs(head->next->next);
    head->next->next = head;
    head->next = tmp;
    return result;
}

#include "assert.hpp"

int main() {
    ListNode *head, *answer;

    head = ListNode::fromVec({1,2,3,4});
    answer = ListNode::fromVec({2,1,4,3});
    ASSERT_CLONE(swapPairs(head), answer);
}