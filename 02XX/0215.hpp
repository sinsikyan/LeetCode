#include <vector>
#include <stdexcept>
#include "assert.hpp"
using namespace std;

int findKthLargest(const vector<int>& nums, int k);

int main() {
    vector<int> nums;

    nums = {3,2,1,5,6,4};
    ASSERT_EQ(findKthLargest(nums, 2), 5);

    nums = {3,2,3,1,2,4,5,5,6};
    ASSERT_EQ(findKthLargest(nums, 4), 4);
}