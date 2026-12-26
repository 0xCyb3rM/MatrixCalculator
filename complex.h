#ifndef COMPLEX_H
#define COMPLEX_H

#include <string>
#include <cmath>
#include <sstream>
#include <iomanip>

using namespace std;

const double EPS = 1e-5f; // anything below it = 0

class Complex {
private:
    double real;
    double imag;

    // formats a single float cleanly without trailing zeros or -0
    static string formatFloat(double v) {
        if (fabs(v) < EPS) v = 0.0f;
        
        ostringstream ss; ss << fixed << setprecision(4) << v; // sets precision to 4 digits
        string s = ss.str();

        // Strip trailing zeros and dangling decimal point
        size_t dot = s.find('.');
        if (dot != string::npos) {
            size_t last = s.find_last_not_of('0');
            if (last != string::npos) {
                s.erase(last + 1);
            }
            if (!s.empty() && s.back() == '.') {
                s.pop_back();
            }
        }

        return (s == "-0") ? "0" : s;
    }

public:
    Complex(double r = 0.0f, double i = 0.0f) : real(r), imag(i) {} // constructor with parameter list

    // getters
    double getReal() const { return real; }
    double getImag() const { return imag; }

    // absolute (magnitude)
    double abs() const {
        return sqrt(real * real + imag * imag);
    }

    // below epsilon checker
    bool isZero() const {
        return abs() < EPS;
    }

    // defines addition
    Complex operator+(const Complex& o) const {
        return Complex(real + o.real, imag + o.imag);
    }

    // defines subtraction
    Complex operator-(const Complex& o) const {
        return Complex(real - o.real, imag - o.imag);
    }

    // defines multiplication
    Complex operator*(const Complex& o) const {
        return Complex(real * o.real - imag * o.imag , real * o.imag + imag * o.real);
    }

    // defines division
    Complex operator/(const Complex& o) const {
        double denom = o.real * o.real + o.imag * o.imag;
        return Complex((real * o.real + imag * o.imag) / denom, (imag * o.real - real * o.imag) / denom);
    }

    //  Converts the complex to string for printing
    string toString() const {
        bool hasReal = fabs(real) >= EPS;
        bool hasImag = fabs(imag) >= EPS;

        if (!hasReal && !hasImag) return "0";
        if (!hasImag) return formatFloat(real);
        if (!hasReal) {
            if (fabs(imag - 1.0f) < EPS) return "i";
            if (fabs(imag + 1.0f) < EPS) return "-i";
            return formatFloat(imag) + "i";
        }

        string out = formatFloat(real);
        if (imag > 0) {
            out += "+";
            out += (fabs(imag - 1.0f) < EPS) ? "i" : formatFloat(imag) + "i";
        } else {
            out += (fabs(imag + 1.0f) < EPS) ? "-i" : formatFloat(imag) + "i";
        }
        return out;
    }

    // Strict parser for expressions like: "5", "-2.5", "3+4i", "3-i", "-2i", "i"
    static bool parse(const string& token, Complex& out) {
        if (token.empty()) return false;

        // Check if expression contains 'i' (imaginary component)
        size_t iPos = token.find('i');
        if (iPos == string::npos) {
            // Pure real number
            char* endPtr = nullptr;
            double val = strtod(token.c_str(), &endPtr);
            if (endPtr != token.c_str() + token.size()) return false;
            out = Complex(static_cast<double>(val), 0.0f);
            return true;
        }

        // 'i' must be the very last character
        if (iPos != token.size() - 1) return false;
        string body = token.substr(0, iPos);

        // Find split between real and imaginary part (+ or - not at index 0)
        size_t split = string::npos;
        for (size_t k = 1; k < body.size(); ++k) {
            if (body[k] == '+' || body[k] == '-') {
                // Skip scientific notation like 1e-3
                if (body[k - 1] == 'e' || body[k - 1] == 'E') continue;
                split = k;
            }
        }

        if (split == string::npos) {
            // Pure imaginary: "i", "-i", "+i", "4.5i", "-2i"
            double im = 0.0f;
            if (body.empty() || body == "+") im = 1.0f;
            else if (body == "-") im = -1.0f;
            else {
                char* endPtr = nullptr;
                double val = strtod(body.c_str(), &endPtr);
                if (endPtr != body.c_str() + body.size()) return false;
                im = static_cast<double>(val);
            }
            out = Complex(0.0f, im);
            return true;
        }

        // Both real and imaginary parts present
        string rStr = body.substr(0, split);
        string iStr = body.substr(split);

        char* endR = nullptr;
        double rVal = strtod(rStr.c_str(), &endR);
        if (endR != rStr.c_str() + rStr.size()) return false;

        double iVal = 0.0f;
        if (iStr == "+") iVal = 1.0f;
        else if (iStr == "-") iVal = -1.0f;
        else {
            char* endI = nullptr;
            double v = strtod(iStr.c_str(), &endI);
            if (endI != iStr.c_str() + iStr.size()) return false;
            iVal = static_cast<double>(v);
        }

        out = Complex(static_cast<double>(rVal), iVal);
        return true;
    }
};

#endif