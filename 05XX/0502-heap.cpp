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

#include "0502.hpp"