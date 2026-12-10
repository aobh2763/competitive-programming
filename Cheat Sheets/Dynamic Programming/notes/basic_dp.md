# Basic DP (1D and grids)

**Code:** [`basic_dp.cpp`](../code/basic_dp.cpp)

> **In one sentence:** store the answer for every smaller position in an array, so each new position is computed from a few already-known ones instead of trying every possibility again.

---

## 1. When do I reach for it?

The problem says something like:

- *"How many ways to reach step / cell / sum n?"* (usually "print it modulo 10^9+7")
- *"Choose some elements, but no two neighbours / no two of the same kind in a row; maximise the sum."*
- *"Walk from the top-left to the bottom-right moving only right or down; cheapest path / number of paths."*
- *"Biggest square / rectangle made only of 1s."*

The sign: the answer for position `i` only depends on the answers for **a few earlier positions**
(`i-1`, `i-2`, the cell above, the cell to the left...). Trying every choice would be exponential,
but there are only `n` (or `R × C`) different positions.

---

## 2. The idea (in pictures)

Every DP in these notes is written by answering the same 5 questions:

![The 5 questions of every DP](images/dp_recipe.png)

**1D:** to stand on step 4 you must have come from step 3 or from step 2, so the number of ways is the sum of those two.

![climbStairs table](images/basic_stairs.png)

**Grid:** to reach a cell you came from above or from the left. Pick the cheaper one.
To recover the path, start at the corner and keep walking back to the smaller neighbour.

![minPathSum table](images/basic_grid.png)

**Squares:** `dp[i][j]` = side of the biggest all-1 square whose **bottom-right corner** is `(i, j)`.
A square of side `s` ends here only if squares of side `s-1` end above, to the left and diagonally.

![largestSquare table](images/basic_square.png)

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `climbStairs(n, k, mod)` | ways to climb `n` stairs with jumps of 1..k | O(n·k) |
| `maxSumNoAdjacent(a)` | max sum of chosen elements, no two neighbours chosen | O(n) |
| `minPathSum(g)` | cheapest right/down path, `g` is `vector<vector<ll>>` | O(R·C) |
| `countPaths(g, mod)` | number of right/down paths avoiding `'#'`, `g` is `vector<string>` | O(R·C) |
| `largestSquare(g)` | side of the biggest all-`'1'` square, `g` is `vector<string>` | O(R·C) |

Each function is an independent block: copy only the one you need.

```cpp
int main() {
    int R, C; cin >> R >> C;
    vector<string> g(R);
    for (auto& row : g) cin >> row;
    cout << countPaths(g, 1000000007) << "\n";
}
```

Most real problems are **not** one of these exactly. Copy the closest one and change the
transition line: that is the whole point of writing the 5 answers above each function.

---

## 4. Tricks

- **"take / skip" states.** When a choice depends on what you did at the previous element, keep one
  variable per possible "previous situation" (`maxSumNoAdjacent` keeps `take` and `skip`).
  With 3 situations (e.g. "last was row 0 / row 1 / nothing"), keep 3 variables.
- **Value-indexed DP.** If the values are small (≤ 10^5), index the dp by the **value** instead of the position:
  `dp[x]` = best using numbers up to `x` (classic: Boredom, 455A).
- **Only the last row is needed.** A grid DP that only looks up and left can keep one row: `dp[j]` (old value = above) and `dp[j-1]` (new value = left).
- **"At least / at most" counts.** Count "at most `k`" with a DP, then "exactly `k`" = at most `k` minus at most `k-1`.

---

## 5. Pitfalls

- **Forgot the base case** → everything stays 0. `dp[0] = 1` for "number of ways", `0` for "cost".
- **Modulo:** take `% mod` after *every* addition, and use `ll`.
- **Unreachable cells:** use a big `INF` and skip it, never add to `INT_MAX` / `LLONG_MAX` (overflow).
- **Order:** every cell you read must be computed already. If you read `dp[i+1]`, loop `i` downward.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [189A Cut Ribbon](https://codeforces.com/problemset/problem/189/A) | 1300 | `dp[len]` = max pieces, "impossible" states |
| [1195C Basketball Exercise](https://codeforces.com/problemset/problem/1195/C) | 1400 | take/skip with 2 rows (like `maxSumNoAdjacent`) |
| [455A Boredom](https://codeforces.com/problemset/problem/455/A) | 1500 | value-indexed DP, then house robber |
| [1272D Remove One Element](https://codeforces.com/problemset/problem/1272/D) | 1500 | longest run ending at i / starting at i |
| [474D Flowers](https://codeforces.com/problemset/problem/474/D) | 1700 | `climbStairs` with steps 1 and k + prefix sums |
| [467C George and Job](https://codeforces.com/problemset/problem/467/C) | 1700 | `dp[i][j]` = best with j segments in the first i |
