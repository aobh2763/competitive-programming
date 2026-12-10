// =====================================================================
//  PRIMALITY & FACTORIZATION for numbers up to ~1e18
//  Miller-Rabin (exact for every 64-bit number) + Pollard's rho.
//
//  HOW TO USE
//    isPrime(n);                  // n up to ~1.8e19, about 12 modular powers
//    pollardFactor(n);            // sorted {prime, exponent} pairs, ~n^(1/4) steps
//
//  For n <= 1e12 plain trial division (number_functions.cpp) is simpler.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using u64 = unsigned long long;

// ======================= COPY FROM HERE =======================
u64 mrMul(u64 a, u64 b, u64 m) { return (unsigned __int128)a * b % m; }

u64 mrPow(u64 a, u64 e, u64 m) {
    u64 r = 1 % m;
    for (a %= m; e; e >>= 1, a = mrMul(a, a, m)) if (e & 1) r = mrMul(r, a, m);
    return r;
}

// Write n - 1 = d * 2^s. For a prime n, every base a gives a^d = 1, or -1 appears when
// squaring s times. A composite fails this for some base; these 12 bases catch every
// composite below 3.3e24.
bool isPrime(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37})
        if (n % p == 0) return n == p;
    u64 d = n - 1;
    int s = __builtin_ctzll(d);
    d >>= s;
    for (u64 a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        u64 x = mrPow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s && composite; r++) {
            x = mrMul(x, x, n);
            if (x == n - 1) composite = false;
        }
        if (composite) return false;
    }
    return true;
}

// Pollard's rho: walk x -> x^2 + c (mod n). Modulo a hidden prime factor p the walk
// repeats after about sqrt(p) steps, and then gcd(|x - y|, n) reveals p.
// (Floyd's cycle finding: y moves twice as fast as x.) Returns n on bad luck: retry.
u64 rhoFind(u64 n) {
    if (n % 2 == 0) return 2;
    static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    u64 c = rng() % (n - 1) + 1, x = rng() % n, y = x, g = 1;
    auto f = [&](u64 v) { return (mrMul(v, v, n) + c) % n; };
    while (g == 1) {
        x = f(x); y = f(f(y));
        g = gcd(x > y ? x - y : y - x, n);       // gcd(0, n) = n: the walk looped mod n
    }
    return g;
}

void rhoAll(u64 n, vector<u64>& out) {
    if (n == 1) return;
    if (isPrime(n)) { out.push_back(n); return; }
    u64 d = rhoFind(n);
    while (d == n) d = rhoFind(n);
    rhoAll(d, out);
    rhoAll(n / d, out);
}

vector<pair<u64, int>> pollardFactor(u64 n) {
    vector<u64> ps;
    for (u64 p = 2; p < 100 && p * p <= n; p++)          // small primes the easy way
        while (n % p == 0) { ps.push_back(p); n /= p; }
    rhoAll(n, ps);
    sort(ps.begin(), ps.end());
    vector<pair<u64, int>> res;
    for (u64 p : ps) {
        if (!res.empty() && res.back().first == p) res.back().second++;
        else res.push_back({p, 1});
    }
    return res;
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    cout << isPrime(1'000'000'007) << isPrime(1'000'000'007ULL * 998244353ULL)
         << isPrime(999'999'999'999'999'989ULL) << "\n";                         // 101
    for (auto [p, e] : pollardFactor(600851475143ULL)) cout << p << "^" << e << " ";   // 71^1 839^1 1471^1 6857^1
    cout << "\n";
    for (auto [p, e] : pollardFactor(1'000'000'007ULL * 998244353ULL)) cout << p << "^" << e << " ";
    cout << "\n";
    for (auto [p, e] : pollardFactor(1ULL << 40)) cout << p << "^" << e << " ";  // 2^40
    cout << "\n";
    // brute-force check on small numbers
    for (u64 x = 1; x <= 300000; x++) {
        u64 prod = 1;
        for (auto [p, e] : pollardFactor(x)) { if (!isPrime(p)) { cout << "BAD\n"; return 0; } while (e--) prod *= p; }
        bool slow = x >= 2; for (u64 d = 2; d * d <= x; d++) if (x % d == 0) slow = false;
        if (prod != x || slow != isPrime(x)) { cout << "BAD " << x << "\n"; return 0; }
    }
    cout << "brute OK\n";
}
#endif
