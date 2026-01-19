#include <vector>
#include <string>
#include <algorithm>
using namespace std;

string largestNumber(vector<int>& nums) {
    vector<string> vec;
    for (int n: nums) vec.push_back(to_string(n));
    sort(vec.begin(), vec.end(), [](auto a, auto b) {
        return a + b > b + a;
    });
    if(vec[0] == "0") return "0";
    string ans;
    for (string s:vec) ans.append(s);
    return ans;    
}

#include "assert.hpp"

int main() {
    {
        vector<int> nums = {10,2};
        ASSERT_EQ(largestNumber(nums), "210");
    }
    {
        vector<int> nums = {3,30,34,5,9};
        ASSERT_EQ(largestNumber(nums), "9534330");
    }
    {
        vector<int> nums = {1};
        ASSERT_EQ(largestNumber(nums), "1");
    }
    {
        vector<int> nums = {10};
        ASSERT_EQ(largestNumber(nums), "10");
    }
    {
        vector<int> nums = {0,0};
        ASSERT_EQ(largestNumber(nums), "0");
    }
    return 0;
}