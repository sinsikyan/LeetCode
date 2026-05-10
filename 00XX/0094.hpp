#include <stack>
#include "nodes.hpp"
#include "assert.hpp"

vector<int> inorderTraversal(TreeNode* root);

int main() {
    TreeNode *root;
    vector<int> vec;

    root = TreeNode::fromStr("1,null,2,3");
    vec = {1,3,2};
    ASSERT_EQ(inorderTraversal(root), vec);
}