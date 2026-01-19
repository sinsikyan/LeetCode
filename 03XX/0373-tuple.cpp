#include <vector>
#include <queue>
#include <tuple>
using namespace std;

vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
    priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<tuple<int,int,int>>> minheap;

    for (int i = 0; i < nums1.size(); i++) {
        minheap.emplace(nums1[i] + nums2[0], i, 0);
    }

    vector<vector<int>> result;
    for (int _k = 0; _k < k && !minheap.empty(); _k++) {
        auto [sum, i, j] = minheap.top();
        minheap.pop();
        result.push_back({nums1[i], nums2[j]});
        if (j + 1 < nums2.size()) {
            minheap.emplace(nums1[i] + nums2[j+1], i, j+1);
        }
    }
    return result;
}

#include "assert.hpp"
#include "bencher.hpp"

int main() {
    BenchScope bencher("vector<tuple> impl");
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