int reverseBits(int n) {
    int ans = 0;
    for(int i = 0; i<=31; i++){
        ans = (ans << 1) + (n&1);
        n >>= 1;
    }
    return ans;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(reverseBits(43261596), 964176192);
}