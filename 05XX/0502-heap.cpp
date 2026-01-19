#include <queue>
using namespace std;

int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
    priority_queue<pair<int, int>, vector<pair<int,int>>, greater<pair<int,int>>> minheap;
    for (int i=0; i<capital.size(); i++) {
        minheap.push(make_pair(capital[i], profits[i]));
    }

    priority_queue<int> maxheap;
    for (int _i=0; _i<k; _i++) {
        while (!minheap.empty() and minheap.top().first <= w) {
            maxheap.push(minheap.top().second);
            minheap.pop();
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


