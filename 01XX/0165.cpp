#include <string>
#include <vector>

using namespace std;

int compareVersion(string version1, string version2) {
    const int len1 = version1.size();
    const int len2 = version2.size();

    for(int i=0, j=0; i<len1 || j<len2; i++, j++) {
        int v1 = 0;
        int v2 = 0;
        while(i<len1 && version1[i] != '.') {
            v1 = v1 * 10 + (version1[i++] - '0');
        }
        while(j<len2 && version2[j] != '.') {
            v2 = v2 * 10 + (version2[j++] - '0');
        }
        if(v1 != v2) {
            return v1 > v2 ? 1 : -1;
        }
    }
    return 0;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(compareVersion("1.2", "1.10"), -1);
    ASSERT_EQ(compareVersion("1.01", "1.001"), 0);
    ASSERT_EQ(compareVersion("1.0", "1.0.0.0"), 0);
}