int rangeBitwiseAnd(int left, int right) {
	int shift = 0;
	while (left < right) {
		left >>= 1;
		right >>= 1;
		shift++;
	}
	return left << shift;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(rangeBitwiseAnd(5,7), 4);
    ASSERT_EQ(rangeBitwiseAnd(0,0), 0);
    ASSERT_EQ(rangeBitwiseAnd(1,2147483647), 0);
    ASSERT_EQ(rangeBitwiseAnd(2147483646,2147483647), 2147483646);
}