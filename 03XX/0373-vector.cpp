#include <queue>
#include <unordered_set>
using namespace std;

vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
    auto comparator = [](const vector<int>& a, const vector<int>& b){
        return a[0] > b[0];
    };

    priority_queue<vector<int>, vector<vector<int>>, decltype(comparator)> minheap;
    for (int i=0; i<nums1.size(); i++) {
        minheap.push({nums1[i] + nums2[0], i, 0});
    }

    vector<vector<int>> result;
    for (int _k=0; _k<k; _k++) {
        vector<int> top = minheap.top();
        minheap.pop();
        result.push_back({nums1[top[1]], nums2[top[2]]});
        if (top[2]+1<nums2.size()) minheap.push({nums1[top[1]] + nums2[top[2]+1], top[1], top[2]+1  });
    }
    return result;
}

#include "assert.hpp"
#include "bencher.hpp"

int main() {
    BenchScope bencher("vector<vector> impl");
    vector<int> nums1, nums2;
    vector<vector<int>> answer;

    nums1 = {1,7,11};
    nums2 = {2,4,6};
    answer = {{1,2}, {1,4}, {1,6}};
    ASSERT_EQ(kSmallestPairs(nums1, nums2, 3), answer);

    nums1 = {1,1,2};
    nums2 = {1,2,3};
    answer = {{1,1}, {1,1}};
    ASSERT_EQ(kSmallestPairs(nums1, nums2, 2), answer);
}