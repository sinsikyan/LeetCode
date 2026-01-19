int hammingWeight(int n) {
    int cout =0;
    for (int i=0; i<32; i++) {
        cout += n>>i & 1;
    }
    return cout;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(hammingWeight(11), 3);
    ASSERT_EQ(hammingWeight(128), 1);
}