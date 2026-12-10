// =====================================================================
//  BIT TRICKS — bitmasks, subsets, SOS DP, XOR basis
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  BUILT-INS (no copying needed; the ll versions end in ll)
//    __builtin_popcountll(x)      // number of 1 bits
//    __builtin_ctzll(x)           // index of the lowest 1 bit   (x != 0)
//    63 - __builtin_clzll(x)      // index of the highest 1 bit  (x != 0) = floor(log2 x)
//    x & -x                       // the lowest 1 bit as a value: 12 (1100) -> 4 (0100)
//    x & (x - 1)                  // x without its lowest 1 bit; == 0  <=>  x is a power of 2
//    (x >> i) & 1                 // bit i;   x | (1 << i) set it;   x & ~(1 << i) clear it
//    1LL << 40                    // NOT 1 << 40 (int overflow)
//
//  LOOPS
//    for (int mask = 0; mask < (1 << n); mask++)                       // every subset of n items
//    for (int sub = mask; sub > 0; sub = (sub - 1) & mask)             // every non-empty submask
//                                                                      //   (all masks: O(3^n) total)
//  HOW TO USE
//    sosSubsets(f, bits);         // f[mask] = sum of f[sub] over all submasks sub of mask
//    sosSupersets(f, bits);       // f[mask] = sum of f[sup] over all supermasks sup of mask
//    xbInsert(x); xbCanMake(x); xbMax();   // XOR basis: what can XOR-ing some numbers give?
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== sosSubsets + sosSupersets =====
// Add up over submasks one bit at a time: after bit b is processed, f[mask] holds the sum over
// all sub that differ from mask only in bits <= b.                          O(bits * 2^bits)
void sosSubsets(vector<ll>& f, int bits) {
    for (int b = 0; b < bits; b++)
        for (int mask = 0; mask < (1 << bits); mask++)
            if (mask >> b & 1) f[mask] += f[mask ^ (1 << b)];
}

void sosSupersets(vector<ll>& f, int bits) {
    for (int b = 0; b < bits; b++)
        for (int mask = 0; mask < (1 << bits); mask++)
            if (!(mask >> b & 1)) f[mask] += f[mask | (1 << b)];
}

// ===== XOR basis =====
// Keep at most one number per highest bit. Inserting x: cancel its high bits with the stored
// numbers; if something is left, it is new ("independent").   Each call O(60)
// xbRank = how many numbers are stored; the XOR of subsets reaches 2^xbRank values.
ll xb[61];
int xbRank = 0;

bool xbInsert(ll x) {
    for (int i = 60; i >= 0 && x; i--) {
        if (!(x >> i & 1)) continue;
        if (!xb[i]) { xb[i] = x; xbRank++; return true; }
        x ^= xb[i];
    }
    return false;                              // x was already reachable
}

bool xbCanMake(ll x) {                         // is x the XOR of some inserted numbers?
    for (int i = 60; i >= 0 && x; i--)
        if (x >> i & 1) { if (!xb[i]) return false; x ^= xb[i]; }
    return true;
}

ll xbMax() {                                   // largest XOR of some inserted numbers
    ll r = 0;
    for (int i = 60; i >= 0; i--) if ((r ^ xb[i]) > r) r ^= xb[i];
    return r;
}
// =====

#ifdef LOCAL
int main() {
    cout << __builtin_popcountll(255) << __builtin_ctzll(8) << 63 - __builtin_clzll(1000) << "\n";   // 839
    int cnt = 0;
    for (int sub = 0b1011; sub > 0; sub = (sub - 1) & 0b1011) cnt++;
    cout << cnt << "\n";                                                // 7
    vector<ll> f = {1, 2, 3, 4};                                        // bits = 2
    sosSubsets(f, 2);
    cout << f[3] << " ";                                                // 10
    vector<ll> g = {1, 2, 3, 4};
    sosSupersets(g, 2);
    cout << g[0] << " " << g[1] << "\n";                                // 10 6
    xbInsert(5); xbInsert(3); xbInsert(6);
    cout << xbRank << " " << xbMax() << " " << xbCanMake(6) << xbCanMake(2) << "\n";   // 2 6 10  (span is {0, 3, 5, 6})
}
#endif
