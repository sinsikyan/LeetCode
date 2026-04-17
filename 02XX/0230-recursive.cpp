#include "nodes.hpp"

void inorderTraversal(TreeNode* root, int& count, int k, int& val) {
    if (!root) return;
    inorderTraversal(root->left, count, k, val);
    count++;
    if (count == k) {
        val = root->val;
        return;
    }
    inorderTraversal(root->right, count, k, val);
}

int kthSmallest(TreeNode* root, int k) {
    int count = 0;
    int val = 0;
    inorderTraversal(root, count, k, val);
    return val;
}

#include "assert.hpp"

int main() {
    {
        TreeNode* root = new TreeNode(3);
        root->left = new TreeNode(1);
        root->right = new TreeNode(4);
        root->left->right = new TreeNode(2);
        int k = 1;
        ASSERT_EQ(kthSmallest(root, k), 1);
    }
    {
        TreeNode* root = new TreeNode(5);
        root->left = new TreeNode(3);
        root->right = new TreeNode(6);
        root->left->left = new TreeNode(2);
        root->left->right = new TreeNode(4);
        root->left->left->left = new TreeNode(1);
        int k = 3;
        ASSERT_EQ(kthSmallest(root, k), 3);
    }
    return 0;
}
