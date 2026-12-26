#include <iostream>
#include "matrix.h"
using namespace std;

int main() {
    Matrix a, inv;
    a.parse("[1 -2.5;4 5.2]");
    Complex d;
    a.determinant(d);
    cout << "Det Expected: 15.2 | Actual: " << d.toString() << endl;
    a.inverse(inv);
    cout << "Inv Expected: [0.3421 0.1645;-0.2632 0.0658]\nInv Actual:   ";
    inv.print();
    return 0;
}