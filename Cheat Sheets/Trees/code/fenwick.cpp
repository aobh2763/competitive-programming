// =====================================================================
//  FENWICK TREE (Binary Indexed Tree)
//  "Change one value, then ask for the sum of a range."   O(log n) each
//
//  Indices are 0-based, ranges are inclusive [l, r]  (same as a vector).
//
//  HOW TO USE
//    fenInit(n);              // n zeros
//    fenAdd(i, v);            // a[i] += v
//    fenSum(l, r);            // a[l] + a[l+1] + ... + a[r]
//    fenPrefix(i);            // a[0] + ... + a[i]   (i = -1 gives 0)
//    fenKth(k);               // smallest i with a[0] + ... + a[i] >= k
//                             // (only if every a[i] >= 0; returns n if none)
//
//  Start from an array:   fenInit(n); for (i...) fenAdd(i, a[i]);
//  SET a[i] = v (not add): fenAdd(i, v - a[i]); a[i] = v;   (keep your own a)
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ======================= COPY FROM HERE =======================
vector<ll> fen;   // internally 1-based: fen[1..n]. fen[0] is unused.

void fenInit(int len) {
    fen.assign(len + 1, 0);
}

// a[i] += v
void fenAdd(int i, ll v) {
    for (i++; i < (int)fen.size(); i += i & -i)   // i & -i = lowest set bit of i
        fen[i] += v;
}

// a[0] + ... + a[i]
ll fenPrefix(int i) {
    ll s = 0;
    for (i++; i > 0; i -= i & -i)
        s += fen[i];
    return s;
}

// a[l] + ... + a[r]
ll fenSum(int l, int r) {
    if (l > r) return 0;
    return fenPrefix(r) - fenPrefix(l - 1);
}

// Smallest i with fenPrefix(i) >= k. Needs all values >= 0. Returns n if none.
int fenKth(ll k) {
    int len = (int)fen.size() - 1, pos = 0;
    for (int step = 1 << __lg(max(len, 1)); step > 0; step >>= 1)
        if (pos + step <= len && fen[pos + step] < k) {
            pos += step;
            k -= fen[pos];
        }
    return pos;
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    vector<ll> a = {5, 3, 8, 1, 9, 2};
    fenInit(a.size());
    for (int i = 0; i < (int)a.size(); i++) fenAdd(i, a[i]);

    cout << fenSum(1, 3) << "\n";   // 3 + 8 + 1 = 12
    fenAdd(2, -8);                  // a[2] becomes 0
    cout << fenSum(1, 3) << "\n";   // 3 + 0 + 1 = 4
    cout << fenKth(9) << "\n";      // prefix sums 5 8 8 9 ... -> index 3
}
#endif
