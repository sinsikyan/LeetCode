#pragma once
#include <vector>
#include "assert.hpp"
using namespace std;

double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2);

int main() {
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