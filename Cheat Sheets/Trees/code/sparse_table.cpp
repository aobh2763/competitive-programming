// =====================================================================
//  SPARSE TABLE  —  range MIN / MAX / GCD on an array that NEVER changes
//  Build O(n log n), each query O(1).  Indices 0-based, ranges inclusive.
//
//  HOW TO USE
//    spBuild(a);              // a is a vector<ll>
//    spQuery(l, r);           // min of a[l..r]   (needs l <= r)
//
//  To get max / gcd instead: change spOp (line marked <-- EDIT).
//  Works only for ops where overlapping is harmless: min, max, gcd, &, |.
//  NOT for sum (use prefix sums) or xor.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ======================= COPY FROM HERE =======================
ll spOp(ll a, ll b) { return min(a, b); }   // <-- EDIT: max(a,b) / __gcd(a,b)

vector<vector<ll>> sp;   // sp[j][i] = op of the block a[i .. i + 2^j - 1]

void spBuild(const vector<ll>& a) {
    int len = a.size(), levels = __lg(max(len, 1)) + 1;
    sp.assign(levels, vector<ll>(len));
    sp[0] = a;                                           // blocks of length 1
    for (int j = 1; j < levels; j++)                     // blocks of length 2^j =
        for (int i = 0; i + (1 << j) <= len; i++)          //   two blocks of 2^(j-1)
            sp[j][i] = spOp(sp[j - 1][i], sp[j - 1][i + (1 << (j - 1))]);
}

// op over a[l..r]: cover it with two (possibly overlapping) blocks of length 2^j
ll spQuery(int l, int r) {
    int j = __lg(r - l + 1);
    return spOp(sp[j][l], sp[j][r - (1 << j) + 1]);
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    vector<ll> a = {5, 3, 8, 1, 9, 2, 7};
    spBuild(a);
    cout << spQuery(0, 2) << "\n";  // 3
    cout << spQuery(2, 5) << "\n";  // 1
    cout << spQuery(4, 4) << "\n";  // 9
}
#endif
