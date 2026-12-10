// =====================================================================
//  STRING HASHING — compare any two substrings in O(1)
//  Hash mod 2^61 - 1 with a RANDOM base: collisions have probability ~1e-18 per
//  comparison and anti-hash tests can't target you.
//
//  HOW TO USE
//    vector<ull> h = hashPrefix(s);       // O(n), once per string
//    hashGet(h, l, r);                    // hash of s[l, r)  (r NOT included), O(1)
//    hashGet(h1, l1, r1) == hashGet(h2, l2, r2)   // equal substrings? (works across strings)
//    hashLcp(h1, i, h2, j);               // longest common prefix of s1[i..] and s2[j..], O(log n)
//    hashSearch(t, p);                    // every start index of p in t
//
//  Hash of a whole string p: hashGet(hashPrefix(p), 0, p.size()).
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;

// ======================= COPY FROM HERE =======================
const ull HMOD = (1ULL << 61) - 1;
const ull hashBase = mt19937_64(chrono::steady_clock::now().time_since_epoch().count())() % (HMOD - 1000) + 500;
vector<ull> hashPow = {1};                       // hashPow[i] = base^i, grown on demand

// (a * b) mod 2^61 - 1, using 2^61 = 1 (mod 2^61 - 1).
ull hashMul(ull a, ull b) {
    __uint128_t t = (__uint128_t)a * b;
    ull r = (ull)(t & HMOD) + (ull)(t >> 61);
    return r >= HMOD ? r - HMOD : r;
}

// h[i] = hash of the first i characters = s[0]*B^(i-1) + s[1]*B^(i-2) + ... + s[i-1].    O(n)
vector<ull> hashPrefix(const string& s) {
    while (hashPow.size() <= s.size()) hashPow.push_back(hashMul(hashPow.back(), hashBase));
    vector<ull> h(s.size() + 1, 0);
    for (size_t i = 0; i < s.size(); i++) {
        h[i + 1] = hashMul(h[i], hashBase) + (unsigned char)s[i] + 1;
        if (h[i + 1] >= HMOD) h[i + 1] -= HMOD;
    }
    return h;
}

// Like prefix sums: hash(s[l, r)) = h[r] - h[l] * B^(r - l).                             O(1)
ull hashGet(const vector<ull>& h, int l, int r) {
    ull x = h[r] + HMOD - hashMul(h[l], hashPow[r - l]);
    return x >= HMOD ? x - HMOD : x;
}

// Binary search on the length: equal prefixes of length L means equal for all shorter.  O(log n)
int hashLcp(const vector<ull>& h1, int i, const vector<ull>& h2, int j) {
    int lo = 0, hi = min((int)h1.size() - 1 - i, (int)h2.size() - 1 - j);
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (hashGet(h1, i, i + mid) == hashGet(h2, j, j + mid)) lo = mid; else hi = mid - 1;
    }
    return lo;
}

vector<int> hashSearch(const string& t, const string& p) {
    vector<int> res;
    int n1 = t.size(), m = p.size();
    if (m == 0 || m > n1) return res;
    vector<ull> ht = hashPrefix(t), hp = hashPrefix(p);
    ull want = hashGet(hp, 0, m);
    for (int i = 0; i + m <= n1; i++) if (hashGet(ht, i, i + m) == want) res.push_back(i);
    return res;
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    string s = "abracadabra";
    vector<ull> h = hashPrefix(s);
    cout << (hashGet(h, 0, 4) == hashGet(h, 7, 11)) << "\n";             // 1 ("abra" == "abra")
    cout << hashLcp(h, 0, h, 7) << " " << hashLcp(h, 1, h, 4) << "\n";   // 4 0
    for (int i : hashSearch(s, "abra")) cout << i << " ";                // 0 7
    cout << "\n";
    vector<ull> h2 = hashPrefix("cadabra!");
    cout << hashLcp(h, 4, h2, 0) << "\n";                                // 7 ("cadabra")
}
#endif
