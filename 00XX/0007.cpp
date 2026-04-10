#include <cmath>
#include <climits>

int reverse(int x) {
	long rev = 0;  // use long long to detect overflow
	while (x != 0) {
		int digit = x % 10;
		x /= 10;
		rev = rev * 10 + digit;
		if (rev < INT_MIN || rev > INT_MAX) {
			return 0;  // overflow check
		}
	}
	return (int)rev;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(reverse(123), 321);
    ASSERT_EQ(reverse(-123), -321);
    ASSERT_EQ(reverse(120), 21);
    ASSERT_EQ(reverse(1534236469), 0);
    ASSERT_EQ(reverse(-2147483648), 0);
}