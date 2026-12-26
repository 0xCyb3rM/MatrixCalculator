#include "matrix.h"
#include <iostream>
#include <string>

using namespace std;

void fail() {cout << "ERROR\n";} // Shortcut function for handling the error state

// Reads a line and removes the '\r' of Windows line endings
bool readLine(string& line) {
    if (!getline(cin, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return true;
}

// True if only empty lines are left in the input
bool noMoreInput() {
    string extra;
    while (readLine(extra))
        if (!extra.empty()) return false;
    return true;
}

int main() {
    // Fast I/O
    ios::sync_with_stdio(false); cin.tie(nullptr);

    // Reading matrix A and operation
    string lineA, opLine;
    if (!readLine(lineA)) { fail(); return 0; }
    if (!readLine(opLine) || opLine.size() != 1) { fail(); return 0; }
    
    // Parsing A with the parse method
    Matrix A; if (!A.parse(lineA)) { fail(); return 0; }

    // parsing operation
    char op = opLine[0];
    if (op == '+' || op == '-' || op == '*' || op == '/') { // binary operators (we need another matrix)

        // reading B and parsing it just like A
        string lineB; if (!readLine(lineB)) { fail(); return 0; }
        Matrix B; if (!B.parse(lineB)) { fail(); return 0; }
        if (!noMoreInput()) { fail(); return 0; }

        if (op == '+') {
            if (!A.sameSize(B)) { fail(); return 0; }
            A.add(B).print();
        } 
        else if (op == '-') {
            if (!A.sameSize(B)) { fail(); return 0; }
            A.subtract(B).print();
        } 
        else if (op == '*') {
            if (A.getCols() != B.getRows()) { fail(); return 0; }
            A.multiply(B).print();
        } 
        else { // the division operator '/'
            Matrix res;
            if (!A.divide(B, res)) { fail(); return 0; }
            res.print();
        }
    } 
    else if (op == '^') {
        if (!A.isSquare()) { fail(); return 0; }
        string expStr;
        if (!readLine(expStr) || expStr.empty()) { fail(); return 0; }

        // Verify strictly positive integer
        for (char c : expStr) {
            if (c < '0' || c > '9') { fail(); return 0; }
        }

        // Remove leading zeros, then reject numbers too large for int
        size_t first = expStr.find_first_not_of('0');
        if (first == string::npos || expStr.size() - first > 9) { fail(); return 0; }
        if (!noMoreInput()) { fail(); return 0; }

        int exp = stoi(expStr);
        if (exp <= 0) { fail(); return 0; }
        A.power(exp).print();
    } 
    else if (op == 'T') {
        if (!noMoreInput()) { fail(); return 0; }
        A.transpose().print();
    } 
    else if (op == 'D') {
        if (!noMoreInput()) { fail(); return 0; }
        Complex det;
        if (!A.determinant(det)) { fail(); return 0; }
        cout << det.toString() << "\n";
    } 
    else if (op == 'I') {
        if (!noMoreInput()) { fail(); return 0; }
        Matrix inv;
        if (!A.inverse(inv)) { fail(); return 0; }
        inv.print();
    } 
    else {
        fail();
    }

    return 0;
}