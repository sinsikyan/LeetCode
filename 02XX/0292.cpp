#include <vector>
using namespace std;

bool canWinNim(int n) {
    return n%4!=0;
}

#include "assert.hpp"

int main() {
    ASSERT_TRUE(canWinNim(1));
    ASSERT_TRUE(canWinNim(2));
    ASSERT_FALSE(canWinNim(4));
    ASSERT_FALSE(canWinNim(1348820612));
}

