#include <string>
#include <algorithm>
using namespace std;

string convertToTitle(int columnNumber) {
    string result;
    while (columnNumber > 0) {
        columnNumber--; // shift to 0-based
        result.push_back('A' + columnNumber % 26);
        columnNumber /= 26;
    }
    reverse(result.begin(), result.end());
    return result;
}

#include "0168.hpp"