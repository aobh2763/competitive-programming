// =====================================================================
//  DP OPTIMIZATIONS — make a correct-but-slow "best split point" DP faster
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  1. DIVIDE & CONQUER  — "cut 0..n into exactly k groups"
//        dp[g][i] = min over p < i of dp[g-1][p] + dcCost(p, i)
//        O(k * n^2)  ->  O(k * n log n)
//        HOW TO USE: write dcCost(p, i) = cost of ONE group made of items p+1 .. i
//                    (items are numbered 1..n), then call dcOptimization(n, k).
//
//  2. KNUTH  — interval DP "merge [i, j] from [i, m] and [m+1, j]"
//        dp[i][j] = min over i <= m < j of dp[i][m] + dp[m+1][j] + knuthCost(i, j)
//        O(n^3)  ->  O(n^2)
//        HOW TO USE: write knuthCost(i, j) = extra price of the final merge of [i, j]
//                    (items 0..n-1), then call knuthOptimization(n).
//
//  Both are only correct when the best split point moves in ONE direction (see the note).
//  ALWAYS compare with the slow DP on small random inputs before submitting.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// --- your solution probably already has this (don't copy twice) ---
const ll INF = LLONG_MAX / 4;

// (Data used by the example costs below.)
vector<ll> pre;   // prefix sums: pre[i] = a[0] + ... + a[i-1]

// ===== dcOptimization =====
// Example cost: a group's cost is (sum of the group)^2.            <-- EDIT
ll dcCost(int p, int i) { ll s = pre[i] - pre[p]; return s * s; }

vector<ll> dcPrev, dcCur;   // dp of the previous layer / the layer being built

// Fill dcCur[l..r], knowing the best split for all of them lies in [optL, optR].
void dcSolve(int l, int r, int optL, int optR) {
    if (l > r) return;
    int mid = (l + r) / 2;
    ll best = INF; int bestP = optL;
    for (int p = optL; p <= min(mid - 1, optR); p++) {
        if (dcPrev[p] >= INF) continue;
        ll val = dcPrev[p] + dcCost(p, mid);
        if (val < best) { best = val; bestP = p; }
    }
    dcCur[mid] = best;
    dcSolve(l, mid - 1, optL, bestP);     // left half: best split is <= bestP
    dcSolve(mid + 1, r, bestP, optR);     // right half: best split is >= bestP
}

// Minimum total cost of cutting items 1..n into exactly k non-empty groups.
ll dcOptimization(int N, int k) {
    dcPrev.assign(N + 1, INF);
    dcCur.assign(N + 1, INF);
    for (int i = 1; i <= N; i++) dcPrev[i] = dcCost(0, i);    // 1 group: everything
    for (int g = 2; g <= k; g++) {
        fill(dcCur.begin(), dcCur.end(), INF);
        dcSolve(g, N, g - 1, N - 1);      // g groups need at least g items
        swap(dcPrev, dcCur);
    }
    return dcPrev[N];
}

// ===== knuthOptimization =====
// Example cost: merging [i, j] costs the sum of the segment (the "merge piles" problem). <-- EDIT
ll knuthCost(int i, int j) { return pre[j + 1] - pre[i]; }

// opt[i][j] = the best split for [i, j]. Knuth: opt[i][j-1] <= opt[i][j] <= opt[i+1][j],
// so only that small window of m is tried.
ll knuthOptimization(int N) {
    if (N <= 1) return 0;
    vector<vector<ll>> dp(N, vector<ll>(N, 0));
    vector<vector<int>> opt(N, vector<int>(N, 0));
    for (int i = 0; i < N; i++) opt[i][i] = i;
    for (int len = 2; len <= N; len++)
        for (int i = 0; i + len - 1 < N; i++) {
            int j = i + len - 1;
            dp[i][j] = INF;
            for (int m = opt[i][j - 1]; m <= min(j - 1, opt[i + 1][j]); m++) {
                ll val = dp[i][m] + dp[m + 1][j] + knuthCost(i, j);
                if (val < dp[i][j]) { dp[i][j] = val; opt[i][j] = m; }
            }
        }
    return dp[0][N - 1];
}
// =====

#ifdef LOCAL
int main() {
    vector<ll> a = {3, 1, 4, 1, 5, 9, 2, 6};
    int cnt = a.size();
    pre.assign(cnt + 1, 0);
    for (int i = 0; i < cnt; i++) pre[i + 1] = pre[i] + a[i];

    cout << dcOptimization(cnt, 3) << "\n";   // 341: 3 groups, minimise sum of (group sum)^2
    cout << knuthOptimization(cnt) << "\n";   // 88: merge adjacent piles

    // Brute-force check of the D&C answer
    vector<vector<ll>> slow(4, vector<ll>(cnt + 1, INF));
    slow[0][0] = 0;
    for (int g = 1; g <= 3; g++)
        for (int i = 1; i <= cnt; i++)
            for (int p = 0; p < i; p++)
                if (slow[g - 1][p] < INF) slow[g][i] = min(slow[g][i], slow[g - 1][p] + dcCost(p, i));
    cout << (slow[3][cnt] == dcOptimization(cnt, 3) ? "brute OK" : "brute MISMATCH") << "\n";
}
#endif
