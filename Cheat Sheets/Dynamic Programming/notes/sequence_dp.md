# Sequence DP (LCS, edit distance, LIS)

**Code:** [`sequence_dp.cpp`](../code/sequence_dp.cpp)

> **In one sentence:** for two strings, `dp[i][j]` = the answer for the first `i` letters of `a` and the first `j` letters of `b`; each cell looks only at its three neighbours up, left and diagonal.

---

## 1. When do I reach for it?

- *"Longest common subsequence"*, *"fewest operations to turn a into b"* (insert / delete / replace).
- *"Longest palindromic subsequence"* of one string.
- *"Longest common substring"* (contiguous).
- *"Longest increasing subsequence"*, *"fewest elements to delete so the array becomes sorted"* (= n − LIS).

Words to keep apart:

- **subsequence** = keep some elements in order, gaps allowed (`ace` in `abcde`)
- **substring / subarray** = one contiguous piece (`bcd` in `abcde`)

---

## 2. The idea (in pictures)

**LCS.** Fill the table row by row. Equal letters → the diagonal plus 1; otherwise the better of
dropping the last letter of `a` (up) or of `b` (left). To get the string itself, walk back from the
corner: every diagonal step on equal letters is one letter of the answer.

![LCS table and walk-back](images/seq_lcs.png)

**Edit distance.** Same table, three arrows into each cell, take the cheapest:

![edit distance transitions](images/seq_edit.png)

**LIS in O(n log n).** Keep `tails[k]` = the smallest possible last element of an increasing run of
length `k+1`. `tails` is always sorted, so a binary search finds where each new element goes:

![LIS tails evolution](images/seq_lis.png)

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `lcs(a, b)` | one longest common subsequence (the **string**; `.size()` = length) | O(n·m) |
| `editDistance(a, b)` | fewest insert / delete / replace to turn `a` into `b` | O(n·m), O(m) memory |
| `longestPalSubseq(s)` | length of the longest palindromic subsequence | O(n²) |
| `longestCommonSubstring(a, b)` | length of the longest common contiguous piece | O(n·m), O(m) memory |
| `lisIndices(a)` | indices of one longest **strictly** increasing subsequence | O(n log n) |

```cpp
int main() {
    int n; cin >> n;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    vector<int> idx = lisIndices(a);
    cout << idx.size() << "\n";                       // LIS length
    for (int i : idx) cout << a[i] << " ";            // the subsequence itself
}
```

---

## 4. Tricks

- **Non-decreasing LIS** (equal elements allowed): in `lisIndices` change `a[tails[mid]] < a[i]` to `<=`.
- **Longest decreasing:** run LIS on `-a[i]`.
- **2D "nested boxes / envelopes":** sort by the first coordinate increasing and, for ties, the second **decreasing**, then LIS on the second coordinate.
- **Longest palindromic subsequence** = `lcs(s, reversed s)`.
- **Fewest insertions to make a palindrome** = `n − longestPalSubseq(s)`.
- **Count distinct subsequences / matches:** same table, but add instead of max.
- **Memory:** `lcs` needs the full table to rebuild the string. If you only need the length, keep two rows like `editDistance`.

---

## 5. Pitfalls

- **Off by one:** `dp[i][j]` is about the **prefixes** of length `i` and `j`, so the letters are `a[i-1]` and `b[j-1]`.
- **Substring vs subsequence:** the substring DP resets to 0 on a mismatch; the subsequence DP takes a max.
- **n·m too big:** 5000 × 5000 ints is 100 MB. Keep two rows when you can.
- **`tails` is not the LIS.** It has the right length, but use `lisIndices` to get a real subsequence.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [340D Bubble Sort Graph](https://codeforces.com/problemset/problem/340/D) | 1500 | spotting that the answer is the LIS |
| [977F Consecutive Subsequence](https://codeforces.com/problemset/problem/977/F) | 1700 | LIS-like DP on values with a map, rebuild the answer |
| [1446B Catching Cheaters](https://codeforces.com/problemset/problem/1446/B) | 1800 | LCS table with a score, reset like the substring DP |
| [1183H Subsequences (hard version)](https://codeforces.com/problemset/problem/1183/H) | 1900 | counting distinct subsequences by length |
| [486E LIS of Sequence](https://codeforces.com/problemset/problem/486/E) | 2200 | LIS ending at i + LIS starting at i |
