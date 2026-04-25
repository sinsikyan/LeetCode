#include <stack>
#include "nodes.hpp"
#include "assert.hpp"
using namespace std;

int kthSmallest(TreeNode* root, int k);

int main() {
    TreeNode *root = TreeNode::fromStr("3, 1, 4, null, 2");
    ASSERT_EQ(kthSmallest(root, 1), 1);

    root = TreeNode::fromStr("5, 3, 6, 2, 3, null, null, 1");
    ASSERT_EQ(kthSmallest(root, 3), 3);
}