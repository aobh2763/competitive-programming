# GCD, Extended Euclid & CRT

**Code:** [`gcd_crt.cpp`](../code/gcd_crt.cpp)

> **In one sentence:** `gcd` by repeated remainders; the same steps run backwards give `x, y` with `a·x + b·y = gcd(a, b)`, which solves linear equations, inverses mod any number, and systems of congruences (CRT).

---

## 1. When do I reach for it?

- *"gcd / lcm of these numbers"*: just use C++17 `gcd(a, b)` and `lcm(a, b)`.
- *"Inverse of `a` modulo `m`"* where `m` is **not prime**.
- *"Find integers x, y with a·x + b·y = c"* (buying items of two prices, jumping by two step sizes).
- *"x leaves remainder r₁ mod m₁ and r₂ mod m₂; find x"* (CRT).

---

## 2. The idea (in pictures)

![Euclid's steps](images/gcd_steps.png)

`gcd(a, b) = gcd(b, a mod b)`, until `b = 0`. Coming back up the recursion, each step turns the
`x, y` of the smaller pair into the `x, y` of the bigger one. That's `extGcd`.

![CRT on a number line](images/crt_line.png)

CRT merges two congruences into one: `x ≡ r (mod lcm(m₁, m₂))`. It fails only when the two
conditions contradict each other (they disagree mod `gcd(m₁, m₂)`). Merge a list one by one.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `gcd(a, b)`, `lcm(a, b)` | built into C++17 | O(log) |
| `extGcd(a, b, x, y)` | returns `g`, sets `x, y` with `a·x + b·y = g` | O(log) |
| `modInverse(a, m)` | a⁻¹ mod m for **any** m, or `-1` if `gcd(a, m) ≠ 1` | O(log) |
| `solveDiophantine(a, b, c, x, y)` | one solution of `a·x + b·y = c`, `false` if none | O(log) |
| `crt(r1, m1, r2, m2)` | `{x, lcm}` or `{-1, -1}` | O(log) |
| `crtAll(r, m)` | the same for vectors of congruences | O(k log) |

```cpp
int main() {
    ll a, b, c; cin >> a >> b >> c;          // a*x + b*y = c
    ll x, y;
    if (!solveDiophantine(a, b, c, x, y)) { cout << -1; return 0; }
    // every solution: x + k*(b/g), y - k*(a/g). Smallest x >= 0:
    ll g = gcd(a, b), step = b / g;
    x = (x % step + step) % step;
    cout << x << " " << (c - a * x) / b << "\n";
}
```

---

## 4. Tricks

- **gcd of a whole array** changes at most log(max) times as you add elements: prefix gcds take only a few distinct values.
- **gcd(a + x, b + x) = gcd(a + x, b − a).** Row GCD (1458A) is exactly this: gcd of differences.
- **gcd(a, b) = gcd(a, b − a)**: repeated subtraction is Euclid in disguise.
- **lcm overflow:** write `a / gcd(a, b) * b`, and stop once it passes your limit.
- **All solutions** of `a·x + b·y = c` are `x + k·(b/g)`, `y − k·(a/g)`: pick `k` to make `x` (or `y`) as small as allowed.

---

## 5. Pitfalls

- `solveDiophantine` multiplies by `c / g`: `x` can reach ~|c|·max(a, b). Reduce mod `b/g` early if it might overflow.
- Negative `a` or `b`: pass `abs` values, then flip the sign of `x` or `y`.
- `crt` needs `lcm < 9·10¹⁸`; with many big moduli it overflows.
- `gcd(0, 0) = 0`: dividing by it crashes.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1458A Row GCD](https://codeforces.com/problemset/problem/1458/A) | 1600 | gcd of differences |
| [1295D Same GCDs](https://codeforces.com/problemset/problem/1295/D) | 1800 | divide out the gcd, then Euler phi |
| [7C Line](https://codeforces.com/problemset/problem/7/C) | 1800 | `solveDiophantine` directly |
| [687B Remainders Game](https://codeforces.com/problemset/problem/687/B) | 1800 | what CRT can determine: lcm |
| [1244C The Football Season](https://codeforces.com/problemset/problem/1244/C) | 2000 | `w·x + d·y = p` with bounds |
