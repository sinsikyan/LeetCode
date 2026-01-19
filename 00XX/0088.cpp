#include <vector>
using namespace std;

void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
	int i = m - 1;      // End index of nums1
	int j = n - 1;      // End index of nums2
	int k = m + n - 1;  // Iterate from end index of nums1 (merge)

	while (j >= 0)
		if (i >= 0 && nums1[i] > nums2[j])
			nums1[k--] = nums1[i--];
		else // Note that this section will also run when elements of nums1 run out and have to copy elements of nums2 to nums1
			nums1[k--] = nums2[j--];
}

#include "assert.hpp"

int main() {
    vector<int> nums1 = {1,2,3,0,0,0};
    vector<int> nums2 = {2,5,6};
    merge(nums1, 3, nums2, 3);
    ASSERT_EQ(nums1, (vector<int> {1,2,2,3,5,6}));

    nums1 = {1};
    nums2 = {};
    merge(nums1, 1, nums2, 0);
    ASSERT_EQ(nums1, (vector<int> {1}));

    nums1 = {0};
    nums2 = {1};
    merge(nums1, 0, nums2, 1);
    ASSERT_EQ(nums1, (vector<int> {1}));
}