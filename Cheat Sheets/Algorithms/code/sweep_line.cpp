// =====================================================================
//  SWEEP LINE over intervals — sort the events, walk left to right once
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE  (intervals are {start, end}, CLOSED: [start, end], integers)
//    mergeIntervals(iv);          // union as disjoint sorted intervals ([1,3] + [3,5] -> [1,5])
//    unionLength(iv);             // total length covered (end - start per merged piece)
//    maxOverlap(iv);              // largest number of intervals sharing one point
//    coverCounts(iv);             // cnt[k] = how many integer points are covered exactly k times
//
//  THE PATTERN: turn each interval into events (+1 at start, -1 just after end), sort them,
//  keep a running count while walking. Between two event positions nothing changes.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== mergeIntervals + unionLength =====
// Sort by start; extend the last piece while the next interval starts inside it.   O(n log n)
vector<pair<ll, ll>> mergeIntervals(vector<pair<ll, ll>> iv) {
    sort(iv.begin(), iv.end());
    vector<pair<ll, ll>> res;
    for (auto [s, e] : iv) {
        if (!res.empty() && s <= res.back().second) res.back().second = max(res.back().second, e);
        else res.push_back({s, e});
    }
    return res;
}

ll unionLength(const vector<pair<ll, ll>>& iv) {
    ll total = 0;
    for (auto [s, e] : mergeIntervals(iv)) total += e - s;
    return total;
}

// ===== maxOverlap =====
// Events (position, +1/-1). At equal positions the +1 comes first (closed intervals:
// [1,3] and [3,5] share the point 3).                                             O(n log n)
int maxOverlap(const vector<pair<ll, ll>>& iv) {
    vector<pair<ll, int>> ev;
    for (auto [s, e] : iv) { ev.push_back({s, -1}); ev.push_back({e, +1}); }   // -1 sorts first = start
    sort(ev.begin(), ev.end());
    int cur = 0, best = 0;
    for (auto [x, t] : ev) {
        if (t == -1) best = max(best, ++cur);
        else cur--;
    }
    return best;
}

// ===== coverCounts =====
// +1 at s, -1 at e + 1. Between consecutive event positions p and q, the count stays the same
// for q - p integer points.                                                       O(n log n)
vector<ll> coverCounts(const vector<pair<ll, ll>>& iv) {
    map<ll, int> delta;
    for (auto [s, e] : iv) { delta[s]++; delta[e + 1]--; }
    vector<ll> cnt(iv.size() + 1, 0);
    int cur = 0;
    ll prev = 0;
    for (auto [x, d] : delta) {
        if (cur > 0) cnt[cur] += x - prev;
        cur += d;
        prev = x;
    }
    return cnt;                                    // cnt[0] is not computed (infinite)
}
// =====

#ifdef LOCAL
int main() {
    vector<pair<ll, ll>> iv = {{1, 3}, {2, 6}, {8, 10}, {9, 12}, {15, 15}};
    for (auto [s, e] : mergeIntervals(iv)) cout << "[" << s << "," << e << "] ";   // [1,6] [8,12] [15,15]
    cout << "\n" << unionLength(iv) << " " << maxOverlap(iv) << "\n";              // 9 2
    vector<ll> c = coverCounts({{0, 3}, {1, 3}, {3, 8}});
    cout << c[1] << " " << c[2] << " " << c[3] << "\n";                            // 6 2 1
    mt19937 rng(6);                                                                // brute-force check
    for (int it = 0; it < 1000; it++) {
        int n = rng() % 6 + 1; vector<pair<ll, ll>> v(n);
        for (auto& [s, e] : v) { s = rng() % 15; e = s + rng() % 5; }
        vector<int> cov(25, 0);
        for (auto [s, e] : v) for (ll x = s; x <= e; x++) cov[x]++;
        vector<ll> cnt(n + 1, 0); int mx = 0;
        for (int x : cov) { if (x) cnt[x]++; mx = max(mx, x); }
        vector<ll> got = coverCounts(v);
        for (int k = 1; k <= n; k++) if (cnt[k] != got[k]) { cout << "BAD cover\n"; return 0; }
        if (mx != maxOverlap(v)) { cout << "BAD overlap\n"; return 0; }
    }
    cout << "brute OK\n";
}
#endif
