#include <vector>
using namespace std;
#include "nodes.hpp"

vector<int> rightSideView(TreeNode* root) {
    if (!root) return {};

    vector<TreeNode*> currentLevel;
    currentLevel.push_back(root);
    vector<int> view;

    while (!currentLevel.empty()) {
        view.push_back(currentLevel.back()->val); // rightmost node at current level
        vector<TreeNode*> nextLevel;
        for (TreeNode* node : currentLevel) {
            if (node->left) nextLevel.push_back(node->left);
            if (node->right) nextLevel.push_back(node->right);
        }
        currentLevel = nextLevel;
    }

    return view;
}

#include "assert.hpp"

int main() {
    TreeNode *root;
    vector<int> expected;

    root = TreeNode::fromStr("1, 2, 3, null, 5, null, 4");
    expected = {1, 3, 4};
    ASSERT_EQ(rightSideView(root), expected);
    
    root = TreeNode::fromStr("1, null, 3");
    expected = {1, 3};
    ASSERT_EQ(rightSideView(root), expected);
    
    root = nullptr;
    expected = {};
    ASSERT_EQ(rightSideView(root), expected);
}