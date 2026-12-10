# NTT (fast polynomial multiplication)

**Code:** [`ntt.cpp`](../code/ntt.cpp)

> **In one sentence:** `polyMultiply(a, b)` returns `c[k] = Σ a[i]·b[k−i]` mod 998244353 in O(n log n) instead of O(n²).

---

## 1. When do I reach for it?

- Two independent choices, and only the **sum** matters: "how many ways to get total `k`".
- Counting pairs `(i, j)` with `i + j = k` (or `i − j = k`: reverse one array).
- String matching with wildcards / mismatches, where each letter is a 0/1 array.
- Sizes 10⁵–10⁶, where O(n²) is too slow.

---

## 2. The idea (in pictures)

![polynomial product](images/ntt_conv.png)

Multiplying polynomials adds every `aᵢ·bⱼ` into `c_{i+j}`. NTT evaluates both polynomials at
special points (roots of unity mod p), multiplies the values point by point, and turns the values
back into coefficients. You never need to touch the inside: treat it as a black box.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `polyMultiply(a, b)` | `c` of size `a.size() + b.size() − 1`, mod 998244353 | O((n + m) log(n + m)) |

```cpp
int main() {
    int n; cin >> n;                       // how many pairs (i, j) of values have a[i] + a[j] = s, for every s?
    vector<ll> cnt(100001, 0);
    for (int i = 0; i < n; i++) { int x; cin >> x; cnt[x]++; }
    vector<ll> pairs = polyMultiply(cnt, cnt);          // ordered pairs, i == j included
    for (int s = 0; s < (int)pairs.size(); s++) if (pairs[s]) cout << s << ": " << pairs[s] << "\n";
}
```

---

## 4. Tricks

- **Difference instead of sum:** `i − j = k` → reverse `b`, then look at index `k + (b.size() − 1)`.
- **Same polynomial to a power** (`k` dice): repeated squaring with `polyMultiply`, keeping only the first `N` coefficients.
- **Pattern matching** (528D): for each letter, a 0/1 array of "text has this letter (near) here" times the reversed pattern's 0/1 array counts matches at every shift.
- **Counts can exceed the modulus?** If you need exact counts above 998244353, use two NTTs with different primes and CRT, or FFT with doubles.

---

## 5. Pitfalls

- Only **998244353** works with this code (it's `119·2²³ + 1`). For 10⁹ + 7 you need 3-prime NTT + CRT.
- Results are **mod p**: a true count of 10⁹ shows up wrong. Know your maximum.
- Total size must stay ≤ 2²³ ≈ 8·10⁶.
- Pass `vector<ll>`; reading values into an `int` vector and converting each time is slow.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [993E Nikita and Order Statistics](https://codeforces.com/problemset/problem/993/E) | 2300 | prefix counts convolved with their reverse |
| [1096G Lucky Tickets](https://codeforces.com/problemset/problem/1096/G) | 2400 | polynomial to the power n/2 |
| [632E Thief in a Shop](https://codeforces.com/problemset/problem/632/E) | 2400 | k items: repeated squaring |
| [528D Fuzzy Search](https://codeforces.com/problemset/problem/528/D) | 2500 | one convolution per letter |
