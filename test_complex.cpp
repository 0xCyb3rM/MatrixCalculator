#include <iostream>
#include "complex.h"
using namespace std;

int main() {
    Complex a, b;
    Complex::parse("3+4i", a);
    Complex::parse("1-2i", b);
    cout << "Expected: 4+2i | Actual: " << (a + b).toString() << endl;
    cout << ((a + b).toString() == "4+2i" ? "PASS" : "FAIL") << endl;
    return 0;
}