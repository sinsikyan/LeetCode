#include <vector>
using namespace std;

vector<int> getConcatenation(vector<int>& nums) {
    vector<int> ans = nums;
    ans.insert(ans.end(),nums.begin(),nums.end());
    return ans;
}

#include "assert.hpp"

int main() {
    vector<int> nums, answer;

    nums = {1,2,1};
    answer = {1,2,1,1,2,1};
    ASSERT_EQ(getConcatenation(nums), answer);

    nums = {1,3,2,1};
    answer = {1,3,2,1,1,3,2,1};
    ASSERT_EQ(getConcatenation(nums), answer);
}