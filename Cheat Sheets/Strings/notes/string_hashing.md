# String Hashing

**Code:** [`string_hashing.cpp`](../code/string_hashing.cpp)

> **In one sentence:** turn every prefix into a number once; then the number (hash) of any substring is one subtraction away, and two substrings are equal iff their hashes are (with probability ≈ 1 − 10⁻¹⁸).

---

## 1. When do I reach for it?

- *"Are s[a..b] and s[c..d] equal?"*, many times.
- *"Count distinct substrings with some property"*: put the hashes in a set.
- **Binary search on a length** ("longest substring that appears twice", "longest common prefix of two suffixes").
- Palindrome checks: compare the hash of a substring with the hash of the same piece of the reversed string.
- When KMP/Z would need a clever trick, hashing is often the straightforward answer.

---

## 2. The idea (in pictures)

![hashing like prefix sums](images/hash_prefix.png)

Read the string as a number in base `B`. Just like prefix sums, `h[r] − h[l]·B^(r−l)` cuts out the
piece `[l, r)`. Everything is mod the prime 2⁶¹ − 1 and `B` is random, so nobody can prepare a
test that breaks it.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `hashPrefix(s)` | prefix hashes of `s` (keep one per string) | O(n) |
| `hashGet(h, l, r)` | hash of `s[l, r)`, **r not included** | O(1) |
| `hashLcp(h1, i, h2, j)` | longest common prefix of `s1[i..]` and `s2[j..]` | O(log n) |
| `hashSearch(t, p)` | every start index of `p` in `t` | O(n + m) |

Hashes of **different strings** can be compared: all use the same global base.

```cpp
int main() {
    string s; cin >> s;
    int N = s.size();
    string r(s.rbegin(), s.rend());
    vector<ull> hs = hashPrefix(s), hr = hashPrefix(r);
    auto isPal = [&](int l, int rr) {                   // s[l, rr) palindrome?
        return hashGet(hs, l, rr) == hashGet(hr, N - rr, N - l);
    };
    int q; cin >> q;
    while (q--) { int l, rr; cin >> l >> rr; cout << (isPal(l - 1, rr) ? "YES" : "NO") << "\n"; }
}
```

---

## 4. Tricks

- **Distinct substrings of length L:** collect `hashGet(h, i, i + L)` in a vector, sort, unique.
- **Longest substring appearing twice:** binary search on `L` (if length `L` works, so does `L − 1`).
- **Compare suffixes lexicographically:** `hashLcp`, then compare the first different character. That gives a comparator for `sort`.
- **Multiset of strings / dictionary with one wildcard** (514C): store hashes of every word, and for a query try every single-letter change with O(1) hash updates.
- **2D hashing:** hash each row, then hash the column of row hashes with a second base.

---

## 5. Pitfalls

- `hashGet` is half-open: `s[l, r)`. Converting from 1-based `[l, r]` → `hashGet(h, l − 1, r)`.
- Mod 10⁹+7 with a fixed base is **hackable** (anti-hash tests exist). This code's mod 2⁶¹ − 1 + random base isn't.
- Equal hashes of **different lengths** can collide: compare lengths too.
- Needs `__int128` (GCC).

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1137B Camp Schedule](https://codeforces.com/problemset/problem/1137/B) | 1600 | longest border (hash prefix = suffix) |
| [271D Good Substrings](https://codeforces.com/problemset/problem/271/D) | 1800 | count distinct substrings via a set of hashes |
| [514C Watto and Mechanism](https://codeforces.com/problemset/problem/514/C) | 2000 | change one letter, update the hash in O(1) |
| [7D Palindrome Degree](https://codeforces.com/problemset/problem/7/D) | 2200 | palindromic prefixes with forward + reverse hash |
