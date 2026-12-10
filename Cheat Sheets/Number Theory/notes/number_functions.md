# Number Functions (one number at a time)

**Code:** [`number_functions.cpp`](../code/number_functions.cpp)

> **In one sentence:** to factor a single `n ≤ 10¹²`, try every `p` with `p² ≤ n`; whatever is left over is one big prime. Divisor count, divisor sum and φ all follow from the factorisation.

---

## 1. When do I reach for it?

- A **few** numbers up to 10¹² (too big for a sieve): factor, list divisors, φ.
- *"Find a divisor of n with some property"*: loop `i` up to `√n`, divisors come in pairs `(i, n/i)`.
- *"Σ ⌊n/i⌋"* or anything with `n / i` for `n` up to 10¹²: block trick.
- Safe `sqrt`, `floor` and `ceil` for negative or huge numbers.

---

## 2. The idea (in pictures)

If `n = p₁^e₁ · p₂^e₂ · …`, a divisor picks an exponent `0..eᵢ` for each prime, so:

| | formula | n = 12 = 2²·3 |
|---|---|---|
| number of divisors | `(e₁ + 1)(e₂ + 1)…` | 3 · 2 = 6 |
| sum of divisors | `(1 + p₁ + … + p₁^e₁) · …` | 7 · 4 = 28 |
| `φ(n)` = count of `1..n` coprime to `n` | `n · (1 − 1/p₁)(1 − 1/p₂)…` | 12 · ½ · ⅔ = 4 |

![floor division blocks](images/floor_blocks.png)

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `trialFactor(n)` | `{prime, exponent}` pairs | O(√n) |
| `eulerPhi(n)`, `countDivisors(n)`, `sumDivisors(n)` | from the factorisation | O(√n) |
| `getDivisors(n)` | all divisors, sorted | O(√n) |
| `isqrt(x)` | exact `⌊√x⌋` for x up to 9·10¹⁸ | O(1) |
| `floorDiv(a, b)`, `ceilDiv(a, b)` | correct rounding with negatives | O(1) |
| `sumFloorDiv(n)` | `n/1 + n/2 + … + n/n` | O(√n) |

```cpp
int main() {
    ll n, k; cin >> n >> k;               // 1360D: biggest divisor of n that is <= k
    ll best = 1;
    for (ll d : getDivisors(n)) if (d <= k) best = max(best, d);
    cout << n / best << "\n";
}
```

The block loop works for any sum `Σ f(⌊n/i⌋) · g(i)` as long as you can sum `g` over a range fast:

```cpp
for (ll l = 1, r; l <= n; l = r + 1) {
    ll q = n / l; r = n / q;              // every i in [l, r] has n / i == q
    // add f(q) * (g(l) + ... + g(r))
}
```

---

## 4. Tricks

- **n mod i = n − i·⌊n/i⌋**, so `Σ (n mod i)` is a block sum too (616E).
- **Highly composite numbers:** at most 1344 divisors below 10⁹, 6720 below 10¹²; looping over divisors is cheap.
- **Want three distinct factors a·b·c = n** (1294C): take the two smallest divisors greedily.
- **Smallest number with ≥ k divisors and spaced divisors** (1474B): pick primes, not composites.

---

## 5. Pitfalls

- `for (int p = 2; p * p <= n; p++)` with `int p` overflows for `n ≈ 10¹²`. Use `ll`.
- O(√n) **per number**: 10⁵ numbers of size 10⁹ is 3·10⁹ steps. Use a [sieve](sieve.md).
- `(ll)sqrt(x)` is off by one for big `x`; use `isqrt`.
- `-7 / 2 == -3` in C++. Use `floorDiv` when signs can be negative.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1474B Different Divisors](https://codeforces.com/problemset/problem/1474/B) | 1000 | build a number from chosen primes |
| [1294C Product of Three Numbers](https://codeforces.com/problemset/problem/1294/C) | 1300 | divisors up to √n |
| [1360D Buying Shovels](https://codeforces.com/problemset/problem/1360/D) | 1300 | divisor pairs `(i, n/i)` |
| [1342C Yet Another Counting Problem](https://codeforces.com/problemset/problem/1342/C) | 1600 | periodic with period `a·b` |
| [616E Sum of Remainders](https://codeforces.com/problemset/problem/616/E) | 2200 | the ⌊n/i⌋ block loop |
