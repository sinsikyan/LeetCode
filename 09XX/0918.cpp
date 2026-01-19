#include <vector>
#include <algorithm>
using namespace std;

int maxSubarraySumCircular(const vector<int>& nums) {
    int total = 0;
    int max_sum = nums[0], cur_max = 0;
    int min_sum = nums[0], cur_min = 0;

    for (int num : nums) {
        cur_max = max(cur_max + num, num);
        max_sum = max(max_sum, cur_max);

        cur_min = min(cur_min + num, num);
        min_sum = min(min_sum, cur_min);

        total += num;
    }

    // If all numbers are negative, max_sum is the correct answer
    if (max_sum < 0) return max_sum;

    return max(max_sum, total - min_sum);
}

#include "assert.hpp"

int main() {
    {
        vector<int> nums = {1, -2, 3, -2};
        ASSERT_EQ(maxSubarraySumCircular(nums), 3);
    }
    {
        vector<int> nums = {5, -3, 5};
        ASSERT_EQ(maxSubarraySumCircular(nums), 10);
    }
    {
        vector<int> nums = {-3, -2, -3};
        ASSERT_EQ(maxSubarraySumCircular(nums), -2);
    }
    {
        vector<int> nums = {3, -1, 2, -1};
        ASSERT_EQ(maxSubarraySumCircular(nums), 4);
    }
    {
        vector<int> nums = {3, -2, 2, -3};
        ASSERT_EQ(maxSubarraySumCircular(nums), 3);
    }
    return 0;
}