# Manacher (all palindromes)

**Code:** [`manacher.cpp`](../code/manacher.cpp)

> **In one sentence:** for every centre, find the longest palindrome around it in O(n) total; then "is s[l..r] a palindrome?" is O(1), and the longest one and the number of them fall out.

---

## 1. When do I reach for it?

- *"Longest palindromic substring"*.
- *"How many palindromic substrings"* (by position).
- Many *"is s[l..r] a palindrome?"* checks (e.g. inside a DP that cuts a string into palindromes).
- Hashing (forward + reverse) also works; Manacher is exact and faster.

---

## 2. The idea (in pictures)

![Manacher mirror](images/manacher_mirror.png)

Inside a palindrome `[l, r]`, the right half is the mirror image of the left half. So the
palindrome around `i` is at least as long as the one around its mirror `l + r − i` (cut at `r`).
Start from that and only try to grow past `r`.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `manacherInit(s)` | fill `palOdd`, `palEven` | O(n) |
| `isPalindrome(l, r)` | `s[l..r]`, **both ends included**, 0-based | O(1) |
| `countPalindromes()` | number of `(l, r)` with `s[l..r]` a palindrome | O(n) |
| `longestPalindrome()` | `{start, length}` | O(n) |

- `palOdd[i]` = number of odd palindromes centred at `i` (`"aba"` around `b` → 2).
- `palEven[i]` = number of even palindromes centred between `i−1` and `i`.

```cpp
int main() {
    string s; cin >> s;
    manacherInit(s);
    auto [st, len] = longestPalindrome();
    cout << s.substr(st, len) << "\n" << countPalindromes() << "\n";
}
```

---

## 4. Tricks

- **Palindromes starting at each position** (for "pairs of non-overlapping palindromes", 17E): every centre `i` with radius `k` adds `+1` to start positions `i−k+1 … i`. Use a difference array.
- **Longest palindromic prefix:** the largest `r` with `isPalindrome(0, r)`.
- **Cut into the fewest palindromes:** `dp[r] = min over l with isPalindrome(l, r) of dp[l−1] + 1`, O(n²) with O(1) checks.
- **Prefix + suffix forming a palindrome** (1326D): strip the matching ends first, then take the longest palindromic prefix or suffix of the middle.

---

## 5. Pitfalls

- `isPalindrome` takes an **inclusive** `r` (unlike `hashGet`).
- `countPalindromes` counts positions: `"aaa"` has 6 (`a,a,a,aa,aa,aaa`), not 3 distinct ones.
- Call `manacherInit` again for every new string.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1326D1 Prefix-Suffix Palindrome (Easy)](https://codeforces.com/problemset/problem/1326/D1) | 1500 | strip matching ends, longest palindromic prefix |
| [245H Queries for Number of Palindromes](https://codeforces.com/problemset/problem/245/H) | 1800 | O(1) palindrome check + 2D prefix counts |
| [17E Palisection](https://codeforces.com/problemset/problem/17/E) | 2900 | count by start/end with difference arrays |
