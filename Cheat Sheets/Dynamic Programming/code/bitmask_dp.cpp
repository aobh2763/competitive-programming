// =====================================================================
//  BITMASK DP — the state is a SET of at most ~20 items, stored as one integer
//  bit i of mask = 1  <=>  item i is in the set.   Practical for n <= 20.
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE
//    tsp(d);                      // shortest round trip 0 -> every node once -> 0
//    assignment(cost);            // n workers, n jobs, each worker a different job: min cost
//    countHamiltonianPaths(g);    // paths visiting every node exactly once (directed)
//    minBins(w, cap);             // fewest bins of capacity cap holding all items
//
//  Bit cheat sheet:
//    mask >> i & 1          is item i in the set?
//    mask | (1 << i)        add item i
//    mask & ~(1 << i)       remove item i
//    (1 << n) - 1           the set of ALL n items
//    __builtin_popcount(m)  how many items are in the set
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// --- your solution probably already has this (don't copy twice) ---
const ll INF = LLONG_MAX / 4;

// ===== tsp (Held-Karp) =====
// state:      dp[mask][v] = shortest path that starts at 0, visits exactly the nodes in mask,
//             and is now standing at v
// transition: go to an unvisited u:  dp[mask | 1<<u][u] = dp[mask][v] + d[v][u]
// base:       dp[{0}][0] = 0
// answer:     min over v of dp[ALL][v] + d[v][0]   (walk back home)
// O(2^n * n^2) time, O(2^n * n) memory. d[u][v] = INF means "no edge". Returns INF if no tour.
ll tsp(const vector<vector<ll>>& d) {
    int N = d.size();
    if (N == 1) return 0;
    int ALL = (1 << N) - 1;
    vector<vector<ll>> dp(1 << N, vector<ll>(N, INF));
    dp[1][0] = 0;
    for (int mask = 1; mask <= ALL; mask += 2)         // odd masks = sets containing node 0
        for (int v = 0; v < N; v++) {
            if (dp[mask][v] >= INF) continue;
            for (int u = 0; u < N; u++) {
                if (mask >> u & 1 || d[v][u] >= INF) continue;
                int nmask = mask | (1 << u);
                dp[nmask][u] = min(dp[nmask][u], dp[mask][v] + d[v][u]);
            }
        }
    ll best = INF;
    for (int v = 1; v < N; v++)
        if (dp[ALL][v] < INF && d[v][0] < INF) best = min(best, dp[ALL][v] + d[v][0]);
    return best;
}

// ===== assignment =====
// state:      dp[mask] = cheapest way to give the jobs in mask to the first popcount(mask)
//             workers (worker i always takes the i-th job chosen)
// transition: worker i = popcount(mask) takes a free job j: dp[mask | 1<<j] += cost[i][j]
// base:       dp[0] = 0                     answer: dp[ALL]            O(2^n * n)
ll assignment(const vector<vector<ll>>& cost) {
    int N = cost.size();
    vector<ll> dp(1 << N, INF);
    dp[0] = 0;
    for (int mask = 0; mask < (1 << N); mask++) {
        if (dp[mask] >= INF) continue;
        int i = __builtin_popcount(mask);          // the next worker
        if (i == N) continue;
        for (int j = 0; j < N; j++)
            if (!(mask >> j & 1))
                dp[mask | (1 << j)] = min(dp[mask | (1 << j)], dp[mask] + cost[i][j]);
    }
    return dp[(1 << N) - 1];
}

// ===== countHamiltonianPaths =====
// state:      dp[mask][v] = number of paths visiting exactly mask and ending at v
// transition: extend to an unvisited u with an edge v -> u
// base:       dp[{v}][v] = 1 for every v (a path of one node)
// answer:     sum over v of dp[ALL][v]          O(2^n * n^2)
ll countHamiltonianPaths(const vector<vector<int>>& g) {
    int N = g.size();
    vector<vector<ll>> dp(1 << N, vector<ll>(N, 0));
    for (int v = 0; v < N; v++) dp[1 << v][v] = 1;
    for (int mask = 1; mask < (1 << N); mask++)
        for (int v = 0; v < N; v++) {
            if (dp[mask][v] == 0) continue;
            for (int u = 0; u < N; u++)
                if (!(mask >> u & 1) && g[v][u]) dp[mask | (1 << u)][u] += dp[mask][v];
        }
    ll total = 0;
    for (int v = 0; v < N; v++) total += dp[(1 << N) - 1][v];
    return total;
}

// ===== minBins =====
// state:      dp[mask] = {bins used, load of the last (open) bin} for packing the items in
//             mask, the smallest pair (fewest bins first, then emptiest last bin)
// transition: put item i into the open bin if it fits, otherwise open a new bin
// base:       dp[0] = {1, 0} (one empty bin)       answer: dp[ALL].first     O(2^n * n)
int minBins(const vector<int>& w, int cap) {
    int N = w.size();
    vector<pair<int, int>> dp(1 << N, {N + 1, 0});
    dp[0] = {1, 0};
    for (int mask = 0; mask < (1 << N); mask++) {
        if (dp[mask].first > N) continue;
        for (int i = 0; i < N; i++) {
            if (mask >> i & 1) continue;
            pair<int, int> nxt = dp[mask];
            if (nxt.second + w[i] <= cap) nxt.second += w[i];
            else { nxt.first++; nxt.second = w[i]; }
            dp[mask | (1 << i)] = min(dp[mask | (1 << i)], nxt);
        }
    }
    return dp[(1 << N) - 1].first;
}
// =====

#ifdef LOCAL
int main() {
    vector<vector<ll>> d = {{0, 10, 15, 20}, {10, 0, 35, 25}, {15, 35, 0, 30}, {20, 25, 30, 0}};
    cout << tsp(d) << "\n";                                                         // 80
    cout << assignment({{9, 2, 7, 8}, {6, 4, 3, 7}, {5, 8, 1, 8}, {7, 6, 9, 4}}) << "\n";  // 13
    cout << countHamiltonianPaths({{0, 1, 1}, {1, 0, 1}, {1, 1, 0}}) << "\n";       // 6
    cout << minBins({4, 8, 1, 4, 2, 1}, 10) << "\n";                                // 2
}
#endif
