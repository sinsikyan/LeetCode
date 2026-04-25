#include <stack>
#include "nodes.hpp"
using namespace std;

ListNode* reverseKGroup(ListNode* head, int k) {
	stack<ListNode*> sk;
	ListNode* ptr =head;
	for(int i=1; i<=k; i++){
		if (ptr==nullptr) return head;
		sk.push(ptr);
		ptr=ptr->next;
	}
	ListNode* tail =ptr;
	head =sk.top(); sk.pop();
	ptr =head;
	while(!sk.empty()){
		ptr->next =sk.top();
		sk.pop();
		ptr =ptr->next;
	}
	ptr->next =reverseKGroup(tail, k);
	return head;
}

#include "0025.hpp"