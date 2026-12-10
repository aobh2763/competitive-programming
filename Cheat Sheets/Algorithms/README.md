# Algorithm Techniques Cheat Sheet

General problem-solving patterns that aren't tied to one data structure. Recognising which one
fits ("this is a sliding window", "this is greedy by end time") is a big part of getting faster.

## How the code files work

1. Each file is either one `COPY FROM HERE` / `COPY UNTIL HERE` block, or several **independent blocks**
   between `// ===== name =====` lines. Copy only what you need.
2. Plain functions and global vectors, camelCase names. Arrays are `vector<ll>`, intervals `vector<pair<ll, ll>>` (closed `[start, end]`).
3. Several files start with **the pattern** in a comment (two pointers, backtracking, sweep line):
   most problems need your own version of that loop, not the ready-made function.
4. Each file has an example `main` inside `#ifdef LOCAL` (compile with `-DLOCAL`), most with a brute-force check.

## Which technique do I need?

![Which technique?](notes/images/algo_chooser.png)

| Topic | Note | Code | Time |
|---|---|---|---|
| Two pointers, sliding window | [two_pointers.md](notes/two_pointers.md) | [two_pointers.cpp](code/two_pointers.cpp) | O(n) |
| Greedy (intervals, Huffman, deadlines, comparators) | [greedy.md](notes/greedy.md) | [greedy.cpp](code/greedy.cpp) | O(n log n) |
| Sorting, k-th smallest, counting/radix sort | [sorting_selection.md](notes/sorting_selection.md) | [sorting_selection.cpp](code/sorting_selection.cpp) | O(n log n) / O(n) |
| Backtracking: subsets, permutations, n-queens, Sudoku | [backtracking.md](notes/backtracking.md) | [backtracking.cpp](code/backtracking.cpp) | exponential |
| Meet in the middle | [meet_in_the_middle.md](notes/meet_in_the_middle.md) | [meet_in_the_middle.cpp](code/meet_in_the_middle.cpp) | O(2^(n/2) · n) |
| Sqrt decomposition, Mo's algorithm | [sqrt_decomposition.md](notes/sqrt_decomposition.md) | [sqrt_decomposition.cpp](code/sqrt_decomposition.cpp) | O(√n) per op |
| Sweep line over intervals | [sweep_line.md](notes/sweep_line.md) | [sweep_line.cpp](code/sweep_line.cpp) | O(n log n) |

Related: binary search on the answer is in [Utilities](../Utilities/notes/binary_search.md), prefix sums and monotonic stacks in [array_utils](../Utilities/notes/array_utils.md).

The pictures are drawn with LaTeX (TikZ). Their sources are in `notes/images/src/`; after editing
one, run `./build.sh` there (or `./build.sh 'tp_*'`) to regenerate the PNGs. Needs `tectonic` and `pdftocairo`.

## Learning order

1. `two_pointers` and `greedy` — they show up constantly from 800 to 2000.
2. `sorting_selection` (comparators) and `backtracking` (also your brute force for stress tests).
3. `sweep_line`, `meet_in_the_middle`, `sqrt_decomposition` when a problem needs them.

## Greedy or DP?

| Sign | Lean towards |
|---|---|
| A sort order makes the choice obvious, and you can argue an exchange | greedy |
| Choices interact: taking one changes what's best later in non-obvious ways | DP |
| Small counterexample breaks your greedy | DP (or a different greedy) |
| n ≤ 5000 and states are clear | DP is safe; greedy only if proven |

When unsure: write both on small inputs and [stress test](../Utilities/notes/stress.md) them.

## Pitfalls that apply to everything here

- **Comparators must be strict** (`<`, never `<=`).
- **Closed vs half-open intervals** change tie-breaking: decide once, write it down.
- **Overflow:** sums of windows and subsets need `ll`.
- **Greedy without proof** is the most common source of WA: test it against a brute force.
