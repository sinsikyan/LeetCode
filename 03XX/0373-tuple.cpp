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

#include "0373.hpp"