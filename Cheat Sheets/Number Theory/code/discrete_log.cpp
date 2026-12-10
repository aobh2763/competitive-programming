// =====================================================================
//  DISCRETE LOG & PRIMITIVE ROOT
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE
//    discreteLog(a, b, m);        // smallest x >= 0 with a^x = b (mod m), or -1
//                                 //   any m (not only primes), m below ~3e9, O(sqrt m)
//    primitiveRoot(p);            // smallest g whose powers give every 1..p-1 (p prime)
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

// ===== discreteLog (baby-step giant-step) =====
// Write x = i * s - j with s = sqrt(m), 0 <= j < s:  a^(i*s) = b * a^j.
//   baby steps: remember b * a^j for every j          (s values in a hash map)
//   giant steps: compute a^(i*s) for i = 1, 2, ... and look it up.
// That needs gcd(a, m) = 1, so first divide common factors out of a, b and m
// (each division costs one step of x, counted in `add`).                    O(sqrt m)
ll discreteLog(ll a, ll b, ll m) {
    a %= m; b %= m;
    if (m == 1) return 0;
    ll k = 1 % m, add = 0, g;
    while ((g = gcd(a, m)) > 1) {
        if (b == k) return add;
        if (b % g) return -1;
        b /= g; m /= g; add++;
        k = k * (a / g) % m;
    }
    if (b == k) return add;
    ll s = sqrtl((long double)m) + 1;
    unordered_map<ll, ll> baby;
    ll cur = b;
    for (ll j = 0; j <= s; j++) { baby[cur] = j; cur = cur * a % m; }   // larger j wins: smaller x
    ll giant = power(a, s, m);
    cur = k;
    for (ll i = 1; i <= s; i++) {
        cur = cur * giant % m;
        auto it = baby.find(cur);
        if (it != baby.end()) return i * s - it->second + add;
    }
    return -1;
}

// ===== primitiveRoot =====
// g is a primitive root of the prime p iff g^((p-1)/q) != 1 for every prime q dividing
// p - 1. Primitive roots are small, so just try g = 2, 3, ...          O(sqrt p + ...)
ll primitiveRoot(ll p) {
    if (p == 2) return 1;
    vector<ll> qs;
    ll x = p - 1;
    for (ll q = 2; q * q <= x; q++) {
        if (x % q) continue;
        qs.push_back(q);
        while (x % q == 0) x /= q;
    }
    if (x > 1) qs.push_back(x);
    for (ll g = 2; g < p; g++) {
        bool ok = true;
        for (ll q : qs) if (power(g, (p - 1) / q, p) == 1) { ok = false; break; }
        if (ok) return g;
    }
    return -1;
}
// =====

#ifdef LOCAL
int main() {
    cout << primitiveRoot(998244353) << " " << primitiveRoot(7) << "\n";   // 3 3
    cout << discreteLog(2, 8, 13) << " " << discreteLog(3, 1, 7) << "\n";  // 3 0
    cout << discreteLog(2, 3, 8) << " " << discreteLog(6, 0, 12) << "\n";  // -1 2
    for (ll m = 1; m <= 60; m++)                                           // brute-force check
        for (ll a = 0; a < m; a++) for (ll b = 0; b < m; b++) {
            ll slow = -1, cur = 1 % m;
            for (ll x = 0; x <= 2 * m; x++) { if (cur == b) { slow = x; break; } cur = cur * a % m; }
            if (slow != discreteLog(a, b, m)) { cout << "BAD " << a << " " << b << " " << m << "\n"; return 0; }
        }
    cout << "brute OK\n";
}
#endif
