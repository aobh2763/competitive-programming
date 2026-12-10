// =====================================================================
//  INTERVAL DP — the state is a segment [i, j]
//  Solve short segments first, then build [i, j] from two smaller pieces split at k.
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  HOW TO USE
//    matrixChain(dims);           // matrix i is dims[i] x dims[i+1]: fewest multiplications
//    mergePiles(a);               // merge ADJACENT piles, cost = size of the new pile
//    minPalindromeCuts(s);        // fewest cuts so every piece is a palindrome
//    burstBalloons(a);            // burst k: earn a[left] * a[k] * a[right], maximise
//
//  The shape of every interval DP:
//    for len = 2 .. n:                       (short segments first)
//      for i = 0 .. n - len:   j = i + len - 1
//        dp[i][j] = best over k in [i, j) of  dp[i][k] + dp[k+1][j] + cost(i, k, j)
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// --- your solution probably already has this (don't copy twice) ---
const ll INF = LLONG_MAX / 4;

// ===== matrixChain =====
// state:      dp[i][j] = cheapest way to multiply matrices i..j into one
// transition: split as (i..k)(k+1..j): dp[i][k] + dp[k+1][j] + dims[i]*dims[k+1]*dims[j+1]
// base:       dp[i][i] = 0 (one matrix, nothing to do)      answer: dp[0][n-1]   O(n^3)
ll matrixChain(const vector<ll>& dims) {
    int N = (int)dims.size() - 1;
    if (N <= 0) return 0;
    vector<vector<ll>> dp(N, vector<ll>(N, 0));
    for (int len = 2; len <= N; len++)
        for (int i = 0; i + len - 1 < N; i++) {
            int j = i + len - 1;
            dp[i][j] = INF;
            for (int k = i; k < j; k++)
                dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j] + dims[i] * dims[k + 1] * dims[j + 1]);
        }
    return dp[0][N - 1];
}

// ===== mergePiles =====
// state:      dp[i][j] = cheapest way to merge piles i..j into one pile
// transition: the LAST merge joins (i..k) and (k+1..j) and costs sum(i..j), whatever k is
// base:       dp[i][i] = 0                                answer: dp[0][n-1]   O(n^3)
// (If ANY two piles may be merged, not only neighbours, a min-heap greedy is enough.)
ll mergePiles(const vector<ll>& a) {
    int N = a.size();
    if (N <= 1) return 0;
    vector<ll> prefix(N + 1, 0);                               // prefix sums for sum(i..j)
    for (int i = 0; i < N; i++) prefix[i + 1] = prefix[i] + a[i];
    vector<vector<ll>> dp(N, vector<ll>(N, 0));
    for (int len = 2; len <= N; len++)
        for (int i = 0; i + len - 1 < N; i++) {
            int j = i + len - 1;
            dp[i][j] = INF;
            for (int k = i; k < j; k++) dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j]);
            dp[i][j] += prefix[j + 1] - prefix[i];
        }
    return dp[0][N - 1];
}

// ===== minPalindromeCuts =====
// isPal[i][j] = is s[i..j] a palindrome? (ends equal and the inside is a palindrome)
// cuts[j]     = fewest cuts for the prefix s[0..j]:
//               0 if the whole prefix is a palindrome, else min over the last piece s[i..j]
//               of cuts[i-1] + 1.                                  O(n^2)
int minPalindromeCuts(const string& s) {
    int N = s.size();
    if (N == 0) return 0;
    vector<vector<char>> isPal(N, vector<char>(N, 0));
    for (int i = N - 1; i >= 0; i--)
        for (int j = i; j < N; j++)
            isPal[i][j] = s[i] == s[j] && (j - i < 2 || isPal[i + 1][j - 1]);
    vector<int> cuts(N);
    for (int j = 0; j < N; j++) {
        if (isPal[0][j]) { cuts[j] = 0; continue; }
        cuts[j] = INT_MAX;
        for (int i = 1; i <= j; i++)
            if (isPal[i][j]) cuts[j] = min(cuts[j], cuts[i - 1] + 1);
    }
    return cuts[N - 1];
}

// ===== burstBalloons =====
// Pad the array with a 1 on each side: b = [1, a..., 1].
// state:      dp[i][j] = best coins from bursting everything STRICTLY between i and j
// transition: choose k = the LAST balloon burst in (i, j). When it bursts, its neighbours
//             are exactly i and j:  dp[i][k] + dp[k][j] + b[i] * b[k] * b[j]
// base:       dp[i][i+1] = 0 (nothing in between)      answer: dp[0][n+1]   O(n^3)
ll burstBalloons(const vector<ll>& a) {
    int N = a.size();
    vector<ll> b(N + 2, 1);
    for (int i = 0; i < N; i++) b[i + 1] = a[i];
    vector<vector<ll>> dp(N + 2, vector<ll>(N + 2, 0));
    for (int len = 2; len <= N + 1; len++)
        for (int i = 0; i + len <= N + 1; i++) {
            int j = i + len;
            for (int k = i + 1; k < j; k++)
                dp[i][j] = max(dp[i][j], dp[i][k] + dp[k][j] + b[i] * b[k] * b[j]);
        }
    return dp[0][N + 1];
}
// =====

#ifdef LOCAL
int main() {
    cout << matrixChain({10, 30, 5, 60}) << "\n";     // 4500
    cout << mergePiles({4, 1, 1, 4}) << "\n";         // 18
    cout << minPalindromeCuts("aab") << "\n";         // 1
    cout << burstBalloons({3, 1, 5, 8}) << "\n";      // 167
}
#endif
