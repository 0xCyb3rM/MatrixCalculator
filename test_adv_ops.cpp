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
    Complex d;
    bool detOk = a.determinant(d) && (d - Complex(15.2f)).abs() < 0.001f;
    cout << "Det Expected: 15.2 | Actual: " << d.toString() << endl;
    cout << (detOk ? "PASS" : "FAIL") << endl;

    Matrix inv;
    expected.parse("[0.3421 0.1645;-0.2632 0.0658]");
    bool invOk = a.inverse(inv) && same(inv, expected);
    cout << "Inv Expected: [0.3421 0.1645;-0.2632 0.0658]\nInv Actual:   ";
    inv.print();
    cout << (invOk ? "PASS" : "FAIL") << endl;

    // A singular matrix has no inverse
    Matrix s, none;
    s.parse("[100 200 300;400 500 600;700 800 900]");
    cout << "Singular rejected: " << (!s.inverse(none) ? "PASS" : "FAIL") << endl;
    return 0;
}
