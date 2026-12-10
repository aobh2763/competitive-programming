// =====================================================================
//  LAZY SEGMENT TREE  —  range ADD + range SUM / MIN / MAX
//  "Add v to every element of [l, r]", then "sum/min/max of [l, r]".
//  O(log n) per operation.  Indices 0-based, ranges inclusive [l, r].
//
//  HOW TO USE
//    lazyBuild(a);              // a is a vector<ll>   (or vector<ll>(n, 0))
//    lazyAdd(l, r, v);          // a[l..r] += v
//    lazySum(l, r);             // a[l] + ... + a[r]
//    lazyMin(l, r);             // min of a[l..r]
//    lazyMax(l, r);             // max of a[l..r]
//
//  Need "SET every element of [l, r] to v" instead of add? See notes.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ======================= COPY FROM HERE =======================
int lazyN;
vector<ll> lzSum, lzMin, lzMax;   // answer stored in each node
vector<ll> lzTag;                 // "add this to all my children later" note

void lazyPull(int node) {         // recompute node from its two children
    lzSum[node] = lzSum[2 * node] + lzSum[2 * node + 1];
    lzMin[node] = min(lzMin[2 * node], lzMin[2 * node + 1]);
    lzMax[node] = max(lzMax[2 * node], lzMax[2 * node + 1]);
}

// Add v to the whole segment [l, r] of this node, and leave a note for its kids.
void lazyApply(int node, int l, int r, ll v) {
    lzSum[node] += v * (r - l + 1);
    lzMin[node] += v;
    lzMax[node] += v;
    lzTag[node] += v;
}

// Hand the note down to the two children before we visit them.
void lazyPush(int node, int l, int r) {
    if (lzTag[node] == 0) return;
    int mid = (l + r) / 2;
    lazyApply(2 * node, l, mid, lzTag[node]);
    lazyApply(2 * node + 1, mid + 1, r, lzTag[node]);
    lzTag[node] = 0;
}

void lazyBuildRec(const vector<ll>& a, int node, int l, int r) {
    lzTag[node] = 0;
    if (l == r) { lzSum[node] = lzMin[node] = lzMax[node] = a[l]; return; }
    int mid = (l + r) / 2;
    lazyBuildRec(a, 2 * node, l, mid);
    lazyBuildRec(a, 2 * node + 1, mid + 1, r);
    lazyPull(node);
}

void lazyBuild(const vector<ll>& a) {
    lazyN = a.size();
    lzSum.assign(4 * lazyN, 0); lzMin.assign(4 * lazyN, 0);
    lzMax.assign(4 * lazyN, 0); lzTag.assign(4 * lazyN, 0);
    lazyBuildRec(a, 1, 0, lazyN - 1);
}

void lazyAddRec(int node, int l, int r, int ql, int qr, ll v) {
    if (qr < l || r < ql) return;                                  // no overlap
    if (ql <= l && r <= qr) { lazyApply(node, l, r, v); return; }  // fully inside: stop here
    lazyPush(node, l, r);                                          // partial: go deeper
    int mid = (l + r) / 2;
    lazyAddRec(2 * node, l, mid, ql, qr, v);
    lazyAddRec(2 * node + 1, mid + 1, r, ql, qr, v);
    lazyPull(node);
}

// a[l..r] += v
void lazyAdd(int l, int r, ll v) { lazyAddRec(1, 0, lazyN - 1, l, r, v); }

// type: 0 = sum, 1 = min, 2 = max
ll lazyQueryRec(int node, int l, int r, int ql, int qr, int type) {
    if (qr < l || r < ql) return type == 0 ? 0 : (type == 1 ? LLONG_MAX : LLONG_MIN);
    if (ql <= l && r <= qr) return type == 0 ? lzSum[node] : (type == 1 ? lzMin[node] : lzMax[node]);
    lazyPush(node, l, r);
    int mid = (l + r) / 2;
    ll A = lazyQueryRec(2 * node, l, mid, ql, qr, type);
    ll B = lazyQueryRec(2 * node + 1, mid + 1, r, ql, qr, type);
    return type == 0 ? A + B : (type == 1 ? min(A, B) : max(A, B));
}

ll lazySum(int l, int r) { return lazyQueryRec(1, 0, lazyN - 1, l, r, 0); }
ll lazyMin(int l, int r) { return lazyQueryRec(1, 0, lazyN - 1, l, r, 1); }
ll lazyMax(int l, int r) { return lazyQueryRec(1, 0, lazyN - 1, l, r, 2); }
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    vector<ll> a = {1, 2, 3, 4, 5};
    lazyBuild(a);
    lazyAdd(1, 3, 10);                 // a = 1 12 13 14 5
    cout << lazySum(0, 4) << "\n";     // 45
    cout << lazySum(2, 2) << "\n";     // 13
    cout << lazyMin(0, 4) << "\n";     // 1
    cout << lazyMax(0, 2) << "\n";     // 13
}
#endif
