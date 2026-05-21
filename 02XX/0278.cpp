int bad = 1;

bool isBadVersion(int version) {
    return version>=bad;
}

int firstBadVersion(int end, int begin =1) {
    int middle = ((long)begin+end) /2;
    if (isBadVersion(middle)) {
        if (begin==middle) return begin;
        return firstBadVersion(middle, begin);
    } else {
        return firstBadVersion(end, middle+1);
    }
}

#include "assert.hpp"

int main() {
    bad =4;
    ASSERT_EQ(firstBadVersion(5), bad);

    bad =1;
    ASSERT_EQ(firstBadVersion(1), bad);

    bad =2;
    ASSERT_EQ(firstBadVersion(3), bad);

    bad =1702766719;
    ASSERT_EQ(firstBadVersion(2126753390), bad);
}