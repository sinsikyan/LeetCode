bool isUgly(int n) {
    if (n==0) return false;
    if (n==1) return true;
    if (n%2==0) return isUgly(n/2);
    if (n%3==0) return isUgly(n/3);
    if (n%5==0) return isUgly(n/5);
    return false;
}

#include "assert.hpp"

int main() {
    ASSERT_TRUE(isUgly(6));
    ASSERT_TRUE(isUgly(1));
    ASSERT_FALSE(isUgly(14));
    ASSERT_FALSE(isUgly(-2147483648));
    ASSERT_FALSE(isUgly(0));
}



/*

0 true
1 true
2 true
3 true
4 true
5 true
6 true
7 true
8 

*/