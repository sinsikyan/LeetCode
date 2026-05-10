#include <string>
using namespace std;

string convertToTitle(int columnNumber) {
    columnNumber -= 1;
    if (columnNumber<0) return "";
    return "" + convertToTitle(columnNumber/26) + (char)('A'+columnNumber%26);
}

#include "0168.hpp"