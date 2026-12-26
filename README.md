# Matrix Operations Calculator — CSE231s Project (Fall 2026)

**Ain Shams University — Faculty of Engineering**  
**Department:** Computer and Systems Engineering  
**Course:** CSE231s — Computer Programming  
**Submission Date:** December 2026

A command-line, object-oriented C++ matrix calculator supporting **real and complex-valued matrices** up to **100 × 100**. The program reads matrices in bracket-semicolon string format without interactive prompts, performs the requested operation, and prints either the formatted result or `ERROR` on any invalid input.

---

## Features & Supported Operators

| Operator | Operation | Extra Input Required | Notes |
| :---: | :--- | :--- | :--- |
| `+` | Addition | Matrix `B` | Requires identical dimensions |
| `-` | Subtraction | Matrix `B` | Requires identical dimensions |
| `*` | Multiplication | Matrix `B` | Requires `cols(A) == rows(B)`; cache-friendly `i-k-j` loop |
| `^` | Power | Positive integer `x` | Requires square matrix; uses binary exponentiation $O(n^3 \log x)$ |
| `T` | Transpose | None | Works for any $m \times n$ matrix |
| `D` | Determinant | None | Requires square matrix; Gaussian elimination with partial pivoting |
| `I` | Inverse | None | Requires square, non-singular matrix; Gauss-Jordan elimination |
| `/` | Division | Matrix `B` | Computed as $A \times B^{-1}$; requires `B` square & invertible |

* **Complex Numbers:** Supported natively across all operators using standard algebraic form (e.g., `3+4i`, `3-4i`, `-2i`, `i`, `-i`).
* **Strict Error Handling:** Outputs `ERROR` and exits on malformed brackets/spaces, inconsistent row lengths, non-numeric tokens, dimension mismatches, non-square matrices (for `D`, `I`, `^`), non-positive/non-integer exponents, or singular matrices (for `I`, `/`).
* **Clean Output:** No prompts, no extra text, and no trailing whitespace. Floating-point noise below `1e-5` is clamped to `0` and values are formatted up to 4 decimal places with trailing zeros removed.

---

## Input / Output Format

Matrices are represented as `[row1;row2;...]` where elements in a row are separated by a single space.

**Example — Matrix Inverse (`I`)**
```text
Input:
[1 -2.5;4 5.2]
I

Output:
[0.3421 0.1645;-0.2632 0.0658]
