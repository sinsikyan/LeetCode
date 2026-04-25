#include "nodes.hpp"
#include <queue>
#include <array>
#define Node GraphNode
using namespace std;


Node* cloneGraph(Node* node) {
    if (!node) return nullptr;

    std::unordered_map<int, Node*> cloned_nodes;
    std::queue<Node*> q;

    cloned_nodes[node->val] = new Node(node->val);
    q.push(node);

    while (!q.empty()) {
        Node* current = q.front();
        q.pop();

        for (Node* neighbor : current->neighbors) {
            if (cloned_nodes.find(neighbor->val) == cloned_nodes.end()) {
                cloned_nodes[neighbor->val] = new Node(neighbor->val);
                q.push(neighbor);
            }
            cloned_nodes[current->val]->neighbors.push_back(cloned_nodes[neighbor->val]);
        }
    }

    return cloned_nodes[node->val];
}

#include "assert.hpp"

int main() {
    Node *node, *cloned;
    
    node = new Node(1, {new Node(2), new Node(4)});
    node->neighbors[0]->neighbors = {node, node->neighbors[1]};
    node->neighbors[1]->neighbors = {node, node->neighbors[0]};
    cloned = cloneGraph(node);
    ASSERT_CLONE(node, cloned);

    node = new Node(1);
    cloned = cloneGraph(node);
    ASSERT_CLONE(node, cloned);
    
    node = nullptr;
    cloned = cloneGraph(node);
    ASSERT_CLONE(node, cloned);
}