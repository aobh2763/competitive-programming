# Backtracking (complete search)

**Code:** [`backtracking.cpp`](../code/backtracking.cpp)

> **In one sentence:** build the answer one choice at a time, recurse, then undo the choice and try the next one; stop early (prune) as soon as a partial answer can't work.

---

## 1. When do I reach for it?

- `n` is tiny (≤ 10 for permutations, ≤ 20 for subsets) and you need **every** arrangement, or the count of valid ones.
- Generating candidates: all numbers made of digits 0/1 (9C), all lucky numbers, all splits of a string.
- Puzzles: n-queens, Sudoku, placing pieces.
- Checking a greedy or DP on small inputs (the brute force for a [stress test](../../Utilities/notes/stress.md)).

---

## 2. The idea (in pictures)

![backtracking tree](images/bt_tree.png)

The calls form a tree: every node is a partial answer, every leaf a complete one. The running
time is the number of nodes visited, so **pruning** (not entering hopeless branches) is the
whole game.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `allSubsets(a)` | every subset (bitmask loop) | O(2ⁿ · n) |
| `allCombinations(n, k)` | every k-subset of `0..n−1`, lexicographic | O(C(n, k) · k) |
| `allPermutations(a)` | every distinct ordering (`next_permutation`) | O(n! · n) |
| `countQueens(n)` | number of n-queens placements | ~n! with pruning |
| `solveSudoku(g)` | fills `g` (9 strings, `.` = empty) | fast in practice |

When the choices are just "take it or not", a bitmask loop is the simplest complete search:

```cpp
int main() {                               // 550B: subsets of >= 2 problems with total in [l, r]
    int n; ll l, r, x; cin >> n >> l >> r >> x;   // and hardest - easiest >= x
    vector<ll> c(n);
    for (ll& v : c) cin >> v;
    int ways = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        ll sum = 0, mn = LLONG_MAX, mx = LLONG_MIN; int k = 0;
        for (int i = 0; i < n; i++) if (mask >> i & 1) { sum += c[i]; mn = min(mn, c[i]); mx = max(mx, c[i]); k++; }
        if (k >= 2 && l <= sum && sum <= r && mx - mn >= x) ways++;
    }
    cout << ways << "\n";
}
```

---

## 4. Tricks

- **Generate numbers by digits** (9C): recurse `go(x)` → `go(10x)`, `go(10x + 1)` while `x ≤ n`.
- **Prune with a bound:** if the current sum already exceeds the target (and values are positive), return.
- **Order choices well:** try the most constrained position first (Sudoku picks the cell with fewest options).
- **Avoid duplicate permutations:** sort and use `next_permutation`, or skip equal values at the same level.
- **Too slow?** Count the leaves: `20!` is hopeless, `2²⁰` is fine, `2⁴⁰` → [meet in the middle](meet_in_the_middle.md).

---

## 5. Pitfalls

- Forgetting to **undo** (`pop_back`, unmark `used[i]`) after the recursive call.
- Collecting all results in a vector when only the count is needed: memory blows up.
- Recursive lambdas need the `auto& self` trick (as in the code) or `function<void(int)>`.
- Deep recursion is fine here (depth ≤ n ≤ 20).

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [9C Hexadecimal's Numbers](https://codeforces.com/problemset/problem/9/C) | 1200 | generate numbers digit by digit |
| [1191B Tokitsukaze and Mahjong](https://codeforces.com/problemset/problem/1191/B) | 1200 | try every target meld |
| [550B Preparing Olympiad](https://codeforces.com/problemset/problem/550/B) | 1400 | all subsets with conditions |
