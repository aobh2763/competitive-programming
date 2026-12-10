// =====================================================================
//  MATRIX EXPONENTIATION — repeat a linear step 1e18 times in O(k^3 log n)
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE
//    Matrix M = {{1, 1}, {1, 0}};         // a k x k table of numbers
//    matPow(M, e);                        // M^e mod MOD
//    matMul(A, B);                        // A * B mod MOD
//    fib(n);                              // n-th Fibonacci number mod MOD
//    linearRecurrence(c, init, k);        // k-th term of x_n = c0 x_{n-1} + ... + c_{d-1} x_{n-d}
//
//  Also: walks of length L in a graph = (adjacency matrix)^L.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// --- your solution probably already has this (don't copy twice) ---
const ll MOD = 1'000'000'007;

// ===== matMul + matPow (needed by the blocks below) =====
typedef vector<vector<ll>> Matrix;

// C[i][j] = sum over t of A[i][t] * B[t][j].                              O(k^3)
Matrix matMul(const Matrix& A, const Matrix& B) {
    int n1 = A.size(), n2 = B[0].size(), mid = B.size();
    Matrix C(n1, vector<ll>(n2, 0));
    for (int i = 0; i < n1; i++)
        for (int t = 0; t < mid; t++) {
            if (A[i][t] == 0) continue;
            for (int j = 0; j < n2; j++) C[i][j] = (C[i][j] + A[i][t] * B[t][j]) % MOD;
        }
    return C;
}

// Same squaring trick as power(): M^13 = M^8 * M^4 * M^1.                O(k^3 log e)
Matrix matPow(Matrix M, ll e) {
    int k = M.size();
    Matrix R(k, vector<ll>(k, 0));
    for (int i = 0; i < k; i++) R[i][i] = 1;               // identity = "M^0"
    for (; e > 0; e >>= 1, M = matMul(M, M)) if (e & 1) R = matMul(R, M);
    return R;
}

// ===== fib =====
// [F(n+1), F(n)] = [[1,1],[1,0]] * [F(n), F(n-1)], so [[1,1],[1,0]]^n holds F(n).
ll fib(ll n) { return matPow({{1, 1}, {1, 0}}, n)[0][1]; }

// ===== linearRecurrence =====
// State (x_{n-1}, ..., x_{n-d}) -> (x_n, ..., x_{n-d+1}): first row = coefficients,
// the rows below shift everything down by one ("companion matrix").      O(d^3 log k)
ll linearRecurrence(const vector<ll>& c, const vector<ll>& init, ll k) {
    int d = c.size();
    if (k < d) return init[k] % MOD;
    Matrix M(d, vector<ll>(d, 0));
    for (int j = 0; j < d; j++) M[0][j] = c[j] % MOD;
    for (int i = 1; i < d; i++) M[i][i - 1] = 1;
    Matrix P = matPow(M, k - d + 1);
    ll res = 0;                                     // P * (x_{d-1}, ..., x_0)
    for (int j = 0; j < d; j++) res = (res + P[0][j] * (init[d - 1 - j] % MOD)) % MOD;
    return res;
}
// =====

#ifdef LOCAL
int main() {
    cout << fib(10) << " " << fib(1) << " " << fib(0) << "\n";          // 55 1 0
    cout << linearRecurrence({1, 1}, {0, 1}, 10) << "\n";               // 55
    cout << linearRecurrence({2, 3, 1}, {1, 1, 2}, 6) << "\n";          // 221 (1 1 2 8 23 72 221)
    Matrix A = {{0, 1, 1}, {1, 0, 1}, {1, 1, 0}};                       // triangle graph
    cout << matPow(A, 2)[0][0] << "\n";                                 // 2 walks 0 -> ? -> 0
}
#endif
