#include <vector>
using namespace std;

int searchFirst(vector<int>& nums, int target, int first, int last) {
    if (nums.size() == 0) return -1;
    int mid = (first + last) /2;
    if (nums[mid] == target) {
        if (mid-1 == -1 or nums[mid-1] != target) {return mid;}
        return searchFirst(nums, target, first, mid);
    }
    if (first +1 >= last) return -1;
    if (nums[mid] < target) {
        return searchFirst(nums, target, mid, last);
    } else {
        return searchFirst(nums, target, first, mid);
    }
}

int searchLast(vector<int>& nums, int target, int first, int last) {
    if (nums.size() == 0) return -1;
    int mid = (first + last) /2;
    if (nums[mid] == target) {
        if (mid+1 == nums.size() or nums[mid+1] != target) {return mid;}
        return searchLast(nums, target, mid, last);
    }
    if (first +1 >= last) return -1;
    if (nums[mid] < target) {
        return searchLast(nums, target, mid, last);
    } else {
        return searchLast(nums, target, first, mid);
    }
}

vector<int> searchRange(vector<int>& nums, int target) {
    int first = searchFirst(nums, target, 0, nums.size());
    int last = searchLast(nums, target, 0, nums.size());
    return {first, last};
}

#include "assert.hpp"

int main() {
    vector<int> nums = {5,7,7,8,8,10};
    ASSERT_EQ(searchRange(nums, 8), vector<int>({3,4}));
    ASSERT_EQ(searchRange(nums, 6), vector<int>({-1,-1}));
    ASSERT_EQ(searchRange(nums, 4), vector<int>({-1,-1}));
    ASSERT_EQ(searchRange(nums, 5), vector<int>({0,0}));
    ASSERT_EQ(searchRange(nums, 10), vector<int>({5,5}));
    ASSERT_EQ(searchRange(nums, 11), vector<int>({-1,-1}));

    nums = {};
    ASSERT_EQ(searchRange(nums, 0), vector<int>({-1,-1}));

}