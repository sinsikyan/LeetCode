double myPow(double x, long n) {
    if (n == 0) return 1;
    if (n < 0) return 1 / myPow(x, -n);
    if (n % 2 == 0) return myPow(x * x, n / 2);
    return x * myPow(x * x, (n - 1) / 2);
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(myPow(2, 10), 1024);
    ASSERT_TRUE(abs(myPow(2.1, 3) - 9.261) < 1e-6);
    ASSERT_EQ(myPow(2, -2), 0.25);
}