#include "nodes.hpp"

void flattenHelper(TreeNode* root, TreeNode*& prev) {
    if (!root) return;
    flattenHelper(root->right, prev);
    flattenHelper(root->left, prev);
    root->right = prev;
    root->left = nullptr;
    prev = root;
}

void flatten(TreeNode* root) {
    TreeNode* prev = nullptr;
    flattenHelper(root, prev);
}

#include "assert.hpp"

int main() {
    TreeNode *root = TreeNode::fromStr("1, 2, 3, 4, 5, null, 6");
    TreeNode *expected = TreeNode::fromStr("1, null, 2, null, 4, null, 5, null, 3, null, 6");
    flatten(root);
    ASSERT_CLONE(root, expected);
}