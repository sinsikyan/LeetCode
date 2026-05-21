#include <vector>
#include <unordered_set>
using namespace std;

bool containsDuplicate(vector<int>& nums) {
    unordered_set<int> occured;
    for (int n: nums) {
        if (occured.contains(n)) return true;
        occured.insert(n);
    }
    return false;
}

#include "assert.hpp"

int main() {
    vector<int> input;
    
    input = {1,2,3,1};
    ASSERT_TRUE(containsDuplicate(input));

    input = {1,2,3,4};
    ASSERT_FALSE(containsDuplicate(input));

    input = {1,1,1,3,3,4,3,2,4,2};
    ASSERT_TRUE(containsDuplicate(input));
}