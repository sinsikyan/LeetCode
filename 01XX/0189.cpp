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
    vector<int> nums1 = {1, 2, 3, 4, 5, 6, 7};
    rotate(nums1, 3);
    ASSERT_EQ(nums1, vector<int>({5, 6, 7, 1, 2, 3, 4}));

    vector<int> nums2 = {-1, -100, 3, 99};
    rotate(nums2, 2);
    ASSERT_EQ(nums2, vector<int>({3, 99, -1, -100}));
}