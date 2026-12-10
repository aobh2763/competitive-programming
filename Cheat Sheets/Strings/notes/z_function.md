# Z-Function

**Code:** [`z_function.cpp`](../code/z_function.cpp)

> **In one sentence:** `z[i]` = how many characters the suffix starting at `i` shares with the beginning of the string; computed in O(n).

---

## 1. When do I reach for it?

- Pattern search, like KMP: z-function of `p + '#' + t`.
- *"For every position, how long a prefix of s starts here?"*
- Checking candidate periods or prefix–suffix pairs: `i + z[i] == n` means the suffix at `i` **is** a prefix (a border of length `n − i`).
- Placing given copies of a pattern and checking they agree where they overlap (535D).

---

## 2. The idea (in pictures)

![Z-function](images/z_box.png)

Keep the matched window `[l, r)` that reaches furthest right. A position inside it is a copy of a
position near the start, so its answer is known up to `r` for free; only characters beyond `r`
are compared, and each comparison pushes `r` further. Total O(n).

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `zFunction(s)` | the `z` array, `z[0] = n` | O(n) |
| `zSearch(t, p)` | every start index of `p` in `t` | O(n + m) |

```cpp
int main() {
    string s; cin >> s;
    int N = s.size();
    vector<int> z = zFunction(s);
    for (int i = 1; i < N; i++)
        if (i + z[i] == N) cout << "border of length " << N - i << "\n";
}
```

---

## 4. Tricks

- **Smallest period:** the smallest `p ≥ 1` with `p + z[p] == n` (or `n`).
- **Is `s[i..]` starting with `s[0..L)`?** Just `z[i] >= L`, O(1) per question.
- **Longest palindromic prefix** (1326D): z-function of `s + '#' + reverse(s)`; a position where the match runs to the end gives a palindromic prefix.
- **Compare a string with another one's prefixes:** z-function of `a + '#' + b`.

---

## 5. Pitfalls

- By convention here `z[0] = n`; some code sets it to 0. Don't use `z[0]` in period loops.
- The separator must not appear in either string.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1326D2 Prefix-Suffix Palindrome (Hard)](https://codeforces.com/problemset/problem/1326/D2) | 1800 | longest palindromic prefix via `s#rev(s)` |
| [535D Tavas and Malekas](https://codeforces.com/problemset/problem/535/D) | 1900 | overlapping copies agree iff `z[shift]` is long enough |
| [1200E Compress Words](https://codeforces.com/problemset/problem/1200/E) | 2000 | overlap of a word with the end of the answer |
