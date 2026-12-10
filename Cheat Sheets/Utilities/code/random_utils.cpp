// =====================================================================
//  RANDOM — for stress tests (gen.cpp) and for safe hash maps
//  Each block between two "=====" lines is INDEPENDENT (the generators need rng + rnd).
//
//  HOW TO USE
//    rnd(l, r);                   // random integer in [l, r]
//    shuffle(v.begin(), v.end(), rng);
//    randArray(n, lo, hi); randPerm(n); randString(n, alpha);
//    randTree(n);                 // n - 1 edges on nodes 1..n
//    randGraph(n, m);             // connected simple graph, n - 1 <= m <= n(n-1)/2
//    unordered_map<ll, int, custom_hash> mp;      // can't be slowed down by anti-hash tests
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== rng + rnd (needed by the generators) =====
// Seeded from the clock: a different sequence every run. Fixed seed: mt19937_64 rng(42);
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }

// ===== generators =====
vector<ll> randArray(int N, ll lo, ll hi) {
    vector<ll> a(N);
    for (ll& x : a) x = rnd(lo, hi);
    return a;
}

vector<int> randPerm(int N) {                  // a shuffled 1..N
    vector<int> p(N);
    iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    return p;
}

string randString(int N, int alpha = 26) {     // letters from the first `alpha` of a..z
    string s(N, 'a');
    for (char& c : s) c = 'a' + rnd(0, alpha - 1);
    return s;
}

// Node v picks a parent among 1..v-1, then labels are shuffled.
// shape 0 = random, 1 = long path, 2 = star (tests deep recursion and big degrees).
vector<pair<int, int>> randTree(int N, int shape = 0) {
    vector<pair<int, int>> e;
    for (int v = 2; v <= N; v++) {
        int p = shape == 1 ? v - 1 : shape == 2 ? 1 : rnd(1, v - 1);
        e.push_back({p, v});
    }
    vector<int> lab = randPerm(N);
    for (auto& [a, b] : e) { a = lab[a - 1]; b = lab[b - 1]; if (rnd(0, 1)) swap(a, b); }
    shuffle(e.begin(), e.end(), rng);
    return e;
}

vector<pair<int, int>> randGraph(int N, int M) {     // a random tree plus extra edges
    vector<pair<int, int>> e = randTree(N);
    set<pair<int, int>> used;
    for (auto [a, b] : e) used.insert({min(a, b), max(a, b)});
    while ((int)e.size() < M) {
        int a = rnd(1, N), b = rnd(1, N);
        if (a == b) continue;
        if (used.insert({min(a, b), max(a, b)}).second) e.push_back({a, b});
    }
    return e;
}

// ===== custom_hash =====
// unordered_map's default hash of an integer is the integer itself, so tests can force every
// key into the same bucket (O(n) per operation). Mixing with a random value stops that.
struct custom_hash {
    size_t operator()(unsigned long long x) const {
        static const unsigned long long R = chrono::steady_clock::now().time_since_epoch().count();
        x += R + 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
};
// =====

#ifdef LOCAL
int main() {
    for (ll x : randArray(5, 1, 10)) cout << x << " ";
    cout << "\n";
    for (int x : randPerm(5)) cout << x << " ";
    cout << "\n" << randString(8, 3) << "\n";
    for (auto [a, b] : randTree(5, 1)) cout << a << "-" << b << " ";
    cout << "\n" << randGraph(6, 10).size() << "\n";            // 10
    unordered_map<ll, int, custom_hash> mp;
    mp[123456789012LL] = 7;
    cout << mp[123456789012LL] << "\n";                          // 7
}
#endif
