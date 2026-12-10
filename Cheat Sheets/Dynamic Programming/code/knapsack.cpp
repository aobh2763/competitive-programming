// =====================================================================
//  KNAPSACK & COIN CHANGE
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//  w = weights, v = values, W = bag capacity.
//
//  HOW TO USE
//    knapsack01(w, v, W);             // each item at most once: best value
//    knapsack01Items(w, v, W);        //   ...and WHICH items: {best, indices}
//    knapsackUnbounded(w, v, W);      // each item any number of times
//    knapsackBounded(w, v, cnt, W);   // item i at most cnt[i] times
//    minCoins(coins, amount);         // fewest coins (-1 if impossible)
//    countCombinations(coins, amount, mod);  // ways, 1+2 == 2+1
//    countSequences(coins, amount, mod);     // ways, 1+2 != 2+1
//    subsetSums(a);                   // bitset: bit s is 1 if some subset sums to s
//
//  THE key idea: the direction of the capacity loop.
//    DOWNWARD (W .. w[i])  -> each item used at most once
//    UPWARD   (w[i] .. W)  -> each item can be reused
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// --- your solution probably already has this (don't copy twice) ---
const ll INF = LLONG_MAX / 4;

// ===== knapsack01 =====
// state:      dp[c] = best value with total weight <= c, using the items seen so far
// transition: dp[c] = max(dp[c], dp[c - w[i]] + v[i])     (skip item i, or take it)
// order:      items one by one; capacity DOWNWARD so dp[c - w[i]] is still "without item i"
// answer:     dp[W]                                        O(n * W) time, O(W) memory
ll knapsack01(const vector<int>& w, const vector<ll>& v, int W) {
    vector<ll> dp(W + 1, 0);
    for (int i = 0; i < (int)w.size(); i++)
        for (int c = W; c >= w[i]; c--)
            dp[c] = max(dp[c], dp[c - w[i]] + v[i]);
    return dp[W];
}

// ===== knapsack01Items =====
// Same as knapsack01, but also remembers took[i][c] = "item i improved capacity c",
// then walks back from (last item, W) to list the chosen items.   O(n * W) time AND memory
pair<ll, vector<int>> knapsack01Items(const vector<int>& w, const vector<ll>& v, int W) {
    int N = w.size();
    vector<ll> dp(W + 1, 0);
    vector<vector<char>> took(N, vector<char>(W + 1, 0));
    for (int i = 0; i < N; i++)
        for (int c = W; c >= w[i]; c--)
            if (dp[c - w[i]] + v[i] > dp[c]) {
                dp[c] = dp[c - w[i]] + v[i];
                took[i][c] = 1;
            }
    vector<int> items;
    for (int i = N - 1, c = W; i >= 0; i--)
        if (took[i][c]) { items.push_back(i); c -= w[i]; }
    reverse(items.begin(), items.end());
    return {dp[W], items};
}

// ===== knapsackUnbounded =====
// Same as knapsack01 but capacity goes UPWARD: dp[c - w[i]] may already contain item i,
// so item i can be taken again.                              O(n * W)
ll knapsackUnbounded(const vector<int>& w, const vector<ll>& v, int W) {
    vector<ll> dp(W + 1, 0);
    for (int i = 0; i < (int)w.size(); i++)
        for (int c = w[i]; c <= W; c++)
            dp[c] = max(dp[c], dp[c - w[i]] + v[i]);
    return dp[W];
}

// ===== knapsackBounded =====
// Item i may be used up to cnt[i] times. Split the count into pieces 1, 2, 4, ..., rest
// (every amount 0..cnt[i] is a sum of some pieces), then run 0/1 knapsack on the pieces.
// O(n * log(cnt) * W)
ll knapsackBounded(const vector<int>& w, const vector<ll>& v, const vector<int>& cnt, int W) {
    vector<ll> dp(W + 1, 0);
    for (int i = 0; i < (int)w.size(); i++) {
        int left = cnt[i];
        for (int piece = 1; left > 0; piece *= 2) {
            int k = min(piece, left);              // this piece = k copies of item i
            left -= k;
            ll pw = (ll)w[i] * k, pv = v[i] * k;
            for (ll c = W; c >= pw; c--)           // 0/1 knapsack on the piece
                dp[c] = max(dp[c], dp[c - pw] + pv);
        }
    }
    return dp[W];
}

// ===== minCoins =====
// state:      dp[s] = fewest coins that sum exactly to s
// transition: dp[s] = min over coins c of dp[s - c] + 1
// base:       dp[0] = 0, everything else INF ("impossible")      answer: dp[amount]
ll minCoins(const vector<int>& coins, int amount) {
    vector<ll> dp(amount + 1, INF);
    dp[0] = 0;
    for (int s = 1; s <= amount; s++)
        for (int c : coins)
            if (c <= s && dp[s - c] < INF) dp[s] = min(dp[s], dp[s - c] + 1);
    return dp[amount] >= INF ? -1 : dp[amount];
}

// ===== countCombinations =====
// Number of multisets of coins summing to amount (1+2 and 2+1 are the SAME).
// Coins in the OUTER loop: coins are added in a fixed order, so each multiset appears once.
ll countCombinations(const vector<int>& coins, int amount, ll mod) {
    vector<ll> dp(amount + 1, 0);
    dp[0] = 1;
    for (int c : coins)
        for (int s = c; s <= amount; s++)
            dp[s] = (dp[s] + dp[s - c]) % mod;
    return dp[amount];
}

// ===== countSequences =====
// Number of ORDERED sequences of coins summing to amount (1+2 and 2+1 are DIFFERENT).
// Amount in the OUTER loop: dp[s] = sum over the LAST coin c of dp[s - c].
ll countSequences(const vector<int>& coins, int amount, ll mod) {
    vector<ll> dp(amount + 1, 0);
    dp[0] = 1;
    for (int s = 1; s <= amount; s++)
        for (int c : coins)
            if (c <= s) dp[s] = (dp[s] + dp[s - c]) % mod;
    return dp[amount];
}

// ===== subsetSums =====
// Which sums can a subset of a reach (each element at most once)? Bit s of the result is 1
// if some subset sums to s. "bs | (bs << x)" = every old sum, plus every old sum + x.
// MAXSUM must be larger than the total sum.               O(n * MAXSUM / 64)
const int MAXSUM = 100001;
bitset<MAXSUM> subsetSums(const vector<int>& a) {
    bitset<MAXSUM> bs;
    bs[0] = 1;                       // the empty subset
    for (int x : a) bs |= bs << x;
    return bs;
}
// =====

#ifdef LOCAL
int main() {
    vector<int> w = {1, 3, 4, 5};
    vector<ll> v = {1, 4, 5, 7};
    cout << knapsack01(w, v, 7) << "\n";                                   // 9 (weights 3 + 4)
    auto [best, items] = knapsack01Items(w, v, 7);
    cout << best << ":"; for (int i : items) cout << " " << i; cout << "\n";   // 9: 1 2
    cout << knapsackUnbounded(w, v, 7) << "\n";                            // 9
    cout << knapsackBounded({2}, {3}, {2}, 7) << "\n";                     // 6 (only 2 copies)
    cout << minCoins({1, 5, 6, 9}, 11) << "\n";                            // 2 (5 + 6)
    cout << countCombinations({1, 2, 5}, 5, 1'000'000'007) << " "
         << countSequences({1, 2}, 4, 1'000'000'007) << "\n";              // 4 5
    auto bs = subsetSums({3, 5, 7});
    cout << bs[8] << bs[9] << bs[15] << "\n";                              // 101
}
#endif
