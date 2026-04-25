#include <vector>
using namespace std;

void rotate(vector<int>& nums, int k) {
    int n = nums.size();
    k %= n;
    int count = 0;  // Number of elements moved

    for (int start = 0; count < n; ++start) {
        int current = start;
        int prev = nums[start];

        do {
            int next = (current + k) % n;
            swap(nums[next], prev);
            current = next;
            count++;
        } while (start != current);
    }
}

#include "assert.hpp"

int main() {
    vector<int> nums, expected;

    nums = {1, 2, 3, 4, 5, 6, 7};
    expected = {5, 6, 7, 1, 2, 3, 4};
    rotate(nums, 3);
    ASSERT_EQ(nums, expected);

    nums = {-1, -100, 3, 99};
    expected = {3, 99, -1, -100};
    rotate(nums, 2);
    ASSERT_EQ(nums, expected);
}