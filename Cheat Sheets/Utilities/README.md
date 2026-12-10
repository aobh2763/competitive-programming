# Utilities Cheat Sheet

Everyday tools that are not one algorithm: a starting template, binary search, array tricks, bit
tricks, ordered sets, fast I/O, random generators and an automatic bug finder (stress testing).
Start with [template](notes/template.md), [binary_search](notes/binary_search.md) and
[array_utils](notes/array_utils.md).

## How the code files work

1. Each file is either one `COPY FROM HERE` / `COPY UNTIL HERE` block, or several **independent blocks**
   between `// ===== name =====` lines. Copy only what you need.
2. Plain functions, camelCase names. Arrays are `vector<ll>`.
3. Each file has an example `main` inside `#ifdef LOCAL` (compile with `-DLOCAL` to run it).

## Which tool do I need?

![Which utility?](notes/images/utils_chooser.png)

| Topic | Note | Code |
|---|---|---|
| Contest template, `dbg` printer | [template.md](notes/template.md) | [template.cpp](code/template.cpp) |
| Binary search on the answer, ternary search | [binary_search.md](notes/binary_search.md) | [binary_search.cpp](code/binary_search.cpp) |
| Prefix sums, difference arrays, monotonic stack, window max, LIS, inversions | [array_utils.md](notes/array_utils.md) | [array_utils.cpp](code/array_utils.cpp) |
| Bitmasks, SOS DP, XOR basis | [bit_tricks.md](notes/bit_tricks.md) | [bit_tricks.cpp](code/bit_tricks.cpp) |
| Ordered set (k-th smallest, rank) | [pbds.md](notes/pbds.md) | [pbds.cpp](code/pbds.cpp) |
| Split, trim, bases, run-length | [string_utils.md](notes/string_utils.md) | [string_utils.cpp](code/string_utils.cpp) |
| Fast input/output | [fast_io.md](notes/fast_io.md) | [fast_io.cpp](code/fast_io.cpp) |
| Random tests, safe hash map | [random_utils.md](notes/random_utils.md) | [random_utils.cpp](code/random_utils.cpp) |
| Stress testing | [stress.md](notes/stress.md) | [stress.sh](code/stress.sh), [gen](code/gen.cpp), [sol](code/sol.cpp), [brute](code/brute.cpp) |
| Compiling and debugging | [workflow.md](notes/workflow.md) | — |

The pictures are drawn with LaTeX (TikZ). Their sources are in `notes/images/src/`; after editing
one, run `./build.sh` there (or `./build.sh 'bs_*'`) to regenerate the PNGs. Needs `tectonic` and `pdftocairo`.

## How much fits in the time limit?

About 10⁸ simple operations per second.

| n up to | Allowed complexity |
|---|---|
| 10–12 | O(n!), O(n · n!) |
| 20–25 | O(2ⁿ · n) |
| 100–500 | O(n³) |
| 5000 | O(n²) |
| 2·10⁵ – 10⁶ | O(n log n), O(n) |
| 10⁹ – 10¹⁸ | O(log n), O(√n) for n ≤ 10¹² |

## Contest-day checklist

1. **Read the constraints first** and pick the complexity from the table above.
2. **Use `long long`** whenever a sum or product can pass ~2·10⁹.
3. **Reset everything between test cases** (vectors, adjacency lists, global counters).
4. **Check indexing:** 0-based vs 1-based, inclusive vs half-open ranges.
5. **Test the samples**, then the smallest and largest cases (n = 1, all equal, sorted, maximum values).
6. **Print with `'\n'`, not `endl`**.

## Bugs that cost the most time

| Symptom | Usual cause |
|---|---|
| Wrong only on big input | overflow (`int` instead of `long long`, `1 << 40`) |
| Wrong on the 2nd test case | something not reset between tests |
| Random crash / garbage | index out of bounds, uninitialised variable |
| TLE with a correct idea | `endl`, no `sync_with_stdio(false)`, O(n) work inside a loop, resetting a max-size array per test |
| Different answers locally and on the judge | undefined behaviour (see [workflow](notes/workflow.md)) |
| `a % m` is negative | C++ keeps the sign: `((a % m) + m) % m` |
| Precision errors | comparing doubles with `==`; use integers or an epsilon |
