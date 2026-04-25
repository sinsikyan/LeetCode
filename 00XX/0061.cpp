#include "nodes.hpp"

ListNode* rotateRight(ListNode* head, int k) {
    if (!head || !head->next) return head;

    // Compute the length and connect tail to head
    ListNode* tail = head;
    int n = 1;
    while (tail->next) {
        tail = tail->next;
        n++;
    }
    tail->next = head; // Make it circular

    // Calculate the effective rotation
    int rotations = k % n;
    int stepsToNewHead = n - rotations;

    // Move to the node before the new head
    ListNode* newTail = head;
    for (int i = 1; i < stepsToNewHead; ++i) {
        newTail = newTail->next;
    }

    // Set new head and break the circle
    ListNode* newHead = newTail->next;
    newTail->next = nullptr;

    return newHead;
}

#include "assert.hpp"

int main() {
    ListNode *head, *expected;

    head = ListNode::fromVec({1, 2, 3, 4, 5});
    expected = ListNode::fromVec({4, 5, 1, 2, 3});
    ASSERT_CLONE(rotateRight(head, 2), expected);

    head = ListNode::fromVec({0, 1, 2});
    expected = ListNode::fromVec({2, 0, 1});
    ASSERT_CLONE(rotateRight(head, 4), expected);
}