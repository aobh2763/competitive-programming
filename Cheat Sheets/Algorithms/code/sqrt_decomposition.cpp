// =====================================================================
//  SQRT DECOMPOSITION & MO'S ALGORITHM
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE (blocks: range add + range sum, O(sqrt n) each)
//    sqInit(a);                   // a = vector<ll>, 0-based
//    sqAdd(l, r, v);              // a[l..r] += v      (inclusive)
//    sqQuery(l, r);               // sum of a[l..r]
//
//  HOW TO USE (Mo: many OFFLINE range queries, here "how many distinct values in a[l..r]")
//    moA = values compressed to 0..n-1 (see compress in Utilities/array_utils);
//    vector<ll> ans = moSolve(queries);   // queries = {l, r} inclusive; answers in input order
//    For another question, change ONLY moAdd, moRemove and what moSolve records.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== sqInit + sqAdd + sqQuery =====
// Cut a into blocks of size B ~ sqrt(n). Each block keeps its sum and a pending "add to all".
// A query touches at most 2 partial blocks (element by element) + whole blocks (O(1) each).
int sqB;
vector<ll> sqA, sqSum, sqLazy;

void sqInit(const vector<ll>& a) {
    int N = a.size();
    sqB = max(1, (int)sqrt(N));
    sqA = a;
    sqSum.assign(N / sqB + 1, 0);
    sqLazy.assign(N / sqB + 1, 0);
    for (int i = 0; i < N; i++) sqSum[i / sqB] += a[i];
}

void sqAdd(int l, int r, ll v) {
    while (l <= r && l % sqB != 0) { sqA[l] += v; sqSum[l / sqB] += v; l++; }        // left part
    while (l + sqB - 1 <= r) { sqLazy[l / sqB] += v; sqSum[l / sqB] += v * sqB; l += sqB; } // whole blocks
    while (l <= r) { sqA[l] += v; sqSum[l / sqB] += v; l++; }                         // right part
}

ll sqQuery(int l, int r) {
    ll s = 0;
    while (l <= r && l % sqB != 0) { s += sqA[l] + sqLazy[l / sqB]; l++; }
    while (l + sqB - 1 <= r) { s += sqSum[l / sqB]; l += sqB; }
    while (l <= r) { s += sqA[l] + sqLazy[l / sqB]; l++; }
    return s;
}

// ===== Mo's algorithm =====
// Sort queries by (block of l, then r); then moving the window [curL, curR] from one query to
// the next costs O(sqrt n) on average: O((n + q) sqrt n) in total.
vector<int> moA, moCnt;
ll moDistinct = 0;

void moAdd(int i)    { if (moCnt[moA[i]]++ == 0) moDistinct++; }   // a[i] enters the window
void moRemove(int i) { if (--moCnt[moA[i]] == 0) moDistinct--; }   // a[i] leaves the window

vector<ll> moSolve(const vector<pair<int, int>>& qs) {
    int N = moA.size(), B = max(1, (int)(N / sqrt(max<size_t>(1, qs.size()))));
    moCnt.assign(N + 1, 0); moDistinct = 0;
    vector<int> order(qs.size());
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int x, int y) {
        int bx = qs[x].first / B, by = qs[y].first / B;
        if (bx != by) return bx < by;
        return (bx & 1) ? qs[x].second > qs[y].second : qs[x].second < qs[y].second;   // zig-zag
    });
    vector<ll> ans(qs.size());
    int curL = 0, curR = -1;                       // empty window
    for (int id : order) {
        auto [l, r] = qs[id];
        while (curR < r) moAdd(++curR);            // grow first, then shrink
        while (curL > l) moAdd(--curL);
        while (curR > r) moRemove(curR--);
        while (curL < l) moRemove(curL++);
        ans[id] = moDistinct;                      // <- record your answer here
    }
    return ans;
}
// =====

#ifdef LOCAL
int main() {
    sqInit({1, 2, 3, 4, 5, 6, 7, 8, 9, 10});
    sqAdd(2, 8, 10);
    cout << sqQuery(0, 9) << " " << sqQuery(3, 3) << "\n";                // 125 14
    moA = {1, 1, 2, 1, 3};
    for (ll x : moSolve({{0, 4}, {1, 3}, {2, 4}, {0, 1}})) cout << x << " ";   // 3 2 3 1
    cout << "\n";
    mt19937 rng(5);                                                       // brute-force check
    for (int it = 0; it < 300; it++) {
        int n = rng() % 30 + 1; vector<ll> a(n);
        for (ll& x : a) x = rng() % 10;
        sqInit(a);
        for (int op = 0; op < 50; op++) {
            int l = rng() % n, r = rng() % n; if (l > r) swap(l, r);
            if (rng() % 2) { ll v = rng() % 7; sqAdd(l, r, v); for (int i = l; i <= r; i++) a[i] += v; }
            else { ll s = 0; for (int i = l; i <= r; i++) s += a[i]; if (s != sqQuery(l, r)) { cout << "BAD sq\n"; return 0; } }
        }
        moA.assign(n, 0); for (int& x : moA) x = rng() % n;
        vector<pair<int, int>> qs(rng() % 20 + 1);
        for (auto& [l, r] : qs) { l = rng() % n; r = rng() % n; if (l > r) swap(l, r); }
        vector<ll> got = moSolve(qs);
        for (size_t k = 0; k < qs.size(); k++) {
            set<int> s(moA.begin() + qs[k].first, moA.begin() + qs[k].second + 1);
            if ((ll)s.size() != got[k]) { cout << "BAD mo\n"; return 0; }
        }
    }
    cout << "brute OK\n";
}
#endif
