#include <vector>
#include <array>
#include <iostream>
#include "assert.hpp"
using namespace std;

int singleNumber(vector<int>& nums);

int main() {
    vector<int> nums;
    nums = {2,2,3,2};
    ASSERT_EQ(singleNumber(nums), 3);
    nums = {0,1,0,1,0,1,99};
    ASSERT_EQ(singleNumber(nums), 99);
    nums = {30000,500,100,30000,100,30000,100};
    ASSERT_EQ(singleNumber(nums), 500);
}