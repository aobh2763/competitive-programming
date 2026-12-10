# Sieves

**Code:** [`sieve.cpp`](../code/sieve.cpp)

> **In one sentence:** in O(N) find, for every `x ≤ N`, its smallest prime factor `spf[x]`; then primality is `spf[x] == x` and factoring any `x ≤ N` takes O(log x).

---

## 1. When do I reach for it?

- *"Up to 10⁵–10⁶ queries, each asks about a number ≤ 10⁷"* (is it prime, factor it, count divisors).
- You need the list of primes up to `N`.
- You need `φ(i)` or `μ(i)` for **every** `i ≤ N`.
- *"Primes between L and R"* with `R` up to 10¹² but `R − L` small: segmented sieve.

---

## 2. The idea (in pictures)

![smallest prime factor table](images/sieve_spf.png)

Every composite `x` gets crossed off by its smallest prime. Store **which** prime crossed it off,
and you can peel `x` apart one prime at a time.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `sieveInit(N)` | fill `spf[0..N]` and `primes` | O(N) |
| `isPrimeSieve(x)` | `x ≤ N` is prime | O(1) |
| `factorSieve(x)` | `{prime, exponent}` pairs of `x ≤ N` | O(log x) |
| `divisorsSieve(x)` | all divisors of `x ≤ N` (unsorted) | O(d(x)) |
| `phiMuInit(N)` | `phiAll[i]`, `muAll[i]` for all `i ≤ N` | O(N) |
| `segmentedSieve(L, R)` | primes in `[L, R]` | O((R−L) log log R + √R) |

```cpp
int main() {
    sieveInit(10'000'000);
    int q; cin >> q;
    while (q--) {
        int x; cin >> x;
        ll d = 1;
        for (auto [p, e] : factorSieve(x)) d *= e + 1;    // number of divisors
        cout << d << "\n";
    }
}
```

---

## 4. Tricks

- **T-primes (230B):** a number has exactly 3 divisors iff it's `p²` for a prime `p`. Sieve up to 10⁶, check `isqrt(x)`.
- **For every value, all its multiples** (`for d: for (x = d; x ≤ N; x += d)`) costs N log N total. Useful for "count pairs with gcd = g": count multiples of `g`, then subtract the counts for `2g, 3g, …`.
- **Prime counts:** 78 498 primes below 10⁶, 664 579 below 10⁷. A `vector<int>` of `spf` for 10⁷ is 40 MB.
- **Goldbach-style questions:** just check `isPrimeSieve(a) && isPrimeSieve(n − a)`.

---

## 5. Pitfalls

- `factorSieve(x)` with `x > N` reads out of bounds: size the sieve for the largest input.
- `sieveInit(10⁸)` is 400 MB of memory, too much. Above ~3·10⁷ switch tools.
- `divisorsSieve` is unsorted; sort it if you need order.
- `segmentedSieve` needs `R − L` to fit in memory (≤ ~10⁷).

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [26A Almost Prime](https://codeforces.com/problemset/problem/26/A) | 900 | count distinct primes via `factorSieve` |
| [17A Noldbach problem](https://codeforces.com/problemset/problem/17/A) | 1000 | list of primes, neighbours |
| [776B Sherlock and his girlfriend](https://codeforces.com/problemset/problem/776/B) | 1200 | primes vs composites colouring |
| [230B T-primes](https://codeforces.com/problemset/problem/230/B) | 1300 | `p²` has exactly 3 divisors |
| [154B Colliders](https://codeforces.com/problemset/problem/154/B) | 1600 | track which prime factors are "in use" |
| [1475G Strange Beauty](https://codeforces.com/problemset/problem/1475/G) | 1900 | DP over multiples, N log N |
| [1366D Two Divisors](https://codeforces.com/problemset/problem/1366/D) | 2000 | split by the smallest prime factor |
