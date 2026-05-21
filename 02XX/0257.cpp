#include <vector>
#include <string>
#include "nodes.hpp"
using namespace std;

vector<string> binaryTreePaths(TreeNode* root) {
    if (root == nullptr) {
        return {};
    }

    if (root->left == nullptr && root->right == nullptr) {
        return { to_string(root->val) };
    }

    vector<string> paths;
    vector<string> leftPaths  = binaryTreePaths(root->left);
    vector<string> rightPaths = binaryTreePaths(root->right);

    paths.insert(paths.end(), leftPaths.begin(), leftPaths.end());
    paths.insert(paths.end(), rightPaths.begin(), rightPaths.end());

    for (string& path : paths) {
        path = to_string(root->val) + "->" + path;
    }

    return paths;
}


#include "assert.hpp"

int main() {
    TreeNode *root;

    root = TreeNode::fromStr("1,2,3,null,5");
    vector<string> answer = {"1->2->5","1->3"};
    vector<string> solution = binaryTreePaths(root);
    ASSERT_EQ(solution, answer);
}