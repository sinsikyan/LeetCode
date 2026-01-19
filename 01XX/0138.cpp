#include <unordered_map>
#include "nodes.hpp"
using namespace std;

Node* copyRandomList(Node* head) {
	unordered_map<Node*, Node*> hmap;

	Node* dummy=head;
	while(dummy){
		hmap[dummy] = new Node(dummy->val);
		dummy=dummy->next;
	}
	hmap[nullptr]=nullptr;

	dummy = head;
	while(dummy){
		Node*tmp=hmap[dummy];
		tmp->random=hmap[dummy->random];
		tmp->next=hmap[dummy->next];
		dummy=dummy->next;
	}

	return hmap[head];
}

#include "assert.hpp"

int main() {
    // Example usage and basic test case
    Node* node1 = new Node(1);
    Node* node2 = new Node(2);
    node1->next = node2;
    node1->random = node2;
    node2->random = node2;

    Node* copiedList = copyRandomList(node1);

    ASSERT_EQ(copiedList->val, 1);
    ASSERT_EQ(copiedList->next->val, 2);
    ASSERT_EQ(copiedList->random->val, 2);
    ASSERT_EQ(copiedList->next->random->val, 2);

    // Clean up memory (not shown)
}