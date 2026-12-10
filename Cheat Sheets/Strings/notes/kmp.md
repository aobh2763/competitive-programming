# KMP & the Prefix Function

**Code:** [`kmp.cpp`](../code/kmp.cpp)

> **In one sentence:** `pi[i]` = length of the longest string that is both a prefix and a suffix of `s[0..i]`; with it you find every occurrence of a pattern, the period of a string and all its borders in O(n).

---

## 1. When do I reach for it?

- *"Find all occurrences of p in t"* (overlaps included).
- *"Is s made of one block repeated?"*, *"shortest period"*.
- *"Which prefixes are also suffixes, and how often does each appear?"* (432D).
- Matching anything that can be written as a sequence: compare **differences** of numbers to match shapes (471D).

---

## 2. The idea (in pictures)

![prefix function](images/kmp_pi.png)

A **border** of a string is a proper prefix that is also a suffix. `pi[i]` is computed from
`pi[i−1]`: try to extend the previous border by one letter; if the letter doesn't match, fall
back to the next shorter border (`pi[k−1]`). Each fall-back shortens the border, so the total
work is O(n).

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `prefixFunction(s)` | the `pi` array | O(n) |
| `kmpSearch(t, p)` | every start index of `p` in `t` | O(n + m) |
| `smallestPeriod(s)` | smallest `q` with `s[i] == s[i+q]` for all valid `i` = `n − pi[n−1]` | O(n) |
| `repeatingUnit(s)` | shortest `u` with `s = uu…u`, or `n` if none | O(n) |
| `allBorders(s)` | every border length, longest first | O(n) |
| `countPrefixOccurrences(s)` | `occ[len]` = how often `s[0..len)` appears in `s` | O(n) |

```cpp
int main() {
    string t, p; cin >> t >> p;
    vector<int> pos = kmpSearch(t, p);
    cout << pos.size() << "\n";
    for (int i : pos) cout << i + 1 << " ";       // 1-based positions
}
```

---

## 4. Tricks

- **Longest border that also appears in the middle** (126B): it's a border `b` from `allBorders`, and `b` must show up as some `pi[i]` with `i < n − 1`.
- **Match shapes, not values:** compare arrays of differences `a[i+1] − a[i]`; `kmpSearch` works on `vector<int>` too if you change `string` to `vector<int>` (pick a separator value that can't appear).
- **Overlap of two strings** (end of `a` = start of `b`): `prefixFunction(b + '#' + a).back()`.
- **Build a string with k copies of p and minimal length** (1029A): next copy starts after the longest border.
- The Z-function ([z_function](z_function.md)) can do all of this too; use the one you find easier.

---

## 5. Pitfalls

- `kmpSearch` uses `'\x01'` as the separator; if your strings may contain it, pick another.
- `pi` is about **proper** borders: `pi[i] ≤ i`, never the whole prefix.
- `smallestPeriod` doesn't have to divide `n` ("abcab" has period 3). Use `repeatingUnit` for exact repetition.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1029A Many Equal Substrings](https://codeforces.com/problemset/problem/1029/A) | 1300 | longest border → overlap copies |
| [126B Password](https://codeforces.com/problemset/problem/126/B) | 1700 | a border that also appears inside |
| [471D MUH and Cube Walls](https://codeforces.com/problemset/problem/471/D) | 1800 | KMP on the difference array |
| [432D Prefixes and Suffixes](https://codeforces.com/problemset/problem/432/D) | 2000 | `allBorders` + `countPrefixOccurrences` |
