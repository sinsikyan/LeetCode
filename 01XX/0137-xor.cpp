#include <vector>
using namespace std;

int singleNumber(vector<int>& nums) {
    int ones = 0;
    int twos = 0;
    for(int  n: nums) {
        ones = (ones^ n) & ~twos;
        twos = (twos ^ n) & ~ ones ;
    }
    return  ones ;
}

#include "assert.hpp"

int main() {
    vector<int> nums;
    nums = {2,2,3,2};
    ASSERT_EQ(singleNumber(nums), 3);
    nums = {0,1,0,1,0,1,99};
    ASSERT_EQ(singleNumber(nums), 99);
    nums = {30000,500,100,30000,100,30000,100};
    ASSERT_EQ(singleNumber(nums), 500);
}