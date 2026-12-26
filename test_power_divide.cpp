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
    Matrix a, expected;
    a.parse("[1 -2.5;4 5.2]");
    expected.parse("[-9 -15.5;24.8 17.04]");
    cout << "Power: " << (same(a.power(2), expected) ? "PASS" : "FAIL") << endl;

    Matrix q;
    bool ok = a.divide(a, q) && same(q, Matrix::identity(2));
    cout << "Divide: " << (ok ? "PASS" : "FAIL") << endl;
    return 0;
}
