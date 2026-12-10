// =====================================================================
//  TWO POINTERS / SLIDING WINDOW
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE  (window functions need NON-NEGATIVE values; pair functions need a SORTED array)
//    longestWindowAtMost(a, K);    // longest subarray with sum <= K
//    shortestWindowAtLeast(a, S);  // shortest subarray with sum >= S (0 if none)
//    countWindowsAtMost(a, K);     // number of subarrays with sum <= K
//    longestAtMostKDistinct(a, k); // longest subarray with at most k different values
//    pairWithSum(a, target);       // {i, j}, i < j, a[i] + a[j] == target, or {-1, -1}
//    countPairsAtMost(a, X);       // pairs i < j with a[i] + a[j] <= X
//
//  THE PATTERN (write your own for other conditions):
//    for (int r = 0, l = 0; r < n; r++) {
//        add a[r];
//        while (window [l, r] is bad) remove a[l++];
//        window [l, r] is the longest good window ending at r
//    }
//  Works whenever "a good window stays good when you shrink it". O(n): l and r only move right.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== longestWindowAtMost =====
int longestWindowAtMost(const vector<ll>& a, ll K) {
    int best = 0;
    ll sum = 0;
    for (int r = 0, l = 0; r < (int)a.size(); r++) {
        sum += a[r];
        while (l <= r && sum > K) sum -= a[l++];
        best = max(best, r - l + 1);
    }
    return best;
}

// ===== shortestWindowAtLeast =====
// Here the window is "good" when the sum is big enough: shrink WHILE it stays good.
int shortestWindowAtLeast(const vector<ll>& a, ll S) {
    int best = INT_MAX;
    ll sum = 0;
    for (int r = 0, l = 0; r < (int)a.size(); r++) {
        sum += a[r];
        while (l <= r && sum >= S) { best = min(best, r - l + 1); sum -= a[l++]; }
    }
    return best == INT_MAX ? 0 : best;
}

// ===== countWindowsAtMost =====
// Every l' in [l, r] gives a good window ending at r: add r - l + 1.
ll countWindowsAtMost(const vector<ll>& a, ll K) {
    ll cnt = 0, sum = 0;
    for (int r = 0, l = 0; r < (int)a.size(); r++) {
        sum += a[r];
        while (l <= r && sum > K) sum -= a[l++];
        cnt += r - l + 1;
    }
    return cnt;
}

// ===== longestAtMostKDistinct =====
int longestAtMostKDistinct(const vector<ll>& a, int k) {
    map<ll, int> cnt;
    int best = 0;
    for (int r = 0, l = 0; r < (int)a.size(); r++) {
        cnt[a[r]]++;
        while ((int)cnt.size() > k) {
            if (--cnt[a[l]] == 0) cnt.erase(a[l]);
            l++;
        }
        best = max(best, r - l + 1);
    }
    return best;
}

// ===== pairWithSum + countPairsAtMost (sorted a) =====
// Start at both ends. Sum too small -> only moving i right can help; too big -> move j left.
pair<int, int> pairWithSum(const vector<ll>& a, ll target) {
    int i = 0, j = (int)a.size() - 1;
    while (i < j) {
        ll s = a[i] + a[j];
        if (s == target) return {i, j};
        if (s < target) i++; else j--;
    }
    return {-1, -1};
}

ll countPairsAtMost(const vector<ll>& a, ll X) {
    ll cnt = 0;
    int i = 0, j = (int)a.size() - 1;
    while (i < j) {
        if (a[i] + a[j] <= X) { cnt += j - i; i++; }   // a[i] works with every a[i+1..j]
        else j--;
    }
    return cnt;
}
// =====

#ifdef LOCAL
int main() {
    vector<ll> a = {2, 1, 3, 4, 1, 1, 5};
    cout << longestWindowAtMost(a, 6) << " " << shortestWindowAtLeast(a, 7) << " "
         << countWindowsAtMost(a, 4) << "\n";                                 // 3 2 9
    cout << longestAtMostKDistinct({1, 2, 1, 3, 3, 3, 2}, 2) << "\n";         // 4
    auto [i, j] = pairWithSum({1, 3, 4, 6, 9}, 10);
    cout << i << " " << j << " " << countPairsAtMost({1, 3, 4, 6, 9}, 7) << "\n";   // 0 4 4
    mt19937 rng(1);                                                           // brute-force check
    for (int it = 0; it < 2000; it++) {
        int n = rng() % 12 + 1; vector<ll> b(n);
        for (ll& x : b) x = rng() % 6;
        ll K = rng() % 15;
        int L = 0, S = INT_MAX; ll C = 0, P = 0;
        for (int l = 0; l < n; l++) { ll s = 0; for (int r = l; r < n; r++) { s += b[r];
            if (s <= K) { L = max(L, r - l + 1); C++; } if (s >= K) S = min(S, r - l + 1); } }
        vector<ll> c = b; sort(c.begin(), c.end());
        for (int x = 0; x < n; x++) for (int y = x + 1; y < n; y++) P += c[x] + c[y] <= K;
        if (L != longestWindowAtMost(b, K) || C != countWindowsAtMost(b, K) ||
            (S == INT_MAX ? 0 : S) != shortestWindowAtLeast(b, K) || P != countPairsAtMost(c, K)) { cout << "BAD\n"; return 0; }
    }
    cout << "brute OK\n";
}
#endif
