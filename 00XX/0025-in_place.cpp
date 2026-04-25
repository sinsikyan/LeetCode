#include <stack>
#include "nodes.hpp"
using namespace std;

ListNode* reverseAppend(ListNode* head, ListNode *tail) {
    while (head) {
        ListNode *ptr = head->next;
        head->next = tail;
        tail = head;
        head = ptr;
    }
    return tail;
}

ListNode* reverseKGroup(ListNode* head, int k) {
    ListNode *ptr = head;
    for(int i=1; i<k; i++) {
        if (ptr == nullptr) return head;
        ptr = ptr->next;
    }

    if (ptr == nullptr) return head;
    ListNode *tail = ptr->next;
    ptr->next = nullptr;
    return reverseAppend(head, reverseKGroup(tail, k));
}

#include "0025.hpp"


