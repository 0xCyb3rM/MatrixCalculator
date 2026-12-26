#ifndef MATRIX_H
#define MATRIX_H

#include "complex.h"
#include <iostream>

using namespace std;

const int MAX_SIZE = 100;

class Matrix {
private:
    Complex data[MAX_SIZE][MAX_SIZE];
    int rows;
    int cols;

public:
    Matrix(int r = 0, int c = 0) : rows(r), cols(c) {} // constructor with parameter list

    // getters
    int getRows() const { return rows; }
    int getCols() const { return cols; }
    Complex get(int r, int c) const { return data[r][c]; }

    bool isSquare() const { return rows > 0 && rows == cols; }
    bool sameSize(const Matrix& o) const { return rows == o.rows && cols == o.cols; }

    // setter
    void set(int r, int c, const Complex& val) { data[r][c] = val; }

    static Matrix identity(int n) {
        Matrix res(n, n);
        for (int i = 0; i < n; ++i)
            res.data[i][i] = Complex(1.0, 0.0);
        return res;
    }

    // Parses "[1 2.5 3;-5 0 4]", returns false on errors
    bool parse(const string& input) {
        if (input.size() < 2 || input.front() != '[' || input.back() != ']') return false;

        string inner = input.substr(1, input.size() - 2);
        if (inner.empty()) return false;

        rows = 0;
        cols = -1;

        size_t start = 0;
        while (start <= inner.size()) {
            size_t semi = inner.find(';', start);
            string rowStr = (semi == string::npos)
                            ? inner.substr(start)
                            : inner.substr(start, semi - start);

            if (rowStr.empty() || rows >= MAX_SIZE) return false;

            // Reject leading/trailing spaces or double spaces inside a row
            if (rowStr.front() == ' ' || rowStr.back() == ' ') return false;

            int currentCols = 0;
            size_t tokStart = 0;
            while (tokStart <= rowStr.size()) {
                size_t spacePos = rowStr.find(' ', tokStart);
                string token = (spacePos == string::npos)
                        ? rowStr.substr(tokStart)
                        : rowStr.substr(tokStart, spacePos - tokStart);

                if (token.empty() || currentCols >= MAX_SIZE) return false;

                Complex val;
                if (!Complex::parse(token, val)) return false;
                data[rows][currentCols++] = val;

                if (spacePos == string::npos) break;
                tokStart = spacePos + 1;
            }

            if (cols == -1) cols = currentCols;
            else if (currentCols != cols) return false; // Inconsistent column count

            rows++;
            if (semi == string::npos) break;
            start = semi + 1;
        }

        return (rows > 0 && cols > 0);
    }

    // Prints matrix with zero extra spaces or text
    void print() const {
        cout << "[";
        for (int i = 0; i < rows; ++i) {
            if (i > 0) cout << ";";
            for (int j = 0; j < cols; ++j) {
                if (j > 0) cout << " ";
                cout << data[i][j].toString();
            }
        }
        cout << "]\n";
    }

    // --- Basic Operations ---
    Matrix add(const Matrix& o) const {
        Matrix res(rows, cols);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                res.data[i][j] = data[i][j] + o.data[i][j];
        return res;
    }

    Matrix subtract(const Matrix& o) const {
        Matrix res(rows, cols);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                res.data[i][j] = data[i][j] - o.data[i][j];
        return res;
    }

    Matrix multiply(const Matrix& o) const {
        Matrix res(rows, o.cols);
        // i-k-j loop order is cache-friendly (significantly faster for 100x100)
        for (int i = 0; i < rows; ++i) {
            for (int k = 0; k < cols; ++k) {
                Complex a_ik = data[i][k];
                for (int j = 0; j < o.cols; ++j) {
                    res.data[i][j] = res.data[i][j] + (a_ik * o.data[k][j]);
                }
            }
        }
        return res;
    }

    Matrix transpose() const {
        Matrix res(cols, rows);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                res.data[j][i] = data[i][j];
        return res;
    }

    // --- Advanced Operations : O(n^3) Gaussian Elimination ---
    bool determinant(Complex& result) const {
        if (!isSquare()) return false;
        int n = rows;
        Complex temp[MAX_SIZE][MAX_SIZE];
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                temp[i][j] = data[i][j];

        result = Complex(1.0f, 0.0f);
        // Tolerance relative to the largest element in the matrix
        float maxAbs = 0.0f;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (data[i][j].abs() > maxAbs) maxAbs = data[i][j].abs();
        float tol = maxAbs * n * 1e-6f;

        for (int i = 0; i < n; ++i) {
            // Partial pivoting: pick row with largest magnitude in column i
            int pivot = i;
            for (int r = i + 1; r < n; ++r) {
                if (temp[r][i].abs() > temp[pivot][i].abs())
                    pivot = r;
            }
            if (temp[pivot][i].abs() <= tol) {
                result = Complex(0.0f, 0.0f);
                return true;
            }
            if (pivot != i) {
                for (int c = i; c < n; ++c)
                    swap(temp[i][c], temp[pivot][c]);
                result = result * Complex(-1.0f, 0.0f);
            }

            result = result * temp[i][i];

            for (int r = i + 1; r < n; ++r) {
                Complex factor = temp[r][i] / temp[i][i];
                for (int c = i + 1; c < n; ++c) {
                    temp[r][c] = temp[r][c] - (factor * temp[i][c]);
                }
            }
        }
        return true;
    }

    bool inverse(Matrix& out) const {
        if (!isSquare()) return false;
        int n = rows;
        Complex left[MAX_SIZE][MAX_SIZE];
        Complex right[MAX_SIZE][MAX_SIZE];

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                left[i][j] = data[i][j];
                right[i][j] = (i == j) ? Complex(1.0f, 0.0f) : Complex(0.0f, 0.0f);
            }
        }

        // Tolerance relative to the largest element in the matrix
        float maxAbs = 0.0f;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (data[i][j].abs() > maxAbs) maxAbs = data[i][j].abs();
        float tol = maxAbs * n * 1e-6f;

        // Gauss-Jordan elimination with partial pivoting
        for (int i = 0; i < n; ++i) {
            int pivot = i;
            for (int r = i + 1; r < n; ++r) {
                if (left[r][i].abs() > left[pivot][i].abs())
                    pivot = r;
            }
            if (left[pivot][i].abs() <= tol) return false; // Singular matrix

            if (pivot != i) {
                for (int c = 0; c < n; ++c) {
                    swap(left[i][c], left[pivot][c]);
                    swap(right[i][c], right[pivot][c]);
                }
            }

            Complex diag = left[i][i];
            for (int c = 0; c < n; ++c) {
                left[i][c] = left[i][c] / diag;
                right[i][c] = right[i][c] / diag;
            }

            for (int r = 0; r < n; ++r) {
                if (r == i) continue;
                Complex factor = left[r][i];
                if (factor.isZero()) continue;
                for (int c = 0; c < n; ++c) {
                    left[r][c] = left[r][c] - (factor * left[i][c]);
                    right[r][c] = right[r][c] - (factor * right[i][c]);
                }
            }
        }

        out = Matrix(n, n);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                out.data[i][j] = right[i][j];
        return true;
    }

    // --- Power & Divide : Binary Exponentiation O(n^3 log k) ---
    Matrix power(int exp) const {
        Matrix result = Matrix::identity(rows);
        Matrix base = *this;
        while (exp > 0) {
            if (exp & 1) result = result.multiply(base);
            exp >>= 1;
            if (exp > 0) base = base.multiply(base);
        }
        return result;
    }

    bool divide(const Matrix& o, Matrix& out) const {
        if (!o.isSquare() || cols != o.rows) return false;
        Matrix invB;
        if (!o.inverse(invB)) return false;
        out = this->multiply(invB);
        return true;
    }
};

#endif