#include <iostream>
#include "matrix.h"
using namespace std;

int main() {
    Matrix a;
    a.parse("[1 -2.5;4 5.2]");
    cout << "Expected: [-9 -15.5;24.8 17.04]\nActual:   ";
    a.power(2).print();
    return 0;
}