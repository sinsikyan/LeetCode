#include "nodes.hpp"

int getHeight(TreeNode* node) {
    int h = 0;
    while (node) {
        h++;
        node = node->left;
    }
    return h;
}

int countNodes(TreeNode* root) {
    if (!root) return 0;
    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);
    if (leftHeight == rightHeight) {
        return (1 << leftHeight) + countNodes(root->right);
    } else {
        return (1 << rightHeight) + countNodes(root->left);
    }
}

#include "assert.hpp"

int main() {
    TreeNode* root;

    root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    root->right->left = new TreeNode(6);
    ASSERT_EQ(countNodes(root), 6);

    root = nullptr;
    ASSERT_EQ(countNodes(root), 0);

    root = new TreeNode(1);
    ASSERT_EQ(countNodes(root), 1);

    return 0;
}
