#include "nodes.hpp"
#include <stack>

vector<int> postorderTraversal(TreeNode* root) {
    vector<int> postorder;
    stack<TreeNode*> st;
    TreeNode* lastVisited = nullptr;
    TreeNode* curr = root;

    while (curr || !st.empty()) {
        if (curr) {
            st.push(curr);
            curr = curr->left; // go left
        } else {
            TreeNode* node = st.top();
            if (node->right && lastVisited != node->right) {
                // go right if not yet visited
                curr = node->right;
            } else {
                postorder.push_back(node->val);
                lastVisited = node;
                st.pop();
            }
        }
    }
    return postorder;
}

#include "assert.hpp"

int main() {
    TreeNode *root;
    vector<int> postorder;

    root = TreeNode::fromStr("1,null,2,3");
    postorder = {3,2,1};
    ASSERT_EQ(postorderTraversal(root), postorder);

    root = TreeNode::fromStr("1,2,3,4,5,null,8,null,null,6,7,9");
    postorder = {4,6,7,5,2,9,8,3,1};
    ASSERT_EQ(postorderTraversal(root), postorder);

    root = TreeNode::fromStr("");
    postorder = {};
    ASSERT_EQ(postorderTraversal(root), postorder);

    root = TreeNode::fromStr("1");
    postorder = {1};
    ASSERT_EQ(postorderTraversal(root), postorder);
}