#include <iostream>
#include "matrix.h"
using namespace std;

int main() {
    Matrix m;
    bool ok = m.parse("[1 -2.5 3;4 5.25 6]");
    cout << "Valid parse: " << (ok ? "PASS" : "FAIL") << endl;
    Matrix bad;
    bool failOk = !bad.parse("[1 -2.5 10;4 5.2]");
    cout << "Invalid row length caught: " << (failOk ? "PASS" : "FAIL") << endl;
    return 0;
}