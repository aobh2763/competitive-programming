// =====================================================================
//  COMBINATORICS mod a prime — n choose r in O(1) after an O(N) table
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE
//    combInit(N);                 // tables for 0..N (call once; N = biggest n you need)
//    nCr(n, r);                   // ways to CHOOSE r of n (order does not matter)
//    nPr(n, r);                   // ways to ARRANGE r of n in a row (order matters)
//    catalan(n);                  // balanced bracket strings with n pairs, ...
//    starsBars(n, k);             // x1 + ... + xk = n with every xi >= 0
//    lucas(n, r, p);              // C(n, r) mod a SMALL prime p, n and r up to 1e18
//    pascal(n, m);                // C[i][j] mod ANY m (even not prime), n <= ~5000
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// --- your solution probably already has these (from modular.cpp, don't copy twice) ---
const ll MOD = 1'000'000'007;
ll power(ll a, ll e, ll m = MOD) {
    ll res = 1 % m; a %= m; if (a < 0) a += m;
    for (; e > 0; e >>= 1, a = a * a % m) if (e & 1) res = res * a % m;
    return res;
}

// ===== combInit + nCr, nPr, catalan, starsBars =====
// C(n, r) = n! / (r! (n-r)!). Division mod p = multiply by an inverse, so keep
// fact[i] = i! and invFact[i] = (i!)^-1. invFact is built backwards from ONE inverse:
// (i-1)!^-1 = i!^-1 * i.                                              O(N + log MOD)
vector<ll> fact, invFact;

void combInit(int N) {
    fact.assign(N + 1, 1);
    invFact.assign(N + 1, 1);
    for (int i = 1; i <= N; i++) fact[i] = fact[i - 1] * i % MOD;
    invFact[N] = power(fact[N], MOD - 2);
    for (int i = N; i >= 1; i--) invFact[i - 1] = invFact[i] * i % MOD;
}

ll nCr(int n, int r) {
    if (r < 0 || r > n || n < 0) return 0;
    return fact[n] * invFact[r] % MOD * invFact[n - r] % MOD;
}

ll nPr(int n, int r) {
    if (r < 0 || r > n || n < 0) return 0;
    return fact[n] * invFact[n - r] % MOD;
}

// Catalan(n) = C(2n, n) - C(2n, n+1). Needs combInit(2n).
ll catalan(int n) { return (nCr(2 * n, n) - nCr(2 * n, n + 1) + MOD) % MOD; }

// n identical balls into k boxes (boxes may be empty) = C(n + k - 1, k - 1).
ll starsBars(int n, int k) { return nCr(n + k - 1, k - 1); }

// ===== lucas =====
// C(n, r) mod a small prime p: write n and r in base p and multiply C(n_i, r_i) digit by
// digit (0 if some r_i > n_i). Each small C is computed directly. O(p log_p n)
ll lucas(ll n, ll r, ll p) {
    ll res = 1;
    while (n > 0 || r > 0) {
        ll ni = n % p, ri = r % p;
        if (ri > ni) return 0;
        ll num = 1, den = 1;                         // C(ni, ri) mod p
        for (ll i = 0; i < ri; i++) { num = num * ((ni - i) % p) % p; den = den * ((i + 1) % p) % p; }
        res = res * num % p * power(den, p - 2, p) % p;
        n /= p; r /= p;
    }
    return res;
}

// ===== pascal =====
// C[i][j] = C[i-1][j-1] + C[i-1][j]. Only additions, so ANY modulus works.  O(n^2)
vector<vector<ll>> pascal(int N, ll m) {
    vector<vector<ll>> C(N + 1);
    for (int i = 0; i <= N; i++) {
        C[i].assign(i + 1, 1 % m);
        for (int j = 1; j < i; j++) C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % m;
    }
    return C;
}
// =====

#ifdef LOCAL
int main() {
    combInit(1000);
    cout << nCr(10, 3) << " " << nPr(5, 2) << "\n";          // 120 20
    cout << catalan(5) << " " << starsBars(5, 3) << "\n";    // 42 21
    cout << lucas(100, 7, 7) << " " << lucas(10, 3, 7) << "\n";   // 0 1   (C(10,3) = 120 = 1 mod 7)
    cout << pascal(10, 6)[10][5] << "\n";                    // 0     (252 mod 6)
}
#endif
