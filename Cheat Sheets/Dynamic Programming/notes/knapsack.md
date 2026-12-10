# Knapsack & Coin Change

**Code:** [`knapsack.cpp`](../code/knapsack.cpp)

> **In one sentence:** `dp[c]` = the best you can do with total weight (or sum) `c`; each item updates the whole array once, and the **direction** of that update decides whether the item may be reused.

---

## 1. When do I reach for it?

- *"n items with weight w and value v, bag of capacity W: maximise the value."* (each item once → **0/1**)
- *"... each item can be bought any number of times."* (→ **unbounded**)
- *"Fewest coins to pay exactly S"*, *"number of ways to pay S"*.
- *"Can we split the array into two parts with equal sum?"*, *"which sums are reachable?"* (→ **subset sums**)

The sign: you pick a **subset** of items, and the only thing that matters about the chosen set
so far is **one small number** (total weight, total sum ≤ ~10^5).
If the capacity is huge (10^9) but values are small, swap the roles: `dp[value]` = min weight.

---

## 2. The idea (in pictures)

Add items one at a time. Row `i` of the table = best values using only the first `i` items.
For each capacity, either **skip** the new item (copy the value above) or **take** it
(value above, `w` columns to the left, plus `v`).

![0/1 knapsack table](images/knap_table.png)

Every row only reads the previous row, so the code keeps a **single array** and overwrites it.
Then the loop direction matters:

![downward vs upward capacity loop](images/knap_direction.png)

- **Downward** (`c = W .. w`): `dp[c - w]` has not been touched yet in this round, so it means "without this item": each item at most once.
- **Upward** (`c = w .. W`): `dp[c - w]` may already contain this item, so it can be taken again: unlimited copies.

**Counting ways** has the same trap with the *other* loop:

- coins in the **outer** loop → each multiset counted once (`1+2` and `2+1` are the same): `countCombinations`
- amount in the **outer** loop → orders counted separately (`1+2` ≠ `2+1`): `countSequences`

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `knapsack01(w, v, W)` | best value, each item at most once | O(n·W) |
| `knapsack01Items(w, v, W)` | `{best, indices of the chosen items}` | O(n·W) time and memory |
| `knapsackUnbounded(w, v, W)` | each item any number of times | O(n·W) |
| `knapsackBounded(w, v, cnt, W)` | item `i` at most `cnt[i]` times | O(n·log(cnt)·W) |
| `minCoins(coins, S)` | fewest coins summing to exactly `S`, `-1` if impossible | O(S·k) |
| `countCombinations(coins, S, mod)` | number of multisets of coins summing to `S` | O(S·k) |
| `countSequences(coins, S, mod)` | number of ordered sequences summing to `S` | O(S·k) |
| `subsetSums(a)` | `bitset`, bit `s` is 1 if some subset sums to `s` | O(n·MAXSUM/64) |

`w` is `vector<int>`, `v` is `vector<ll>`. `knapsack*` find the best value with total weight **≤** `W`.

```cpp
int main() {
    int n, W; cin >> n >> W;
    vector<int> w(n); vector<ll> v(n);
    for (int i = 0; i < n; i++) cin >> w[i] >> v[i];
    auto [best, items] = knapsack01Items(w, v, W);
    cout << best << "\n";
    for (int i : items) cout << i + 1 << " ";        // 1-based for output
}
```

Equal-sum partition with `subsetSums`:

```cpp
auto bs = subsetSums(a);
ll total = accumulate(a.begin(), a.end(), 0LL);
bool canSplit = total % 2 == 0 && bs[total / 2];
```

---

## 4. Tricks

- **Exactly W instead of at most W:** start with `dp[0] = 0` and every other `dp[c] = -INF`, and skip `-INF` cells.
- **Big W, small values:** `dp[val]` = minimum weight to reach value `val`; the answer is the largest `val` with `dp[val] ≤ W`.
- **Two constraints** (weight and volume): `dp[a][b]`, both loops downward.
- **Groups** ("pick at most one item per group"): for each group, loop capacity downward *outside* and the group's items *inside*.
- **Bounded counts:** splitting `cnt` into pieces 1, 2, 4, ..., rest turns it into ~log(cnt) 0/1 items (done inside `knapsackBounded`).
- **Bitset speed:** `bs |= bs << x` checks reachability ~64× faster than a `bool` array.

---

## 5. Pitfalls

- **Wrong loop direction** = silently solving the other problem (0/1 vs unbounded). Check with one item.
- **`dp` size `W + 1`**, and `W` must be small enough (n·W ≤ ~10^8).
- **"Impossible" values:** `minCoins` uses `INF`; never do `INF + 1` without checking.
- **`MAXSUM`** in `subsetSums` is a compile-time constant: set it above the total sum.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1673C Palindrome Basis](https://codeforces.com/problemset/problem/1673/C) | 1500 | `countCombinations` with palindromes as coins |
| [543A Writing Code](https://codeforces.com/problemset/problem/543/A) | 1800 | unbounded knapsack with 2 dimensions |
| [1974E Money Buys Happiness](https://codeforces.com/problemset/problem/1974/E) | 1800 | big costs, small values: `dp[value]` = min cost |
| [687C The Values You Can Make](https://codeforces.com/problemset/problem/687/C) | 1900 | subset sums with a second sum inside |
| [19B Checkout Assistant](https://codeforces.com/problemset/problem/19/B) | 1900 | 0/1 knapsack, "reach at least n" |
| [366C Dima and Salad](https://codeforces.com/problemset/problem/366/C) | 1900 | knapsack with a shifted (negative) index |
