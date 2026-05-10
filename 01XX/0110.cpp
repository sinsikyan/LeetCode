#include <unordered_map>
#include "nodes.hpp"

int height(TreeNode* node) {
    if (!node) return 0;
    int left = height(node->left);
    if (left == -1) return -1;  // left subtree unbalanced
    int right = height(node->right);
    if (right == -1) return -1; // right subtree unbalanced
    if (abs(left - right) > 1) return -1; // current node unbalanced
    return 1 + max(left, right);
}

bool isBalanced(TreeNode* root) {
    return height(root) != -1;
}

#include "assert.hpp"

int main() {
    TreeNode *root;
    
    root = TreeNode::fromStr("3,9,20,null,null,15,7");
    ASSERT_TRUE(isBalanced(root));

    root = TreeNode::fromStr("1,2,2,3,3,null,null,4,4");
    ASSERT_FALSE(isBalanced(root));

    root = TreeNode::fromStr("1,2,2,3,null,null,3,4,null,null,4");
    ASSERT_FALSE(isBalanced(root));
}