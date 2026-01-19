#include <vector>
using namespace std;

void algo(
    int n, int k, int i,
    vector<int>& current,
    vector<vector<int>>& result
) {
    if (current.size()==k) {result.push_back(current); return;}
    for (int v=i; v<=n; v++) {
        current.push_back(v);
        algo(n, k, v+1, current, result);
        current.pop_back();
    }
}

vector<vector<int>> combine(int n, int k) {
    vector<int> current;
    vector<vector<int>> result;
    algo(n, k, 1, current, result);
    return result;
}

#include "assert.hpp"

int main() {
    {
        int n = 4, k = 2;
        vector<vector<int>> expected = {
            {1,2},{1,3},{1,4},
            {2,3},{2,4},
            {3,4}
        };
        ASSERT_EQ(combine(n, k), expected);
    }
    {
        int n = 1, k = 1;
        vector<vector<int>> expected = {
            {1}
        };
        ASSERT_EQ(combine(n, k), expected);
    }
    return 0;
}