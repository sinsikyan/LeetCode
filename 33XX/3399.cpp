#include "bencher.hpp"
#include <queue>

using namespace std;

int minLength(string s, int numOps) {
    //if (s.length() == 1) return 1;

    // length, start
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> minheap;
    char prev = s[0];
    int length = 1;

    for (int i=1; i<s.size(); i++) {
        if (s[i] == prev) {
            length ++;
        } else {
            minheap.push(make_pair(length, i));
            if (minheap.size() > numOps+1) {
                minheap.pop();
            }
            length = 1;
            prev = s[i];
        }
    }
    minheap.push(make_pair(length, s.size()-length));

    // length/count (len), length, count
    priority_queue<tuple<int, int, int>> maxheap;
    while (!minheap.empty()) {
        int length, count;
        tie(length, count) = minheap.top();
        minheap.pop();
        maxheap.push(make_tuple(length, length, 1));
    }

    while (numOps--) {
        int len, length, count;
        tie(len, length, count) = maxheap.top();
        maxheap.pop();
        len = length / (count +1);
        len = len==0 ? 1 : len;
        maxheap.push(make_tuple(len, length, count+1));
    }

    return get<0>(maxheap.top());
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(minLength("0110", 1), 2);
    ASSERT_EQ(minLength("001", 0), 2);
    ASSERT_EQ(minLength("00", 2), 1);
    ASSERT_EQ(minLength("0", 1), 1);

    ASSERT_EQ(minLength("000001", 1), 2);
    ASSERT_EQ(minLength("0000", 2), 1);
    ASSERT_EQ(minLength("0101", 0), 1);
}