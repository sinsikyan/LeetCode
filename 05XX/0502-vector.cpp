#include <queue>
#include <algorithm>
#include <functional>
using namespace std;

int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
    // Pair capital and profit
    vector<pair<int, int>> projects;
    for (int i = 0; i < profits.size(); i++) {
        projects.push_back({capital[i], profits[i]});
    }
    
    // Sort projects by required capital in descending order
    sort(projects.begin(), projects.end(), greater<pair<int,int>>());

    priority_queue<int> maxheap;
    while(k--) {
        while(!projects.empty() and projects.back().first <= w) {
            maxheap.push(projects.back().second);
            projects.pop_back();
        }
        if (maxheap.empty()) return w;
        w +=maxheap.top();
        maxheap.pop();
    }

    return w;
}

#include "assert.hpp"

int main() {
    vector<int> profits, capital;

    profits = {1,2,3};
    capital = {0,1,1};
    ASSERT_EQ(findMaximizedCapital(2, 0, profits, capital), 4);

    profits = {1,2,3};
    capital = {0,1,2};
    ASSERT_EQ(findMaximizedCapital(3, 0, profits, capital), 6);
}
