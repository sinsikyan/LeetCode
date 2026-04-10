#include "nodes.hpp"
#include <unordered_map>
#include <vector>
using namespace std;

TreeNode* buildTreeAlgo(
    vector<int>& preorder,
    vector<int>& inorder, 
    int preStart, 
    int preEnd, 
    int inStart, 
    int inEnd,
    unordered_map<int,int>& inorderMap
){
    if (preStart == preEnd) return nullptr;
    if (preStart == preEnd-1) return new TreeNode(preorder[preStart]);

    int ptr =inorderMap[preorder[preStart]];
    int length =ptr-inStart;
    TreeNode* left  =buildTreeAlgo(preorder, inorder, preStart+1, preStart+length+1, inStart, ptr+1, inorderMap);
    TreeNode* right =buildTreeAlgo(preorder, inorder, preStart+length+1, preEnd, ptr+1, inEnd, inorderMap);
    return new TreeNode(preorder[preStart], left, right);
}

TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
    unordered_map<int,int> inorderMap;
    for(int i=0; i<inorder.size(); i++) inorderMap[inorder[i]] =i;
    return buildTreeAlgo(preorder, inorder, 0, preorder.size(), 0, inorder.size(), inorderMap);
}

#include "assert.hpp"

int main() {
    {
        vector<int> preorder = {3,9,20,15,7};
        vector<int> inorder = {9,3,15,20,7};
        TreeNode* expected = new TreeNode(3, new TreeNode(9), 
                                            new TreeNode(20, new TreeNode(15), new TreeNode(7)));
        ASSERT_CLONE(buildTree(preorder, inorder), expected);
    }
    {
        vector<int> preorder = {-1};
        vector<int> inorder = {-1};
        TreeNode* expected = new TreeNode(-1);
        ASSERT_CLONE(buildTree(preorder, inorder), expected);
    }
    return 0;
}