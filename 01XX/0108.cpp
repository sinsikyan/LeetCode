#include <vector>
#include "nodes.hpp"
using namespace std;

void algo(
    TreeNode*& node, 
    vector<int>& nums,
    int s, int e
) {
    if (s==e) {
        node = nullptr;
        return;
    }
    int mid = (s+e)/2;
    node = new TreeNode(nums[mid]);
    algo(node->left, nums, s, mid);
    algo(node->right, nums, mid+1, e);
}

TreeNode* sortedArrayToBST(vector<int>& nums) {
    TreeNode* root;
    algo(root, nums, 0, nums.size());
    return root;
}

#include "assert.hpp"

int main() {
    vector<int> nums;
    TreeNode *expected;

    nums = {-10,-3,0,5,9};
    expected = TreeNode::fromStr("0, -3, 9, -10, null, 5, null");
    ASSERT_CLONE(sortedArrayToBST(nums), expected);

    nums = {1,3};
    expected = TreeNode::fromStr("3, 1, null");
    ASSERT_CLONE(sortedArrayToBST(nums), expected);
}