#include "nodes.hpp"

int minDepth(TreeNode* root) {
    if (root==nullptr) return 0;
    if (root->left==nullptr and root->right==nullptr) return 1;
    int left = root->left? minDepth(root->left): __INT32_MAX__;
    int right = root->right? minDepth(root->right): __INT32_MAX__;
    return 1+min(left, right);
}

#include "assert.hpp"

int main() {
    TreeNode *root;

    root = TreeNode::fromStr("3,9,20,null,null,15,7");
    ASSERT_EQ(minDepth(root), 2);

    root = TreeNode::fromStr("2,null,3,null,4,null,5,null,6");
    ASSERT_EQ(minDepth(root), 5);

    root = TreeNode::fromStr("");
    ASSERT_EQ(minDepth(root), 0);
}