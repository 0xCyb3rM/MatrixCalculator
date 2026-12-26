#include <iostream>
#include <cmath>
#include "matrix.h"
using namespace std;

// Compares two matrices, allowing a small rounding difference
bool same(const Matrix& x, const Matrix& y) {
    if (!x.sameSize(y)) return false;
    for (int i = 0; i < x.getRows(); ++i)
        for (int j = 0; j < x.getCols(); ++j)
            if ((x.get(i, j) - y.get(i, j)).abs() > 0.001f) return false;
    return true;
}

int main() {
    Matrix a, b, c, expected;

    // 1. sameSize
    a.parse("[1 -2.5;4 5.2]");
    b.parse("[3 1;-2 0.8]");
    c.parse("[1 2 3;4 5 6]");
    cout << "sameSize (equal): " << (a.sameSize(b) ? "PASS" : "FAIL") << endl;
    cout << "sameSize (diff):  " << (!a.sameSize(c) ? "PASS" : "FAIL") << endl;

    // 2. add
    expected.parse("[4 -1.5;2 6]");
    cout << "Add:       " << (same(a.add(b), expected) ? "PASS" : "FAIL") << endl;

    // 3. subtract
    expected.parse("[-2 -3.5;6 4.4]");
    cout << "Subtract:  " << (same(a.subtract(b), expected) ? "PASS" : "FAIL") << endl;

    // 4. transpose
    expected.parse("[1 4;-2.5 5.2]");
    cout << "Transpose: " << (same(a.transpose(), expected) ? "PASS" : "FAIL") << endl;

    return 0;
}
