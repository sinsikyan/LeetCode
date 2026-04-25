#include "nodes.hpp"

bool isSameTree(TreeNode* p, TreeNode* q) {
    if (!p && !q) return true;
    if (!p || !q || p->val != q->val) return false;
    return isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
}

#include "assert.hpp"

int main() {
    TreeNode *p, *q;

    p = TreeNode::fromStr("1, 2, 3");
    q = TreeNode::fromStr("1, 2, 3");
    ASSERT_TRUE(isSameTree(p, q));

    p = TreeNode::fromStr("1, 2, null");
    q = TreeNode::fromStr("1, null, 2");
    ASSERT_FALSE(isSameTree(p, q));

    p = TreeNode::fromStr("1, 2, 1");
    q = TreeNode::fromStr("1, 1, 2");
    ASSERT_FALSE(isSameTree(p, q));

    p = nullptr;
    q = nullptr;
    ASSERT_TRUE(isSameTree(p, q));
}