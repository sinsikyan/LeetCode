#include "nodes.hpp"
#include <stack>
using namespace std;

int kthSmallest(TreeNode* root, int k) {
    stack<TreeNode*> st;
    while (true) {
        while (root) {
            st.push(root);
            root = root->left;
        }
        root = st.top(); st.pop();
        if (--k == 0) return root->val;
        root = root->right;
    }
}

#include "assert.hpp"

int main() {
    {
        TreeNode* root = new TreeNode(3);
        root->left = new TreeNode(1);
        root->right = new TreeNode(4);
        root->left->right = new TreeNode(2);
        int k = 1;
        ASSERT_EQ(kthSmallest(root, k), 1);
    }
    {
        TreeNode* root = new TreeNode(5);
        root->left = new TreeNode(3);
        root->right = new TreeNode(6);
        root->left->left = new TreeNode(2);
        root->left->right = new TreeNode(4);
        root->left->left->left = new TreeNode(1);
        int k = 3;
        ASSERT_EQ(kthSmallest(root, k), 3);
    }
    return 0;
}
