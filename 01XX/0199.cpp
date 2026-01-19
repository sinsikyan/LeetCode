#include <vector>
using namespace std;
#include "nodes.hpp"

vector<TreeNode*> getchildren(vector<TreeNode*> parents){
	vector<TreeNode*> re;
	for(TreeNode* parent:parents){
		if (parent->left) re.push_back(parent->left);
		if (parent->right) re.push_back(parent->right);
	}
	return re;
}

vector<int> rightSideView(TreeNode* root) {

	vector<TreeNode*> children;
	if(!root) return {}; else children.push_back(root);
	vector<int> vals;

	while(children.size()>0){
		vals.push_back( children.back()->val );
		children = getchildren(children);
	}

	return vals;
}

#include "assert.hpp"

int main() {
    {
        TreeNode* root = new TreeNode(1);
        root->left = new TreeNode(2);
        root->right = new TreeNode(3);
        root->left->right = new TreeNode(5);
        root->right->right = new TreeNode(4);
        vector<int> expected = {1, 3, 4};
        ASSERT_EQ(rightSideView(root), expected);
    }
    {
        TreeNode* root = new TreeNode(1);
        root->right = new TreeNode(3);
        vector<int> expected = {1, 3};
        ASSERT_EQ(rightSideView(root), expected);
    }
    {
        TreeNode* root = nullptr;
        vector<int> expected = {};
        ASSERT_EQ(rightSideView(root), expected);
    }
    return 0;
}