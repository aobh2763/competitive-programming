// =====================================================================
//  NUMBER FUNCTIONS for ONE number (trial division, no sieve needed)
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE
//    trialFactor(n);              // {prime, exponent} pairs, O(sqrt n): n up to ~1e12
//    eulerPhi(n);                 // how many 1..n are coprime to n
//    countDivisors(n), sumDivisors(n), getDivisors(n)
//    isqrt(x);                    // exact floor(sqrt(x)) for x up to 9e18
//    floorDiv(a, b), ceilDiv(a, b);   // correct for NEGATIVE numbers too
//    sumFloorDiv(n);              // n/1 + n/2 + ... + n/n in O(sqrt n)
//
//  Many numbers up to 1e7: sieve.cpp. Numbers up to 1e18: primality.cpp.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== trialFactor + eulerPhi, countDivisors, sumDivisors =====
// Try every p while p * p <= n. Whatever is left above 1 at the end is one big prime.
vector<pair<ll, int>> trialFactor(ll n) {
    vector<pair<ll, int>> f;
    for (ll p = 2; p * p <= n; p++) {
        if (n % p) continue;
        int e = 0;
        while (n % p == 0) { n /= p; e++; }
        f.push_back({p, e});
    }
    if (n > 1) f.push_back({n, 1});
    return f;
}

// phi(n) = n * (1 - 1/p1) * (1 - 1/p2) * ...
ll eulerPhi(ll n) {
    ll r = n;
    for (auto [p, e] : trialFactor(n)) r = r / p * (p - 1);
    return r;
}

// n = p1^e1 * p2^e2 * ...  -> each divisor picks an exponent 0..ei for every prime.
ll countDivisors(ll n) {
    ll r = 1;
    for (auto [p, e] : trialFactor(n)) r *= e + 1;
    return r;
}

ll sumDivisors(ll n) {
    ll r = 1;
    for (auto [p, e] : trialFactor(n)) {
        ll term = 1, pw = 1;
        for (int i = 0; i < e; i++) { pw *= p; term += pw; }   // 1 + p + ... + p^e
        r *= term;
    }
    return r;
}

// ===== getDivisors =====
// Divisors come in pairs (i, n / i) with i <= sqrt(n).                  O(sqrt n)
vector<ll> getDivisors(ll n) {
    vector<ll> d;
    for (ll i = 1; i * i <= n; i++)
        if (n % i == 0) { d.push_back(i); if (i != n / i) d.push_back(n / i); }
    sort(d.begin(), d.end());
    return d;
}

// ===== isqrt =====
// sqrtl can be off by one for big x: fix it up.
ll isqrt(ll x) {
    ll r = sqrtl((long double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

// ===== floorDiv + ceilDiv =====
// C++ "/" rounds toward ZERO: -7 / 2 = -3, but floor(-3.5) = -4.
ll floorDiv(ll a, ll b) { return a / b - ((a % b != 0) && ((a < 0) != (b < 0))); }
ll ceilDiv(ll a, ll b)  { return a / b + ((a % b != 0) && ((a < 0) == (b < 0))); }

// ===== sumFloorDiv =====
// n / i takes only ~2 sqrt(n) different values, and each value covers a block of i:
// for the block starting at l, q = n / l and the block ends at r = n / q.     O(sqrt n)
// Same loop works for any sum of f(n / i) * g(i).
ll sumFloorDiv(ll n) {
    ll s = 0;
    for (ll l = 1, r; l <= n; l = r + 1) {
        ll q = n / l;
        r = n / q;                         // last i with n / i == q
        s += q * (r - l + 1);
    }
    return s;
}
// =====

#ifdef LOCAL
int main() {
    for (auto [p, e] : trialFactor(360)) cout << p << "^" << e << " ";   // 2^3 3^2 5^1
    cout << "\n" << eulerPhi(36) << " " << countDivisors(36) << " " << sumDivisors(12) << "\n"; // 12 9 28
    for (ll d : getDivisors(12)) cout << d << " ";                       // 1 2 3 4 6 12
    cout << "\n" << isqrt(1'000'000'000'000'000'000LL) << "\n";          // 1000000000
    cout << floorDiv(-7, 2) << " " << ceilDiv(-7, 2) << " " << ceilDiv(7, 2) << "\n";   // -4 -3 4
    cout << sumFloorDiv(10) << "\n";                                     // 27
}
#endif
