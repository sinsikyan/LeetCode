#include <vector>
#include <climits>
#include <stdexcept>
using namespace std;

double recursiveMedianHelper(vector<int>& nums1, vector<int>& nums2, int low, int high) {
    int x = nums1.size();
    int y = nums2.size();

    if (low > high) {
        throw invalid_argument("Input arrays are not sorted or invalid.");
    }

    int partitionX = (low + high) / 2;
    int partitionY = (x + y + 1) / 2 - partitionX;

    int maxLeftX = (partitionX == 0) ? INT_MIN : nums1[partitionX - 1];
    int minRightX = (partitionX == x) ? INT_MAX : nums1[partitionX];

    int maxLeftY = (partitionY == 0) ? INT_MIN : nums2[partitionY - 1];
    int minRightY = (partitionY == y) ? INT_MAX : nums2[partitionY];

    if (maxLeftX <= minRightY && maxLeftY <= minRightX) {
        if ((x + y) % 2 == 0) {
            return (double)(max(maxLeftX, maxLeftY) + min(minRightX, minRightY)) / 2;
        } else {
            return (double)max(maxLeftX, maxLeftY);
        }
    } else if (maxLeftX > minRightY) {
        return recursiveMedianHelper(nums1, nums2, low, partitionX - 1);
    } else {
        return recursiveMedianHelper(nums1, nums2, partitionX + 1, high);
    }
}

double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
    if (nums1.size() > nums2.size()) {
        return findMedianSortedArrays(nums2, nums1); // Ensure nums1 is smaller
    }
    return recursiveMedianHelper(nums1, nums2, 0, nums1.size());
}

#include "assert.hpp"

int main() {
    cout << "=== Test Recursion Implementation ===\n";
    vector<int> nums1, nums2;

    nums1 = {1, 3};
    nums2 = {2};
    ASSERT_EQ(findMedianSortedArrays(nums1, nums2), 2.0);

    nums1 = {1, 2};
    nums2 = {3, 4};
    ASSERT_EQ(findMedianSortedArrays(nums1, nums2), 2.5);

    nums1 = {0, 0};
    nums2 = {0, 0};
    ASSERT_EQ(findMedianSortedArrays(nums1, nums2), 0.0);

    nums1 = {};
    nums2 = {1};
    ASSERT_EQ(findMedianSortedArrays(nums1, nums2), 1.0);

    nums1 = {2};
    nums2 = {};
    ASSERT_EQ(findMedianSortedArrays(nums1, nums2), 2.0);  
}