#include "nodes.hpp"

TreeNode* restruct(TreeNode* root) {
    if (!root->left and !root->right) return root;
    if (!root->left and root->right) return restruct(root->right);
    if (root->left and !root->right) {
        root->right =root->left;
        root->left =nullptr;
        return restruct(root->right);
    }
    TreeNode* leftT =restruct(root->left);
    leftT->right =root->right;
    root->right =root->left;
    root->left =nullptr;
    return restruct(leftT->right);
}

void flatten(TreeNode* root) {
    if (!root) return;
    restruct(root);
}

#include "assert.hpp"

int main() {
    // Example usage and basic test case
    TreeNode* node4 = new TreeNode(4);
    TreeNode* node5 = new TreeNode(5);
    TreeNode* node6 = new TreeNode(6);
    TreeNode* node2 = new TreeNode(2, node4, node5);
    TreeNode* node3 = new TreeNode(3, nullptr, node6);
    TreeNode* root = new TreeNode(1, node2, node3);

    flatten(root);

    // After flattening, the tree should be:
    // 1 -> 2 -> 4 -> 5 -> 3 -> 6
    ASSERT_EQ(root->val, 1);
    ASSERT_EQ(root->left, nullptr);
    ASSERT_EQ(root->right->val, 2);
    ASSERT_EQ(root->right->left, nullptr);
    ASSERT_EQ(root->right->right->val, 4);
    ASSERT_EQ(root->right->right->left, nullptr);
    ASSERT_EQ(root->right->right->right->val, 5);
    ASSERT_EQ(root->right->right->right->left, nullptr);
    ASSERT_EQ(root->right->right->right->right->val, 3);
    ASSERT_EQ(root->right->right->right->right->left, nullptr);
    ASSERT_EQ(root->right->right->right->right->right->val, 6);
    ASSERT_EQ(root->right->right->right->right->right->left, nullptr);
    ASSERT_EQ(root->right->right->right->right->right->right, nullptr);
}