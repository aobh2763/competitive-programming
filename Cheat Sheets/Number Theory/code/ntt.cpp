// =====================================================================
//  NTT — multiply two polynomials mod 998244353 in O(n log n)
//
//  HOW TO USE
//    vector<ll> c = polyMultiply(a, b);
//      a[i] = coefficient of x^i;  c has size a.size() + b.size() - 1
//      c[k] = sum over i + j = k of a[i] * b[j]   (mod 998244353)
//
//  "c[k] = sum of a[i] * b[k - i]" is called a CONVOLUTION: it shows up whenever you
//  combine two independent choices and only the SUM of something matters.
//  Only works for 998244353 (= 119 * 2^23 + 1); total size up to 2^23.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ======================= COPY FROM HERE =======================
const ll NTT_MOD = 998244353, NTT_ROOT = 3;

ll nttPow(ll a, ll e) {
    ll r = 1;
    for (a %= NTT_MOD; e > 0; e >>= 1, a = a * a % NTT_MOD) if (e & 1) r = r * a % NTT_MOD;
    return r;
}

// Evaluate the polynomial at the n "n-th roots of unity" (or go back, if invert).
// Same as FFT, but with numbers mod p instead of complex numbers: no rounding errors.
void nttTransform(vector<ll>& a, bool invert) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {                 // bit-reversal order
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        ll w = nttPow(NTT_ROOT, (NTT_MOD - 1) / len);
        if (invert) w = nttPow(w, NTT_MOD - 2);
        for (int i = 0; i < n; i += len) {
            ll wn = 1;
            for (int j = 0; j < len / 2; j++) {           // "butterfly"
                ll u = a[i + j], v = a[i + j + len / 2] * wn % NTT_MOD;
                a[i + j] = (u + v) % NTT_MOD;
                a[i + j + len / 2] = (u - v + NTT_MOD) % NTT_MOD;
                wn = wn * w % NTT_MOD;
            }
        }
    }
    if (invert) {
        ll ninv = nttPow(n, NTT_MOD - 2);
        for (ll& x : a) x = x * ninv % NTT_MOD;
    }
}

// Transform both, multiply point by point, transform back.
vector<ll> polyMultiply(vector<ll> a, vector<ll> b) {
    if (a.empty() || b.empty()) return {};
    int need = a.size() + b.size() - 1, n = 1;
    while (n < need) n <<= 1;
    a.resize(n); b.resize(n);
    for (ll& x : a) x = (x % NTT_MOD + NTT_MOD) % NTT_MOD;
    for (ll& x : b) x = (x % NTT_MOD + NTT_MOD) % NTT_MOD;
    nttTransform(a, false); nttTransform(b, false);
    for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % NTT_MOD;
    nttTransform(a, true);
    a.resize(need);
    return a;
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    for (ll x : polyMultiply({1, 2, 3}, {4, 5})) cout << x << " ";   // 4 13 22 15
    cout << "\n";
    mt19937 rng(1);                                                 // brute-force check
    for (int t = 0; t < 200; t++) {
        vector<ll> a(rng() % 40 + 1), b(rng() % 40 + 1);
        for (ll& x : a) x = rng() % 1000;
        for (ll& x : b) x = rng() % 1000;
        vector<ll> slow(a.size() + b.size() - 1, 0);
        for (size_t i = 0; i < a.size(); i++) for (size_t j = 0; j < b.size(); j++) slow[i + j] += a[i] * b[j];
        if (slow != polyMultiply(a, b)) { cout << "BAD\n"; return 0; }
    }
    cout << "brute OK\n";
}
#endif
