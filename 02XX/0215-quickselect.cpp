#include <vector>
#include <stdexcept>
using namespace std;

int findKthLargest(const vector<int>& nums, int k) {
    if (nums.empty()) throw invalid_argument("Empty array");

    int pivot = nums[rand() % nums.size()];
    vector<int> smaller, larger;
    int countEqual = 0;

    for (int x : nums) {
        if (x == pivot) {
            countEqual++;
            continue;
        }
        if (x < pivot) {
            smaller.push_back(x);
        } else {
            larger.push_back(x);
        }
    }

    int countLarger = larger.size();

    if (k <= countLarger) {
        return findKthLargest(larger, k);
    }
    if (k <= countLarger + countEqual) {
        return pivot;
    }
    return findKthLargest(smaller, k - countLarger - countEqual);
}

#include "assert.hpp"

int main() {
    vector<int> nums;

    nums = {3,2,1,5,6,4};
    ASSERT_EQ(findKthLargest(nums, 2), 5);

    nums = {3,2,3,1,2,4,5,5,6};
    ASSERT_EQ(findKthLargest(nums, 4), 4);
}
