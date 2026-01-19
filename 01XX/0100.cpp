#include "nodes.hpp"

bool isSameTree(TreeNode* p, TreeNode* q) {
    if (!p && !q) return true;
    if (!p || !q || p->val != q->val) return false;
    return isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
}

#include "assert.hpp"

int main() {
    {
        TreeNode* p = new TreeNode(1, new TreeNode(2), new TreeNode(3));
        TreeNode* q = new TreeNode(1, new TreeNode(2), new TreeNode(3));
        ASSERT_TRUE(isSameTree(p, q));
    }
    {
        TreeNode* p = new TreeNode(1, new TreeNode(2), nullptr);
        TreeNode* q = new TreeNode(1, nullptr, new TreeNode(2));
        ASSERT_FALSE(isSameTree(p, q));
    }
    {
        TreeNode* p = new TreeNode(1, new TreeNode(2), new TreeNode(1));
        TreeNode* q = new TreeNode(1, new TreeNode(1), new TreeNode(2));
        ASSERT_FALSE(isSameTree(p, q));
    }
    {
        TreeNode* p = nullptr;
        TreeNode* q = nullptr;
        ASSERT_TRUE(isSameTree(p, q));
    }
    return 0;
}