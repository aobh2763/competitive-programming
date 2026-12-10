// =====================================================================
//  BINARY SEARCH & TERNARY SEARCH
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE  (ok / f are lambdas you write:  auto ok = [&](ll x) { return ...; };)
//    firstTrue(lo, hi, ok);       // smallest x in [lo, hi] with ok(x), ok looks like F F F T T T
//                                 //   (hi + 1 if none)
//    lastTrue(lo, hi, ok);        // largest x in [lo, hi] with ok(x), ok looks like T T T F F F
//                                 //   (lo - 1 if none)
//    bisectReal(lo, hi, ok);      // real boundary of F..F T..T
//    ternaryMinInt(lo, hi, f);    // x in [lo, hi] minimising a "valley" f (down, then up)
//    ternaryMinReal(lo, hi, f);   // same on reals
//
//  "Binary search on the answer": ok(x) = "can it be done with x?". If x works, x + 1 works
//  too (or the other way round). Then the answer is the boundary.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== firstTrue + lastTrue =====
// Keep [l, r] = "the boundary is somewhere in here". Look at the middle, drop half. O(log)
ll firstTrue(ll lo, ll hi, function<bool(ll)> ok) {
    ll l = lo, r = hi + 1;                     // answer is in [l, r]; r = "none"
    while (l < r) {
        ll m = l + (r - l) / 2;
        if (ok(m)) r = m;                      // m works: answer is m or further left
        else l = m + 1;                        // m fails: answer is right of m
    }
    return l;
}

ll lastTrue(ll lo, ll hi, function<bool(ll)> ok) {
    return firstTrue(lo, hi, [&](ll x) { return !ok(x); }) - 1;
}

// ===== bisectReal =====
// Fixed number of rounds (100 halvings is far below double precision): no epsilon loops.
double bisectReal(double lo, double hi, function<bool(double)> ok, int rounds = 100) {
    for (int i = 0; i < rounds; i++) {
        double m = (lo + hi) / 2;
        if (ok(m)) hi = m; else lo = m;
    }
    return (lo + hi) / 2;
}

// ===== ternaryMinInt + ternaryMinReal =====
// f goes strictly down, then up. Compare two inner points; the bigger one can't be on the
// side of the minimum, so cut that third off. For a maximum, minimise -f.     O(log)
ll ternaryMinInt(ll lo, ll hi, function<ll(ll)> f) {
    while (hi - lo > 2) {
        ll m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) hi = m2; else lo = m1;
    }
    ll best = lo;
    for (ll x = lo + 1; x <= hi; x++) if (f(x) < f(best)) best = x;
    return best;
}

double ternaryMinReal(double lo, double hi, function<double(double)> f, int rounds = 100) {
    for (int i = 0; i < rounds; i++) {
        double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) hi = m2; else lo = m1;
    }
    return (lo + hi) / 2;
}
// =====

#ifdef LOCAL
int main() {
    vector<int> a = {1, 3, 3, 5, 8, 13};
    cout << firstTrue(0, 5, [&](ll i) { return a[i] >= 4; }) << "\n";       // 3 (like lower_bound)
    cout << lastTrue(0, 5, [&](ll i) { return a[i] <= 3; }) << "\n";        // 2
    cout << firstTrue(0, 1000, [](ll x) { return x * x >= 200; }) << "\n";  // 15
    cout << fixed << setprecision(6) << bisectReal(0, 10, [](double x) { return x * x >= 2; }) << "\n";  // 1.414214
    cout << ternaryMinInt(-100, 100, [](ll x) { return (x - 7) * (x - 7); }) << "\n";                    // 7
    cout << setprecision(4) << ternaryMinReal(-10, 10, [](double x) { return (x - 2.5) * (x - 2.5); }) << "\n";  // 2.5000
}
#endif
