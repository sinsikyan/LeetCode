#include <vector>
#include <queue>
#include <tuple>
#include "assert.hpp"
using namespace std;

vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k);

int main() {
    vector<int> nums1, nums2;
    vector<vector<int>> answer;

    nums1 = {1,7,11};
    nums2 = {2,4,6};
    answer = {{1,2}, {1,4}, {1,6}};
    ASSERT_EQ(kSmallestPairs(nums1, nums2, 3), answer);

    nums1 = {1,1,2};
    nums2 = {1,2,3};
    answer = {{1,1}, {1,1}};
    ASSERT_EQ(kSmallestPairs(nums1, nums2, 2), answer);
}