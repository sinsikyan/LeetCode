#include "nodes.hpp"
#include <unordered_map>
#include <vector>
using namespace std;

TreeNode* buildTreeAlgo(
    const vector<int>& inorder,
    const vector<int>& postorder,
    int inStart,
    int inEnd,
    int postStart,
    int postEnd,
    unordered_map<int,int>& inorderMap
) {
    if (postStart >= postEnd) return nullptr;

    int rootVal = postorder[postEnd - 1];
    int inRootIndex = inorderMap[rootVal];
    int leftSize = inRootIndex - inStart;

    TreeNode* root = new TreeNode(rootVal);
    // Build left subtree
    root->left = buildTreeAlgo(inorder, postorder, inStart, inRootIndex, postStart, postStart + leftSize, inorderMap);
    // Build right subtree
    root->right = buildTreeAlgo(inorder, postorder, inRootIndex + 1, inEnd, postStart + leftSize, postEnd - 1, inorderMap);
    return root;
}

TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
    unordered_map<int,int> inorderMap;
    for (int i = 0; i < inorder.size(); ++i) {
        inorderMap[inorder[i]] = i;
    }
    return buildTreeAlgo(inorder, postorder, 0, inorder.size(), 0, postorder.size(), inorderMap);
}

#include "assert.hpp"

int main() {
    vector<int> inorder, postorder;
    TreeNode *expected;

    inorder = {9,3,15,20,7};
    postorder = {9,15,7,20,3};
    expected = TreeNode::fromStr("3, 9, 20, null, null, 15, 7");
    ASSERT_CLONE(buildTree(inorder, postorder), expected);
    
    inorder = {-1};
    postorder = {-1};
    expected = new TreeNode(-1);
    ASSERT_CLONE(buildTree(inorder, postorder), expected);
}