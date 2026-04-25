#include <queue>
#include "assert.hpp"
using namespace std;

int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital);

int main() {
    vector<int> profits, capital;

    profits = {1,2,3};
    capital = {0,1,1};
    ASSERT_EQ(findMaximizedCapital(2, 0, profits, capital), 4);

    profits = {1,2,3};
    capital = {0,1,2};
    ASSERT_EQ(findMaximizedCapital(3, 0, profits, capital), 6);
}