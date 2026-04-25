#include "nodes.hpp"
#define Node TreeNode

Node* connect(Node* root) {
    if (!root) return nullptr;  // Empty tree
    
    std::queue<Node*> q;
    q.push(root);
    
    while (!q.empty()) {
        int size = q.size();
        Node* prev = nullptr;
        
        for (int i = 0; i < size; ++i) {
            Node* curr = q.front();
            q.pop();
            
            // Connect previous node's next to current
            if (prev) prev->next = curr;
            prev = curr;
            
            // Push children for next level
            if (curr->left) q.push(curr->left);
            if (curr->right) q.push(curr->right);
        }
        // Last node in the level's next remains nullptr
    }
    return root;
}

#include "assert.hpp"

int main() {
    // Example usage and basic test case
    Node* root = Node::fromStr("4,2,5,1,6,3,7");

    Node* connectedRoot = connect(root);

    ASSERT_EQ(connectedRoot->left->next, connectedRoot->right); // 2 -> 3
    ASSERT_EQ(connectedRoot->left->left->next, connectedRoot->left->right); // 4 -> 5
    ASSERT_EQ(connectedRoot->left->right->next, connectedRoot->right->left); // 5 -> 6
    ASSERT_EQ(connectedRoot->right->left->next, connectedRoot->right->right); // 6 -> 7
    ASSERT_EQ(connectedRoot->right->right->next, nullptr); // 7 -> nullptr

    // Clean up memory (not shown)
}