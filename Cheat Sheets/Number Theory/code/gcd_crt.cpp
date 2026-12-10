// =====================================================================
//  GCD, EXTENDED EUCLID, INVERSE FOR ANY MODULUS, a*x + b*y = c, CRT
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE
//    gcd(a, b), lcm(a, b)               // built into C++17 (<numeric>), use them
//    extGcd(a, b, x, y);                // returns g = gcd(a, b) and makes a*x + b*y = g
//    modInverse(a, m);                  // a^-1 mod m for ANY m, or -1 if gcd(a, m) != 1
//    solveDiophantine(a, b, c, x, y);   // one integer solution of a*x + b*y = c (false if none)
//    crt(r1, m1, r2, m2);               // x = r1 (mod m1) and x = r2 (mod m2) -> {x, lcm}
//    crtAll(r, m);                      // the same for a whole list of congruences
//
//  All O(log). Inputs a, b >= 0 unless said otherwise.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== extGcd (needed by every other block in this file) =====
// gcd(a, b) = gcd(b, a mod b). Going back up the recursion also builds x, y with
// a*x + b*y = g: if b*x1 + (a mod b)*y1 = g, then x = y1, y = x1 - (a / b) * y1.
ll extGcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = extGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// ===== modInverse =====
// a * x + m * y = 1  means  a * x = 1 (mod m). Exists only when gcd(a, m) = 1.
ll modInverse(ll a, ll m) {
    ll x, y;
    ll g = extGcd((a % m + m) % m, m, x, y);
    if (g != 1) return -1;
    return (x % m + m) % m;
}

// ===== solveDiophantine =====
// a*x + b*y = c has integer solutions iff gcd(a, b) divides c. Scale the extGcd answer.
// ALL solutions: x + k * (b / g),  y - k * (a / g)  for any integer k.
bool solveDiophantine(ll a, ll b, ll c, ll& x, ll& y) {
    ll g = extGcd(a, b, x, y);
    if (c % g != 0) return false;
    x *= c / g;
    y *= c / g;
    return true;
}

// ===== crt + crtAll =====
// x = r1 (mod m1), x = r2 (mod m2). Write x = r1 + m1 * k; then m1 * k = r2 - r1 (mod m2),
// solvable iff g = gcd(m1, m2) divides r2 - r1. Moduli do NOT need to be coprime.
// Returns {x, lcm(m1, m2)} with 0 <= x < lcm, or {-1, -1} if impossible.
// Needs lcm < ~9e18 (128-bit products inside).
pair<ll, ll> crt(ll r1, ll m1, ll r2, ll m2) {
    ll p, q;
    ll g = extGcd(m1, m2, p, q);
    if ((r2 - r1) % g != 0) return {-1, -1};
    ll mg = m2 / g;
    ll k = (ll)((__int128)((r2 - r1) / g % mg) * (p % mg) % mg);
    if (k < 0) k += mg;
    ll l = m1 / g * m2;
    ll x = (ll)(((__int128)r1 + (__int128)m1 * k) % l);
    if (x < 0) x += l;
    return {x, l};
}

pair<ll, ll> crtAll(const vector<ll>& r, const vector<ll>& m) {
    pair<ll, ll> cur = {0, 1};                    // "x = 0 mod 1": every x
    for (size_t i = 0; i < r.size(); i++) {
        cur = crt(cur.first, cur.second, (r[i] % m[i] + m[i]) % m[i], m[i]);
        if (cur.first == -1) return cur;
    }
    return cur;
}
// =====

#ifdef LOCAL
int main() {
    cout << gcd(84LL, 36LL) << " " << lcm(4LL, 6LL) << "\n";         // 12 12
    cout << modInverse(3, 10) << " " << modInverse(4, 10) << "\n";   // 7 -1
    ll x, y;
    cout << solveDiophantine(6, 9, 21, x, y) << " " << 6 * x + 9 * y << "\n";  // 1 21
    auto p = crt(2, 3, 3, 5);
    cout << p.first << " " << p.second << "\n";                      // 8 15
    p = crt(1, 4, 3, 6);
    cout << p.first << " " << p.second << "\n";                      // 9 12
    p = crt(1, 4, 2, 6);
    cout << p.first << " " << p.second << "\n";                      // -1 -1
    p = crtAll({2, 3, 2}, {3, 5, 7});
    cout << p.first << " " << p.second << "\n";                      // 23 105
}
#endif
