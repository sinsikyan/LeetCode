#include "nodes.hpp"

// Extracted helper
ListNode* getMiddle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

// Palindrome check using getMiddle
ListNode* reverse(ListNode* head) {
    ListNode* prev = nullptr;
    while (head) {
        ListNode* next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}

bool isPalindrome(ListNode* head) {
    if (!head || !head->next) return true;

    ListNode* middle = getMiddle(head);
    ListNode* second = reverse(middle);

    ListNode* first = head;
    ListNode* check = second;
    while (check) {
        if (first->val != check->val) return false;
        first = first->next;
        check = check->next;
    }
    return true;
}

#include "assert.hpp"

int main() {
    ListNode *input;
    
    input = ListNode::fromVec({1,2,2,1});
    ASSERT_TRUE(isPalindrome(input));

    input = ListNode::fromVec({1,2,3,2,1});
    ASSERT_TRUE(isPalindrome(input));

    input = ListNode::fromVec({1,2});
    ASSERT_FALSE(isPalindrome(input));
}