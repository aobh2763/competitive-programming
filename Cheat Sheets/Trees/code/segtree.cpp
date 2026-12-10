// =====================================================================
//  SEGMENT TREE
//  "Change one value, then ask for the sum / min / max / gcd of a range."
//  O(log n) per operation.  Indices 0-based, ranges inclusive [l, r].
//
//  HOW TO USE
//    segBuild(a);             // a is a vector<ll>
//    segSet(i, v);            // a[i] = v        (to add: segSet(i, a[i] += v))
//    segQuery(l, r);          // combine a[l..r]
//
//  TO CHANGE THE OPERATION edit the two lines marked "<-- EDIT":
//      goal  | SEG_EMPTY   | segCombine
//      ------+-------------+----------------
//      sum   | 0           | a + b
//      min   | LLONG_MAX   | min(a, b)
//      max   | LLONG_MIN   | max(a, b)
//      gcd   | 0           | __gcd(a, b)
//      xor   | 0           | a ^ b
//  SEG_EMPTY must be a value that "changes nothing" when combined.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ======================= COPY FROM HERE =======================
const ll SEG_EMPTY = 0;                              // <-- EDIT
ll segCombine(ll a, ll b) { return a + b; }          // <-- EDIT

int segN;
vector<ll> seg;   // seg[node] = answer for the segment that node covers.
                  // node 1 = whole array, children of node are 2*node, 2*node+1.

void segBuildRec(const vector<ll>& a, int node, int l, int r) {
    if (l == r) { seg[node] = a[l]; return; }
    int mid = (l + r) / 2;
    segBuildRec(a, 2 * node, l, mid);
    segBuildRec(a, 2 * node + 1, mid + 1, r);
    seg[node] = segCombine(seg[2 * node], seg[2 * node + 1]);
}

void segBuild(const vector<ll>& a) {
    segN = a.size();
    seg.assign(4 * segN, SEG_EMPTY);
    segBuildRec(a, 1, 0, segN - 1);
}

void segSetRec(int node, int l, int r, int i, ll v) {
    if (l == r) { seg[node] = v; return; }
    int mid = (l + r) / 2;
    if (i <= mid) segSetRec(2 * node, l, mid, i, v);
    else          segSetRec(2 * node + 1, mid + 1, r, i, v);
    seg[node] = segCombine(seg[2 * node], seg[2 * node + 1]);
}

// a[i] = v
void segSet(int i, ll v) { segSetRec(1, 0, segN - 1, i, v); }

ll segQueryRec(int node, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return SEG_EMPTY;           // no overlap
    if (ql <= l && r <= qr) return seg[node];          // fully inside
    int mid = (l + r) / 2;                             // partial: ask both kids
    return segCombine(segQueryRec(2 * node, l, mid, ql, qr),
                      segQueryRec(2 * node + 1, mid + 1, r, ql, qr));
}

// combine of a[l..r]
ll segQuery(int l, int r) { return segQueryRec(1, 0, segN - 1, l, r); }
// ======================= COPY UNTIL HERE ======================

// ---------------- OPTIONAL EXTRA (only for a MAX tree) ----------------
// First index i >= from with a[i] >= x, or -1. O(log n).
// Needs SEG_EMPTY = LLONG_MIN and segCombine = max.
// Classic use: "find the first hotel/room/slot with at least x free space".
int segFirstAtLeastRec(int node, int l, int r, int from, ll x) {
    if (r < from || seg[node] < x) return -1;          // nothing useful here
    if (l == r) return l;
    int mid = (l + r) / 2;
    int res = segFirstAtLeastRec(2 * node, l, mid, from, x);
    if (res == -1) res = segFirstAtLeastRec(2 * node + 1, mid + 1, r, from, x);
    return res;
}
int segFirstAtLeast(int from, ll x) { return segFirstAtLeastRec(1, 0, segN - 1, from, x); }
// ----------------------------------------------------------------------

#ifdef LOCAL
int main() {
    vector<ll> a = {5, 3, 8, 1, 9, 2, 7};
    segBuild(a);
    cout << segQuery(1, 3) << "\n";  // 3 + 8 + 1 = 12
    segSet(2, 0);
    cout << segQuery(1, 3) << "\n";  // 3 + 0 + 1 = 4
    cout << segQuery(0, 6) << "\n";  // 27
}
#endif
