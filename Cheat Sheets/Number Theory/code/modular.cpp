// =====================================================================
//  MODULAR ARITHMETIC — "print the answer modulo 1e9+7"
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE
//    power(a, e);                 // a^e mod MOD           (power(a, e, m) for another m)
//    invMod(a);                   // a^-1 mod MOD (MOD must be PRIME, a not a multiple of it)
//    inversesUpTo(n);             // inv[i] for every i in 1..n, O(n) total
//    mulmod(a, b, m);             // a * b mod m for m up to ~9e18 (128-bit)
//    power64(a, e, m);            // a^e mod m for m up to ~9e18
//
//  The 3 rules (with x, y already in [0, MOD)):
//    add:  (x + y) % MOD
//    sub:  (x - y + MOD) % MOD          (C++ % can be negative!)
//    mul:  x * y % MOD                  (x, y must be long long)
//    div:  x * invMod(y) % MOD          (there is no "/" in modular arithmetic)
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== MOD + power  (most other Number Theory files need these two) =====
const ll MOD = 1'000'000'007;            // or 998244353: read the statement

// a^e mod m by repeated squaring: a^13 = a^8 * a^4 * a^1 (the bits of 13). O(log e)
// Plain ll products: m must be below ~3e9.
ll power(ll a, ll e, ll m = MOD) {
    ll res = 1 % m;
    a %= m; if (a < 0) a += m;
    while (e > 0) {
        if (e & 1) res = res * a % m;    // this bit of e is set: multiply it in
        a = a * a % m;                   // a, a^2, a^4, a^8, ...
        e >>= 1;
    }
    return res;
}

// ===== invMod =====
// Fermat: for a PRIME p and a not divisible by p, a^(p-1) = 1, so a^(p-2) = a^-1. O(log p)
// Not prime modulus? Use modInverse in gcd_crt.cpp.
ll invMod(ll a, ll m = MOD) { return power(a, m - 2, m); }

// ===== inversesUpTo =====
// inv[i] = i^-1 mod m for all 1 <= i <= n (m prime, n < m), using
// inv[i] = -(m / i) * inv[m % i]  (mod m).                                  O(n)
vector<ll> inversesUpTo(int N, ll m = MOD) {
    vector<ll> inv(N + 1, 0);
    if (N >= 1) inv[1] = 1;
    for (int i = 2; i <= N; i++) inv[i] = (m - (m / i) * inv[m % i] % m) % m;
    return inv;
}

// ===== mulmod + power64 =====
// For moduli above ~3e9 (e.g. 1e18), a * b overflows 64 bits: do it in 128 bits.
ll mulmod(ll a, ll b, ll m) { return (ll)((__int128)a * b % m); }

ll power64(ll a, ll e, ll m) {
    ll res = 1 % m;
    a %= m; if (a < 0) a += m;
    while (e > 0) {
        if (e & 1) res = mulmod(res, a, m);
        a = mulmod(a, a, m);
        e >>= 1;
    }
    return res;
}
// =====

#ifdef LOCAL
int main() {
    cout << power(2, 10) << " " << power(-2, 3, 7) << "\n";        // 1024 6
    cout << invMod(3) * 3 % MOD << "\n";                           // 1
    vector<ll> inv = inversesUpTo(10);
    cout << inv[7] * 7 % MOD << "\n";                              // 1
    ll x = 5, y = 7;
    cout << (x - y + MOD) % MOD << " " << x * invMod(y) % MOD * y % MOD << "\n";   // 1000000005 5
    cout << power64(2, 62, 4'611'686'018'427'387'847LL) << "\n";   // 2^62 mod (2^62 - 57) = 57
}
#endif
