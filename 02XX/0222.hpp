#include "nodes.hpp"
#include "assert.hpp"

int countNodes(TreeNode* root);

int main() {
    TreeNode* root = TreeNode::fromStr("1, 2, 3, 4, 5, 6");
    ASSERT_EQ(countNodes(root), 6);

    root = nullptr;
    ASSERT_EQ(countNodes(root), 0);

    root = new TreeNode(1);
    ASSERT_EQ(countNodes(root), 1);

    return 0;
}