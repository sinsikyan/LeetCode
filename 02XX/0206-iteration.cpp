#include <stack>
#include "nodes.hpp"
using namespace std;

ListNode* reverseList(ListNode* head) {
    ListNode* reversed = nullptr;
    ListNode* tmp;

    while (head) {
        tmp = head->next;
        head->next = reversed;
        reversed = head;
        head = tmp;
    }

    return reversed;
}

#include "0206.hpp"