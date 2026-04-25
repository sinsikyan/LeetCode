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

#include "0230.hpp"