#include "nodes.hpp"
#include <queue>
#include <array>
using namespace std;

Node* cloneGraph(Node* node) {
	if (!node) return node;
	array<bool, 101> visited ={};
	array<Node*, 101> nodes ={};
	nodes[1] = new Node(1);
	queue<Node*> que;
	que.push(node);
	while (!que.empty()) {
		if (visited[que.front()->val]) {
			que.pop();
			continue;
		}
		visited[que.front()->val] =true;
		for (Node* n : que.front()->neighbors) {
			if (!visited[n->val]) que.push(n);
			if (!nodes[n->val]) nodes[n->val] = new Node(n->val);
			nodes[que.front()->val]->neighbors.push_back(nodes[n->val]);
		}
		que.pop();
	}
	return nodes[1];
}

#include "assert.hpp"

int main() {
    {
        Node* node = new Node(1, {new Node(2), new Node(4)});
        node->neighbors[0]->neighbors = {node, node->neighbors[1]};
        node->neighbors[1]->neighbors = {node, node->neighbors[0]};
        Node* cloned = cloneGraph(node);
        ASSERT_TRUE(cloned != node);
        ASSERT_TRUE(cloned->val == 1);
        ASSERT_TRUE(cloned->neighbors.size() == 2);
        ASSERT_TRUE(cloned->neighbors[0]->val == 2);
        ASSERT_TRUE(cloned->neighbors[1]->val == 4);
        ASSERT_TRUE(cloned->neighbors[0]->neighbors.size() == 2);
        ASSERT_TRUE(cloned->neighbors[1]->neighbors.size() == 2);
    }
    {
        Node* node = new Node(1);
        Node* cloned = cloneGraph(node);
        ASSERT_TRUE(cloned != node);
        ASSERT_TRUE(cloned->val == 1);
        ASSERT_TRUE(cloned->neighbors.size() == 0);
    }
    {
        Node* cloned = cloneGraph(nullptr);
        ASSERT_TRUE(cloned == nullptr);
    }
    return 0;
}