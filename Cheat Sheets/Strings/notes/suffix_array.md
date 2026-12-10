# Suffix Array + LCP

**Code:** [`suffix_array.cpp`](../code/suffix_array.cpp)

> **In one sentence:** sort all suffixes of the string (`sa`), and record how many letters neighbouring suffixes share (`lcp`); most "about all substrings" questions become questions about these two arrays.

---

## 1. When do I reach for it?

- *"Number of distinct substrings"*.
- *"Longest substring that appears at least twice / at least k times"*.
- *"Longest common substring of a and b"*: suffix array of `a + '#' + b`.
- Sum over all substrings of (number of occurrences)² or similar (123D): a stack over `lcp`.
- Many pattern lookups in one fixed text: binary search in `sa`.

---

## 2. The idea (in pictures)

![suffix array of banana](images/sa_banana.png)

Every substring is a **prefix of some suffix**. Sorting the suffixes puts equal prefixes next to
each other, and `lcp` tells you how long the shared part is. `suffixArray` sorts by the first 1,
2, 4, 8, … letters (each round sorts pairs of known ranks), so it's O(n log n).

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `suffixArray(s)` | `sa[k]` = start of the k-th smallest suffix | O(n log n) |
| `lcpArray(s, sa)` | `lcp[k]` = common prefix of suffixes `sa[k]` and `sa[k+1]` (size n−1) | O(n) |
| `countDistinctSubstrings(s)` | `n(n+1)/2 − Σ lcp` | O(n log n) |
| `saFind(s, sa, p)` | `{lo, hi}`: `p` occurs at `sa[lo..hi)` | O(\|p\| log n) |
| `longestRepeated(s)` | longest substring occurring twice (may overlap) | O(n log n) |

```cpp
int main() {                       // longest common substring of a and b
    string a, b; cin >> a >> b;
    string s = a + '#' + b;
    int A = a.size();
    vector<int> sa = suffixArray(s), lcp = lcpArray(s, sa);
    int best = 0;
    for (int k = 0; k + 1 < (int)sa.size(); k++)
        if ((sa[k] < A) != (sa[k + 1] < A)) best = max(best, lcp[k]);     // one from a, one from b
    cout << best << "\n";
}
```

---

## 4. Tricks

- **LCP of any two suffixes** `sa[i]` and `sa[j]` (i < j) = `min(lcp[i..j−1])`: put `lcp` in a [sparse table](../../Trees/notes/sparse_table.md).
- **Substring appearing ≥ k times:** a window of `k` consecutive suffixes; its common prefix is the min of `k − 1` lcp values (sliding-window minimum).
- **Sums over all substrings** (123D): every value of `lcp` is the height of a group of suffixes; use a monotonic stack to count how many substrings each group contributes.
- **The k-th smallest distinct substring:** walk `sa` in order; suffix `sa[k]` adds `n − sa[k] − lcp[k−1]` new substrings.

---

## 5. Pitfalls

- The string must not contain `'\0'` (used as the end marker).
- `lcp` has `n − 1` entries, not `n`.
- The separator in `a + '#' + b` must **not** appear in either string, otherwise a common prefix can run across it.
- O(n log n) with n = 10⁶ is ~0.5 s; fine for a single string, careful with many test cases.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [271D Good Substrings](https://codeforces.com/problemset/problem/271/D) | 1800 | distinct substrings with a filter, via `sa` + `lcp` |
| [123D String](https://codeforces.com/problemset/problem/123/D) | 2300 | stack over `lcp`, occurrences per substring |
| [873F Forbidden Indices](https://codeforces.com/problemset/problem/873/F) | 2400 | max (length × count) over `lcp` groups |
