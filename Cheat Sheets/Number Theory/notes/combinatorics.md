# Combinatorics mod p

**Code:** [`combinatorics.cpp`](../code/combinatorics.cpp)

> **In one sentence:** precompute `fact[i] = i!` and `invFact[i] = (i!)⁻¹` once, then every `C(n, r)` is three multiplications.

---

## 1. When do I reach for it?

- *"How many ways to choose / arrange / distribute …, modulo 10⁹ + 7"*.
- Lattice paths in a grid: `C(rows + cols, rows)`.
- Splitting `n` into `k` parts (stars and bars), bracket sequences (Catalan).
- `C(n, r)` mod a **small** prime with huge `n` (Lucas), or mod a **non-prime** with small `n` (Pascal).

---

## 2. The idea (in pictures)

![Pascal's triangle](images/comb_pascal.png)

Every entry is the sum of the two above: `C(n, r) = C(n−1, r−1) + C(n−1, r)` ("take item n or
don't"). That's `pascal()`. For big `n` use the formula `n! / (r!(n−r)!)` with inverses instead.

![stars and bars](images/comb_stars.png)

---

## 3. How to use it

Call `combInit(N)` once with `N` = the largest `n` you will ever pass (for `catalan(n)`: `2n`).

| Call | Meaning | Time |
|---|---|---|
| `combInit(N)` | fill `fact`, `invFact` for 0..N | O(N) |
| `nCr(n, r)` | choose `r` of `n`, order doesn't matter (0 if `r` out of range) | O(1) |
| `nPr(n, r)` | arrange `r` of `n` in a row | O(1) |
| `catalan(n)` | balanced strings with `n` pairs of brackets | O(1) |
| `starsBars(n, k)` | `x₁ + … + x_k = n`, every `xᵢ ≥ 0` | O(1) |
| `lucas(n, r, p)` | `C(n, r)` mod a small prime `p`, `n` up to 10¹⁸ | O(p log n) |
| `pascal(N, m)` | full table `C[i][j]` mod **any** m | O(N²) |

```cpp
int main() {
    combInit(400000);
    int h, w; cin >> h >> w;                          // paths from (0,0) to (h-1,w-1)
    cout << nCr(h - 1 + w - 1, h - 1) << "\n";        //   going only right / down
}
```

---

## 4. Tricks

- **Inclusion–exclusion:** "at least one bad" → `Σ (−1)^k · C(m, k) · (ways with k chosen bad)`.
- **Grid paths avoiding blocked cells** (559C): sort the blocked cells, `dp[i]` = paths to cell i avoiding earlier ones = `paths(start, i) − Σ dp[j] · paths(j, i)`.
- **Non-decreasing sequences of length n with values in 1..k** = `C(n + k − 1, n)` (stars and bars again).
- **Each of n items goes into one of k boxes** = `kⁿ`; boxes **non-empty** needs inclusion–exclusion.
- **Hockey stick:** `C(r, r) + C(r+1, r) + … + C(n, r) = C(n+1, r+1)`.

---

## 5. Pitfalls

- `combInit(N)` too small → out-of-bounds. Size it for the biggest `n` (e.g. `n + k` in stars and bars).
- `nCr` needs a **prime** MOD larger than `N`. MOD = 10⁹ + 7 is fine for `N ≤ 10⁷`.
- Non-prime modulus: no inverses, use `pascal` (small n) or factor the modulus.
- `nCr` takes `int`; cast before passing a `ll`.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1081C Colorful Bricks](https://codeforces.com/problemset/problem/1081/C) | 1500 | choose where the colour changes |
| [1236B Alice and the List of Presents](https://codeforces.com/problemset/problem/1236/B) | 1500 | `(2ᵐ − 1)ⁿ`, independent choices |
| [1569C Jury Meeting](https://codeforces.com/problemset/problem/1569/C) | 1500 | count bad permutations, subtract |
| [1288C Two Arrays](https://codeforces.com/problemset/problem/1288/C) | 1600 | one non-decreasing sequence → stars and bars |
| [1462E2 Close Tuples (hard)](https://codeforces.com/problemset/problem/1462/E2) | 1700 | sort + `nCr` per left end |
| [300C Beautiful Numbers](https://codeforces.com/problemset/problem/300/C) | 1800 | loop over count of a digit, `nCr` |
| [559C Gerald and Giant Chess](https://codeforces.com/problemset/problem/559/C) | 2200 | grid paths minus blocked, DP over cells |
