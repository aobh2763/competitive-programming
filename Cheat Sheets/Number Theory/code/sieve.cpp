// =====================================================================
//  SIEVES — primes, smallest prime factor, phi and mu for ALL numbers up to N
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE
//    sieveInit(N);                // fills spf[] and primes, N up to ~1e7 (O(N))
//    isPrimeSieve(x);             // x <= N
//    factorSieve(x);              // {prime, exponent} pairs of x <= N in O(log x)
//    divisorsSieve(x);            // every divisor of x <= N (unsorted)
//    phiMuInit(N);                // phiAll[i] (Euler phi) and muAll[i] (Moebius) for i <= N
//    segmentedSieve(L, R);        // primes in [L, R], R up to ~1e12, R - L up to ~1e7
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== sieveInit + isPrimeSieve, factorSieve, divisorsSieve =====
// spf[x] = smallest prime factor of x. Linear sieve: each composite i*p is marked exactly
// once, by its smallest prime p (stop as soon as p > spf[i]).                  O(N)
vector<int> spf, primes;

void sieveInit(int N) {
    spf.assign(N + 1, 0);
    primes.clear();
    for (int i = 2; i <= N; i++) {
        if (spf[i] == 0) { spf[i] = i; primes.push_back(i); }   // nobody marked i: prime
        for (int p : primes) {
            if (p > spf[i] || (ll)i * p > N) break;
            spf[i * p] = p;
        }
    }
}

bool isPrimeSieve(int x) { return x >= 2 && spf[x] == x; }

// Keep dividing by the smallest prime factor.                                  O(log x)
vector<pair<int, int>> factorSieve(int x) {
    vector<pair<int, int>> f;
    while (x > 1) {
        int p = spf[x], e = 0;
        while (x % p == 0) { x /= p; e++; }
        f.push_back({p, e});
    }
    return f;
}

// For each prime power p^1..p^e, multiply it onto every divisor found so far.
vector<int> divisorsSieve(int x) {
    vector<int> d = {1};
    for (auto [p, e] : factorSieve(x)) {
        int sz = d.size(), pw = 1;
        for (int k = 1; k <= e; k++) {
            pw *= p;
            for (int i = 0; i < sz; i++) d.push_back(d[i] * pw);
        }
    }
    return d;
}

// ===== phiMuInit =====
// Same linear sieve, also filling
//   phiAll[i] = how many 1..i are coprime to i
//   muAll[i]  = 0 if a square divides i, else (-1)^(number of prime factors)
// If p divides i:  phi(i*p) = phi(i) * p,       mu(i*p) = 0
// otherwise:       phi(i*p) = phi(i) * (p - 1), mu(i*p) = -mu(i)                   O(N)
vector<int> phiAll, muAll;

void phiMuInit(int N) {
    vector<int> pr, low(N + 1, 0);
    phiAll.assign(N + 1, 0); muAll.assign(N + 1, 0);
    if (N >= 1) { phiAll[1] = 1; muAll[1] = 1; }
    for (int i = 2; i <= N; i++) {
        if (low[i] == 0) { low[i] = i; pr.push_back(i); phiAll[i] = i - 1; muAll[i] = -1; }
        for (int p : pr) {
            if (p > low[i] || (ll)i * p > N) break;
            low[i * p] = p;
            if (i % p == 0) { phiAll[i * p] = phiAll[i] * p; muAll[i * p] = 0; }
            else { phiAll[i * p] = phiAll[i] * (p - 1); muAll[i * p] = -muAll[i]; }
        }
    }
}

// ===== segmentedSieve =====
// Primes up to sqrt(R) are enough to cross off every composite in [L, R].
// O((R - L) log log R + sqrt R)
vector<ll> segmentedSieve(ll L, ll R) {
    ll lim = sqrtl((long double)R) + 1;
    vector<char> small(lim + 1, 0);
    vector<ll> base;
    for (ll i = 2; i <= lim; i++) {
        if (small[i]) continue;
        base.push_back(i);
        for (ll j = i * i; j <= lim; j += i) small[j] = 1;
    }
    vector<char> comp(R - L + 1, 0);
    for (ll p : base)
        for (ll j = max(p * p, (L + p - 1) / p * p); j <= R; j += p) comp[j - L] = 1;
    vector<ll> res;
    for (ll x = max(L, 2LL); x <= R; x++) if (!comp[x - L]) res.push_back(x);
    return res;
}
// =====

#ifdef LOCAL
int main() {
    sieveInit(1000);
    cout << primes.size() << " " << isPrimeSieve(97) << "\n";          // 168 1
    for (auto [p, e] : factorSieve(360)) cout << p << "^" << e << " "; // 2^3 3^2 5^1
    cout << "\n" << divisorsSieve(12).size() << "\n";                  // 6
    phiMuInit(100);
    cout << phiAll[36] << " " << muAll[30] << " " << muAll[12] << "\n"; // 12 -1 0
    for (ll p : segmentedSieve(90, 120)) cout << p << " ";             // 97 101 103 107 109 113
    cout << "\n";
}
#endif
