#include "nodes.hpp"
#include <unordered_map>
#include <vector>
using namespace std;

TreeNode* buildTreeAlgo(
    vector<int>& inorder,
    vector<int>& postorder,
    int inStart, 
    int inEnd,
    int postStart,
    int postEnd,
    unordered_map<int,int>& inorderMap
){
    if (postStart == postEnd) return nullptr;
    if (postStart == postEnd -1) return new TreeNode(postorder[postStart]);

    int ptr =inorderMap[postorder[postEnd-1]];
    int length =ptr -inStart;
    TreeNode* left  =buildTreeAlgo(inorder, postorder, inStart, ptr, postStart, postStart+length, inorderMap);
    TreeNode* right =buildTreeAlgo(inorder, postorder, ptr+1, inEnd, postStart+length, postEnd-1, inorderMap);
    return new TreeNode(postorder[postEnd-1], left, right);
}

TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
    unordered_map<int,int> inorderMap;
    for(int i=0; i<inorder.size(); i++) inorderMap[inorder[i]] =i;
    return buildTreeAlgo(inorder, postorder, 0, inorder.size(), 0, postorder.size(), inorderMap);
}

#include "assert.hpp"

int main() {
    {
        vector<int> inorder = {9,3,15,20,7};
        vector<int> postorder = {9,15,7,20,3};
        TreeNode* expected = new TreeNode(3, new TreeNode(9), 
                                            new TreeNode(20, new TreeNode(15), new TreeNode(7)));
        ASSERT_CLONE(buildTree(inorder, postorder), expected);
    }
    {
        vector<int> inorder = {-1};
        vector<int> postorder = {-1};
        TreeNode* expected = new TreeNode(-1);
        ASSERT_CLONE(buildTree(inorder, postorder), expected);
    }
    return 0;
}