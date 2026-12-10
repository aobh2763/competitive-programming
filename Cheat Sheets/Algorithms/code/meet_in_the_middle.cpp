// =====================================================================
//  MEET IN THE MIDDLE — 2^40 is too many, but 2 * 2^20 is fine
//  Split the items into two halves, list every subset of each half (about 10^6 each),
//  then combine the two lists with sorting + binary search / two pointers.
//
//  HOW TO USE  (n <= ~40)
//    subsetSums(a);               // every subset sum of a (2^n values, n <= ~22)
//    countSubsetsEqual(a, X);     // subsets of a with sum exactly X
//    countSubsetsAtMost(a, X);    // subsets with sum <= X
//    maxSubsetSumMod(a, m);       // max of (subset sum) mod m
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ======================= COPY FROM HERE =======================
// Sums of all subsets, built by doubling: for each element, old sums and old sums + it.
vector<ll> subsetSums(const vector<ll>& a) {
    vector<ll> s = {0};
    for (ll x : a) {
        int k = s.size();
        for (int i = 0; i < k; i++) s.push_back(s[i] + x);
    }
    return s;
}

// A subset = (part from the left half) + (part from the right half).
ll countSubsetsEqual(const vector<ll>& a, ll X) {
    int h = a.size() / 2;
    vector<ll> L = subsetSums(vector<ll>(a.begin(), a.begin() + h));
    vector<ll> R = subsetSums(vector<ll>(a.begin() + h, a.end()));
    sort(R.begin(), R.end());
    ll cnt = 0;
    for (ll s : L) cnt += upper_bound(R.begin(), R.end(), X - s) - lower_bound(R.begin(), R.end(), X - s);
    return cnt;
}

ll countSubsetsAtMost(const vector<ll>& a, ll X) {
    int h = a.size() / 2;
    vector<ll> L = subsetSums(vector<ll>(a.begin(), a.begin() + h));
    vector<ll> R = subsetSums(vector<ll>(a.begin() + h, a.end()));
    sort(R.begin(), R.end());
    ll cnt = 0;
    for (ll s : L) cnt += upper_bound(R.begin(), R.end(), X - s) - R.begin();
    return cnt;
}

// Work with sums mod m. For each left value x, the best partner is the largest right value
// y < m - x (no wrap-around); otherwise the largest y overall (wraps once).
ll maxSubsetSumMod(const vector<ll>& a, ll m) {
    int h = a.size() / 2;
    vector<ll> L = subsetSums(vector<ll>(a.begin(), a.begin() + h));
    vector<ll> R = subsetSums(vector<ll>(a.begin() + h, a.end()));
    for (ll& x : L) x %= m;
    for (ll& x : R) x %= m;
    sort(R.begin(), R.end());
    ll best = 0;
    for (ll x : L) {
        auto it = lower_bound(R.begin(), R.end(), m - x);
        if (it != R.begin()) best = max(best, x + *prev(it));
        best = max(best, (x + R.back()) % m);
    }
    return best;
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    vector<ll> a = {3, 34, 4, 12, 5, 2};
    cout << countSubsetsEqual(a, 9) << " " << countSubsetsAtMost(a, 9) << "\n";   // 2 12
    cout << maxSubsetSumMod({5, 2, 4, 1}, 4) << "\n";                             // 3
    mt19937 rng(4);                                                               // brute-force check
    for (int it = 0; it < 300; it++) {
        int n = rng() % 12 + 1; vector<ll> b(n);
        for (ll& x : b) x = rng() % 20;
        ll X = rng() % 60, m = rng() % 30 + 1, e = 0, le = 0, mx = 0;
        for (ll s : subsetSums(b)) { e += s == X; le += s <= X; mx = max(mx, s % m); }
        if (e != countSubsetsEqual(b, X) || le != countSubsetsAtMost(b, X) || mx != maxSubsetSumMod(b, m)) { cout << "BAD\n"; return 0; }
    }
    cout << "brute OK\n";
}
#endif
