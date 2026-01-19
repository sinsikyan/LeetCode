#include <iostream>
using namespace std;

int trailingZeroes(int n){
    int cnt = 0;
    while(n>0){
        n = n/5;
        cnt+=n;
    }
    return cnt;
}

#include "assert.hpp"

int main() {
    int n;

    ASSERT_EQ(trailingZeroes(30), 7);
    ASSERT_EQ(trailingZeroes(3), 0);
    ASSERT_EQ(trailingZeroes(5), 1);
    ASSERT_EQ(trailingZeroes(0), 0);
}
