// =====================================================================
//  GREEDY CLASSICS — sort by the right key, then take the best choice every time
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE  (intervals are {start, end}, closed: [start, end])
//    maxNonOverlapping(iv);       // most intervals with no two sharing a point
//    minPointsToHitAll(iv);       // fewest points so that every interval contains one
//    fractionalKnapsack(items, W);// items {weight, value}; you may take parts of an item
//    huffmanCost(w);              // merge all piles, merging x and y costs x + y: min total
//    maxProfitDeadlines(jobs);    // jobs {deadline, profit}, each takes 1 time unit
//    largestConcatenation(nums);  // order strings so the concatenation is largest
//
//  A greedy is only correct if you can argue "swapping to my choice never hurts"
//  (an exchange argument). If you can't, test it against a brute force (stress.sh).
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== maxNonOverlapping + minPointsToHitAll =====
// Sort by END. The interval that ends first leaves the most room for the rest.     O(n log n)
int maxNonOverlapping(vector<pair<ll, ll>> iv) {
    sort(iv.begin(), iv.end(), [](auto& x, auto& y) { return x.second < y.second; });
    int cnt = 0;
    ll lastEnd = LLONG_MIN;
    for (auto [s, e] : iv) if (s > lastEnd) { cnt++; lastEnd = e; }   // touching = overlapping
    return cnt;
}

// Same order: an interval not hit yet gets a point at its END (that hits as many later ones
// as possible). The answer equals maxNonOverlapping.
vector<ll> minPointsToHitAll(vector<pair<ll, ll>> iv) {
    sort(iv.begin(), iv.end(), [](auto& x, auto& y) { return x.second < y.second; });
    vector<ll> pts;
    for (auto [s, e] : iv) if (pts.empty() || pts.back() < s) pts.push_back(e);
    return pts;
}

// ===== fractionalKnapsack =====
// Best value per unit of weight first.                                           O(n log n)
double fractionalKnapsack(vector<pair<ll, ll>> items, ll W) {
    sort(items.begin(), items.end(), [](auto& x, auto& y) {
        return (__int128)x.second * y.first > (__int128)y.second * x.first;   // v1/w1 > v2/w2
    });
    double total = 0;
    for (auto [w, v] : items) {
        if (W <= 0) break;
        ll take = min(w, W);
        total += (double)v * take / w;
        W -= take;
    }
    return total;
}

// ===== huffmanCost =====
// Always merge the two smallest piles (they get added the most times, so keep them small).
ll huffmanCost(const vector<ll>& w) {
    priority_queue<ll, vector<ll>, greater<ll>> pq(w.begin(), w.end());
    ll cost = 0;
    while (pq.size() > 1) {
        ll x = pq.top(); pq.pop();
        ll y = pq.top(); pq.pop();
        cost += x + y;
        pq.push(x + y);
    }
    return cost;
}

// ===== maxProfitDeadlines =====
// Go by deadline; keep the chosen jobs in a min-heap of profits. If there are more jobs than
// time slots, drop the least profitable one.                                      O(n log n)
ll maxProfitDeadlines(vector<pair<ll, ll>> jobs) {
    sort(jobs.begin(), jobs.end());
    priority_queue<ll, vector<ll>, greater<ll>> chosen;
    ll total = 0;
    for (auto [d, p] : jobs) {
        chosen.push(p); total += p;
        if ((ll)chosen.size() > d) { total -= chosen.top(); chosen.pop(); }
    }
    return total;
}

// ===== largestConcatenation =====
// Put x before y iff x + y > y + x (compare the two ways of gluing them).
string largestConcatenation(vector<string> nums) {
    sort(nums.begin(), nums.end(), [](const string& x, const string& y) { return x + y > y + x; });
    string r;
    for (auto& s : nums) r += s;
    return r;
}
// =====

#ifdef LOCAL
int main() {
    vector<pair<ll, ll>> iv = {{1, 3}, {2, 5}, {4, 6}, {6, 8}, {7, 9}};
    cout << maxNonOverlapping(iv) << " " << minPointsToHitAll(iv).size() << "\n";   // 3 3
    cout << fractionalKnapsack({{10, 60}, {20, 100}, {30, 120}}, 50) << "\n";     // 240
    cout << huffmanCost({5, 2, 4, 7}) << "\n";                                    // 35
    cout << maxProfitDeadlines({{2, 100}, {1, 19}, {2, 27}, {1, 25}, {3, 15}}) << "\n";   // 142
    cout << largestConcatenation({"3", "30", "34", "5", "9"}) << "\n";            // 9534330
    mt19937 rng(2);                                                               // brute-force check
    for (int it = 0; it < 500; it++) {
        int n = rng() % 8 + 1; vector<pair<ll, ll>> v(n);
        for (auto& [s, e] : v) { s = rng() % 10; e = s + rng() % 4; }
        int best = 0;
        for (int m = 0; m < (1 << n); m++) {
            bool ok = true;
            for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
                if ((m >> i & 1) && (m >> j & 1) && max(v[i].first, v[j].first) <= min(v[i].second, v[j].second)) ok = false;
            if (ok) best = max(best, __builtin_popcount(m));
        }
        vector<ll> pts = minPointsToHitAll(v);
        for (auto [s, e] : v) { bool hit = false; for (ll p : pts) hit |= s <= p && p <= e; if (!hit) best = -1; }
        if (best != maxNonOverlapping(v) || (int)pts.size() != best) { cout << "BAD\n"; return 0; }
        vector<pair<ll, ll>> jobs(n);
        for (auto& [d, p] : jobs) { d = rng() % 4 + 1; p = rng() % 20; }
        ll bj = 0;
        for (int m = 0; m < (1 << n); m++) {                 // feasible iff sorted deadlines >= position
            vector<ll> ds; ll pr = 0;
            for (int i = 0; i < n; i++) if (m >> i & 1) { ds.push_back(jobs[i].first); pr += jobs[i].second; }
            sort(ds.begin(), ds.end()); bool ok = true;
            for (int i = 0; i < (int)ds.size(); i++) if (ds[i] < i + 1) ok = false;
            if (ok) bj = max(bj, pr);
        }
        if (bj != maxProfitDeadlines(jobs)) { cout << "BAD jobs\n"; return 0; }
    }
    cout << "brute OK\n";
}
#endif
