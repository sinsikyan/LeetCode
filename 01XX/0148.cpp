#include "nodes.hpp"

// Splits the list into two parts, returns the head of the second part
ListNode* split(ListNode* head, int n) {
	for (int i = 1; head && i < n; i++) {
		head = head->next;
	}
	if (!head) return nullptr;
	ListNode* second = head->next;
	head->next = nullptr;
	return second;
}

// Merges two sorted lists and connects to prev, returns tail of merged list
ListNode* merge(ListNode* l1, ListNode* l2, ListNode* prev) {
	ListNode* curr = prev;
	while (l1 && l2) {
		if (l1->val < l2->val) {
			curr->next = l1;
			l1 = l1->next;
		} else {
			curr->next = l2;
			l2 = l2->next;
		}
		curr = curr->next;
	}
	curr->next = l1 ? l1 : l2;
	while (curr->next) curr = curr->next;
	return curr;
}

// sort listed list and return the head
ListNode* sortList(ListNode* head) {
	if (!head || !head->next) return head;

	// Count the length of the list
	int length = 0;
	ListNode* node = head;
	while (node) {
		length++;
		node = node->next;
	}

	ListNode dummy(0);
	dummy.next = head;

	for (int step = 1; step < length; step <<= 1) {
		ListNode* prev = &dummy;
		ListNode* curr = dummy.next;

		while (curr) {
			ListNode* left = curr;
			ListNode* right = split(left, step);
			curr = split(right, step);
			prev = merge(left, right, prev);
		}
	}

	return dummy.next;
}

#include "assert.hpp"

int main() {
    {
        ListNode* head = new ListNode(4,
            new ListNode(2,
                new ListNode(1,
                    new ListNode(3)
                )
            )
        );
        ListNode* expected = new ListNode(1,
            new ListNode(2,
                new ListNode(3,
                    new ListNode(4)
                )
            )
        );
        ASSERT_MATCH(sortList(head), expected);
    }
    {
        ListNode* head = nullptr;
        ListNode* expected = nullptr;
        ASSERT_MATCH(sortList(head), expected);
    }
    {
        ListNode* head = new ListNode(-1,
            new ListNode(5,
                new ListNode(3,
                    new ListNode(4,
                        new ListNode(0)
                    )
                )
            )
        );
        ListNode* expected = new ListNode(-1,
            new ListNode(0,
                new ListNode(3,
                    new ListNode(4,
                        new ListNode(5)
                    )
                )
            )
        );
        ASSERT_MATCH(sortList(head), expected);
    }
    return 0;
}