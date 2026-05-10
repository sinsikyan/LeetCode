#include "bencher.hpp"
#include <queue>

using namespace std;

int getMinOps(const string& s, int k) {
    if (k == 1) {
        int flips = 0;
        for (int i = 0; i < s.size(); ++i)
            if (s[i] - '0' == i % 2) ++flips;
        return min(flips, (int)s.size() - flips);
    }
    int res = 0, run = 1;
    for (int i = 1; i < s.size(); ++i) {
        if (s[i] == s[i-1]) ++run;
        else { res += run / (k+1); run = 1; }
    }
    return res + run / (k+1);
}

int minLength(string s, int numOps) {
    int l = 1, r = s.size();
    while (l < r) {
        int m = (l + r) / 2;
        if (getMinOps(s, m) <= numOps) r = m;
        else l = m + 1;
    }
    return l;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(minLength("0110", 1), 2);
    ASSERT_EQ(minLength("001", 0), 2);
    ASSERT_EQ(minLength("00", 2), 1);
    ASSERT_EQ(minLength("0", 1), 1);

    ASSERT_EQ(minLength("000001", 1), 2);
    ASSERT_EQ(minLength("0000", 2), 1);
    ASSERT_EQ(minLength("0101", 0), 1);
}