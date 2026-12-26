#include <iostream>
#include "matrix.h"
using namespace std;

int main() {
    Matrix a;
    a.parse("[1 -2.5;4 5.2]");
    cout << "Expected: [1 4;-2.5 5.2]\nActual:   ";
    a.transpose().print();
    return 0;
}