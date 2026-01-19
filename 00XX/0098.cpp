#include "nodes.hpp"

bool isValidBST(TreeNode* root, TreeNode*& prevNode) {
    if (!root) return true;
    if (!isValidBST(root->left, prevNode)) return false;
    if (prevNode && prevNode->val >= root->val) return false;
    prevNode = root;
    return isValidBST(root->right, prevNode);
}

bool isValidBST(TreeNode* root) {
    TreeNode* prevNode = nullptr;
    return isValidBST(root, prevNode);
}

#include "assert.hpp"

int main() {
    {
        TreeNode* root = new TreeNode(2);
        root->left = new TreeNode(1);
        root->right = new TreeNode(3);
        ASSERT_TRUE(isValidBST(root));
    }
    {
        TreeNode* root = new TreeNode(5);
        root->left = new TreeNode(1);
        root->right = new TreeNode(4);
        root->right->left = new TreeNode(3);
        root->right->right = new TreeNode(6);
        ASSERT_FALSE(isValidBST(root));
    }
    {
        TreeNode* root = new TreeNode(10);
        root->left = new TreeNode(5);
        root->right = new TreeNode(15);
        root->right->left = new TreeNode(6);
        root->right->right = new TreeNode(20);
        ASSERT_FALSE(isValidBST(root));
    }
    return 0;
}