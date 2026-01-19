#include "nodes.hpp"

Node* leftestChild(Node* branch) {
    if (branch==nullptr) return nullptr;
    if (branch->left) return branch->left;
    if (branch->right) return branch->right;
    if (branch->next) return leftestChild(branch->next);
    return nullptr;
}

void connectNext(Node* node) {
    if (node == nullptr) return;
    if (node->left and node->right) {
        node->left->next =node->right;
        node->right->next =leftestChild(node->next);
        connectNext(node->next);
        return;
    }
    if (node->left and !node->right) {
        node->left->next =leftestChild(node->next);
        connectNext(node->next);
        return;
    }
    if (!node->left and node->right) {
        node->right->next =leftestChild(node->next);
        connectNext(node->next);
        return;
    }
    connectNext(node->next);
}

Node* connect(Node* root) {
    Node* ptr =root;
    while(ptr){
        connectNext(ptr);
        ptr =leftestChild(ptr);
    }
    return root;
}

#include "assert.hpp"

int main() {
    // Example usage and basic test case
    Node* node4 = new Node(4);
    Node* node5 = new Node(5);
    Node* node6 = new Node(6);
    Node* node7 = new Node(7);
    Node* node2 = new Node(2, node4, node5);
    Node* node3 = new Node(3, node6, node7);
    Node* root = new Node(1, node2, node3);

    Node* connectedRoot = connect(root);

    ASSERT_EQ(connectedRoot->left->next, connectedRoot->right); // 2 -> 3
    ASSERT_EQ(connectedRoot->left->left->next, connectedRoot->left->right); // 4 -> 5
    ASSERT_EQ(connectedRoot->left->right->next, connectedRoot->right->left); // 5 -> 6
    ASSERT_EQ(connectedRoot->right->left->next, connectedRoot->right->right); // 6 -> 7
    ASSERT_EQ(connectedRoot->right->right->next, nullptr); // 7 -> nullptr

    // Clean up memory (not shown)
}