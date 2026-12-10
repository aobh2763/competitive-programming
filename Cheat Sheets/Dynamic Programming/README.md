# Dynamic Programming Cheat Sheet

Every topic has a **code file** (`code/*.cpp`, functions you paste into your solution) and a **note**
(`notes/*.md`, when to use it, how it works with pictures, how to call it, tricks, pitfalls, practice problems).

## What is dynamic programming?

Break the problem into **smaller versions of itself**, solve each small version **once**, store the
answer in an array, and build the bigger answers from the stored ones. It beats brute force when the
same small problem would otherwise be solved again and again.

## How the code files work

1. Each file is a list of **independent blocks** between `// ===== name =====` lines (or one
   `COPY FROM HERE` / `COPY UNTIL HERE` block). Copy only the block you need.
2. Plain functions and global vectors, no structs or templates. Names are prefixed by topic
   (`lcAddLine`, `digitGo`, `tdpRoot`, `dcSolve`...) so two blocks never clash.
3. A section *"your solution probably already has this (don't copy twice)"* lists shared globals:
   `const ll INF = LLONG_MAX / 4;` and, for trees, `int n; vector<vector<int>> adj;`.
4. Every function has a comment with its **state, transition, base case, order and answer**.
5. Indices are **0-based**. Each file has an example `main` inside `#ifdef LOCAL` (compile with `-DLOCAL` to run it).

## The 5-step recipe (use it every time)

![The 5 questions of every DP](notes/images/dp_recipe.png)

Two ways to write it: **bottom-up** (loops in the right order, usually faster) or **top-down**
(a recursive function + a memo table, easier when the order is awkward, as in digit DP).

## Which DP is this?

![Which kind of DP is it?](notes/images/dp_chooser.png)

| Topic | Note | Code | Typical n |
|---|---|---|---|
| 1D and grid DP | [basic_dp.md](notes/basic_dp.md) | [basic_dp.cpp](code/basic_dp.cpp) | 10^5 – 10^7, grids 1000×1000 |
| Knapsack, coins, subset sums | [knapsack.md](notes/knapsack.md) | [knapsack.cpp](code/knapsack.cpp) | n·W ≤ 10^8 |
| LCS, edit distance, LIS | [sequence_dp.md](notes/sequence_dp.md) | [sequence_dp.cpp](code/sequence_dp.cpp) | n·m ≤ 2.5·10^7, LIS 10^6 |
| Interval DP | [interval_dp.md](notes/interval_dp.md) | [interval_dp.cpp](code/interval_dp.cpp) | n ≤ 500 |
| Bitmask DP | [bitmask_dp.md](notes/bitmask_dp.md) | [bitmask_dp.cpp](code/bitmask_dp.cpp) | n ≤ 20 |
| Digit DP | [digit_dp.md](notes/digit_dp.md) | [digit_dp.cpp](code/digit_dp.cpp) | N ≤ 10^18 |
| Tree DP, rerooting | [tree_dp.md](notes/tree_dp.md) | [tree_dp.cpp](code/tree_dp.cpp) | n ≤ 2·10^5 |
| Convex hull trick (Li Chao) | [convex_hull_trick.md](notes/convex_hull_trick.md) | [convex_hull_trick.cpp](code/convex_hull_trick.cpp) | n ≤ 10^6 |
| D&C and Knuth optimizations | [dp_optimizations.md](notes/dp_optimizations.md) | [dp_optimizations.cpp](code/dp_optimizations.cpp) | n ≤ 10^4 – 10^5 |

The pictures are drawn with LaTeX (TikZ). Their sources are in `notes/images/src/`; after editing
one, run `./build.sh` there (or `./build.sh 'knap_*'` for some of them) to regenerate the PNGs.
Needs `tectonic` and `pdftocairo`.

## Learning order

1. `basic_dp` (the recipe on easy problems), then `knapsack` (the loop-direction idea).
2. `sequence_dp` and `interval_dp` (2D states).
3. `tree_dp`, `bitmask_dp`, `digit_dp` (new kinds of state).
4. `convex_hull_trick` and `dp_optimizations` (only when an O(n²) DP is too slow).

## DP, greedy or brute force?

- **Greedy** works when a local best choice is always safe. If you find a counterexample on paper, switch to DP.
- **DP** works when the best answer is built from best answers of smaller problems, and the same smaller problems come up many times.
- **Brute force over subsets** is fine for n ≤ 20; that is exactly bitmask DP when it is too slow.

## Estimating the running time

time ≈ number of states × work per state. About **10^8 simple operations per second** is a safe guess.

| States | Work per state | Total | Fine up to |
|---|---|---|---|
| `dp[n]` | O(1) | O(n) | n ≈ 10^7 |
| `dp[n]` | O(n) (try every j) | O(n²) | n ≈ 10^4 (else CHT / D&C) |
| `dp[n][m]` | O(1) | O(n·m) | n, m ≈ 5000 |
| `dp[n][W]` | O(1) | O(n·W) | n·W ≈ 10^8 |
| `dp[i][j]` interval | O(n) | O(n³) | n ≈ 400 (5000 with Knuth) |
| `dp[2^n][n]` | O(n) | O(2ⁿ·n²) | n ≈ 18 – 20 |
| digit DP | O(10) | O(digits·states·10) | states ≈ 10^5 |

## Pitfalls that apply to everything here

- **Initial values:** `INF` (not 0) for minimum tables, `-INF` or a deliberate 0 for maximum tables. Never add to `INF` without checking.
- **Loop order matters:** 0/1 knapsack goes downward, unbounded goes upward; coin combinations vs sequences differ only by which loop is outside.
- **Overflow:** counts explode. Use `long long` and take `% MOD` after every addition or multiplication.
- **Memory:** `dp[5000][5000]` of `long long` is 200 MB. Use `int`, or keep only the previous row.
- **Rebuilding the choices:** store where each state came from, or walk back through the table (see `lcs`, `knapsack01Items`).
- **Off-by-one in the state:** decide whether `dp[i]` means "the first i items" (size n+1, empty prefix = base case) or "item i" (size n), and stay consistent.
- **Check with brute force:** for any DP you are not sure about, write the slow version and compare on small random inputs.
