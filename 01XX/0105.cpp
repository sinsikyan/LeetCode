#include "nodes.hpp"
#include <unordered_map>
#include <vector>
using namespace std;

TreeNode* buildTreeRecursive(const vector<int>& preorder, int preStart, int preEnd,
                                const vector<int>& inorder, int inStart, int inEnd,
                                unordered_map<int, int>& inorderMap) {
    if (preStart >= preEnd || inStart >= inEnd) return nullptr;

    int rootVal = preorder[preStart];
    int inRootIndex = inorderMap[rootVal];
    int leftSize = inRootIndex - inStart;

    TreeNode* root = new TreeNode(rootVal);
    root->left = buildTreeRecursive(preorder, preStart + 1, preStart + 1 + leftSize,
                                        inorder, inStart, inRootIndex, inorderMap);
    root->right = buildTreeRecursive(preorder, preStart + 1 + leftSize, preEnd,
                                        inorder, inRootIndex + 1, inEnd, inorderMap);
    return root;
}

TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
    unordered_map<int, int> inorderMap;
    for (int i = 0; i < inorder.size(); ++i) {
        inorderMap[inorder[i]] = i;
    }
    return buildTreeRecursive(preorder, 0, preorder.size(), inorder, 0, inorder.size(), inorderMap);
}

#include "assert.hpp"

int main() {
    vector<int> preorder, inorder;
    TreeNode *expected;

    preorder = {3,9,20,15,7};
    inorder = {9,3,15,20,7};
    expected = TreeNode::fromStr("3, 9, 20, null, null, 15, 7");
    ASSERT_CLONE(buildTree(preorder, inorder), expected);

    preorder = {-1};
    inorder = {-1};
    expected = new TreeNode(-1);
    ASSERT_CLONE(buildTree(preorder, inorder), expected);
}