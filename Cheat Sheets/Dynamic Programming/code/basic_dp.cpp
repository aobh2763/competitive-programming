// =====================================================================
//  BASIC DP — 1D recurrences and grid DP
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE
//    climbStairs(n, k, mod);        // ways to climb n stairs with steps of 1..k
//    maxSumNoAdjacent(a);           // max sum of chosen elements, no two neighbours
//    minPathSum(g);                 // cheapest top-left -> bottom-right path (right/down)
//    countPaths(g, mod);            // number of right/down paths avoiding '#'
//    largestSquare(g);              // side of the biggest all-'1' square
//
//  Every DP = 1) state  2) transition  3) base case  4) order  5) answer.
//  The comment above each function lists those 5 things.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== climbStairs =====
// state:      dp[i] = number of ways to stand on step i
// transition: dp[i] = dp[i-1] + dp[i-2] + ... + dp[i-k]   (the last jump was 1..k)
// base:       dp[0] = 1 (standing at the bottom, one way: do nothing)
// order:      i = 1, 2, ..., n          answer: dp[n]           O(n * k)
ll climbStairs(int N, int k, ll mod) {
    vector<ll> dp(N + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= k && j <= i; j++)
            dp[i] = (dp[i] + dp[i - j]) % mod;
    return dp[N];
}

// ===== maxSumNoAdjacent ("house robber") =====
// state:      take = best total if the CURRENT element is chosen,
//             skip = best total if it is NOT chosen
// transition: newTake = skip + x        (previous one must be skipped)
//             newSkip = max(take, skip) (previous one can be anything)
// base:       both 0 before the first element      answer: max(take, skip)   O(n)
ll maxSumNoAdjacent(const vector<ll>& a) {
    ll take = 0, skip = 0;
    for (ll x : a) {
        ll newTake = skip + x;
        skip = max(skip, take);
        take = newTake;
    }
    return max(take, skip);
}

// ===== minPathSum =====
// state:      dp[i][j] = cheapest path from (0,0) to (i,j)
// transition: dp[i][j] = g[i][j] + min(dp[i-1][j], dp[i][j-1])   (came from above or left)
// base:       dp[0][0] = g[0][0]
// order:      row by row, left to right      answer: dp[R-1][C-1]   O(R * C)
ll minPathSum(const vector<vector<ll>>& g) {
    int R = g.size(), C = g[0].size();
    vector<vector<ll>> dp(R, vector<ll>(C, 0));
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            if (i == 0 && j == 0) { dp[i][j] = g[i][j]; continue; }
            ll best = LLONG_MAX;
            if (i > 0) best = min(best, dp[i - 1][j]);
            if (j > 0) best = min(best, dp[i][j - 1]);
            dp[i][j] = best + g[i][j];
        }
    return dp[R - 1][C - 1];
}

// ===== countPaths =====
// state:      dp[i][j] = number of paths from (0,0) to (i,j)
// transition: dp[i][j] = dp[i-1][j] + dp[i][j-1], and 0 on a '#' cell
// base:       dp[0][0] = 1 (if it is not '#')      answer: dp[R-1][C-1]   O(R * C)
ll countPaths(const vector<string>& g, ll mod) {
    int R = g.size(), C = g[0].size();
    vector<vector<ll>> dp(R, vector<ll>(C, 0));
    if (g[0][0] == '#') return 0;
    dp[0][0] = 1;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            if (g[i][j] == '#') { dp[i][j] = 0; continue; }
            if (i > 0) dp[i][j] = (dp[i][j] + dp[i - 1][j]) % mod;
            if (j > 0) dp[i][j] = (dp[i][j] + dp[i][j - 1]) % mod;
        }
    return dp[R - 1][C - 1];
}

// ===== largestSquare =====
// state:      dp[i][j] = side of the biggest all-'1' square whose BOTTOM-RIGHT corner is (i,j)
// transition: dp[i][j] = 1 + min(up, left, up-left) if g[i][j] == '1', else 0
// base:       first row / first column: 1 if '1'      answer: max of all dp   O(R * C)
int largestSquare(const vector<string>& g) {
    int R = g.size(), C = g[0].size(), best = 0;
    vector<vector<int>> dp(R, vector<int>(C, 0));
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            if (g[i][j] != '1') continue;
            if (i == 0 || j == 0) dp[i][j] = 1;
            else dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
            best = max(best, dp[i][j]);
        }
    return best;
}
// =====

#ifdef LOCAL
int main() {
    cout << climbStairs(5, 2, 1'000'000'007) << "\n";                        // 8
    cout << maxSumNoAdjacent({2, 7, 9, 3, 1}) << "\n";                       // 12 (2 + 9 + 1)
    cout << minPathSum({{1, 3, 1}, {1, 5, 1}, {4, 2, 1}}) << "\n";           // 7
    cout << countPaths({"...", ".#.", "..."}, 1'000'000'007) << "\n";        // 2
    cout << largestSquare({"10100", "10111", "11111", "10010"}) << "\n";     // 2
}
#endif
