# Matrix Exponentiation

**Code:** [`matrix_expo.cpp`](../code/matrix_expo.cpp)

> **In one sentence:** if one step of your process is "new state = fixed linear combination of the old state", write it as a matrix `M`; then `n` steps are `Mⁿ`, computed with the same squaring trick as `power`.

---

## 1. When do I reach for it?

- *"Find the n-th term"* of `x_n = c₁x_{n−1} + … + c_d x_{n−d}`, with `n` up to 10¹⁸.
- A DP with **few states** (d ≤ ~100) and a **huge** number of steps, where each step is the same.
- *"Number of walks of length exactly L from u to v"* in a small graph.

---

## 2. The idea (in pictures)

![matrix step for Fibonacci](images/matrix_fib.png)

The state vector holds the last `d` values. Multiplying by `M` moves it one step forward. So
`Mⁿ · (start)` jumps `n` steps; `matPow` needs `log n` multiplications of `d × d` matrices.

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `matMul(A, B)` | `A · B mod MOD` | O(d³) |
| `matPow(M, e)` | `Mᵉ mod MOD` | O(d³ log e) |
| `fib(n)` | n-th Fibonacci (`fib(0) = 0`) | O(log n) |
| `linearRecurrence(c, init, k)` | `x_k` for `x_n = c[0]·x_{n−1} + … + c[d−1]·x_{n−d}`, `init = {x_0, …, x_{d−1}}` | O(d³ log k) |

```cpp
int main() {
    ll n; cin >> n;                              // x_n = x_{n-1} + 2 x_{n-2} + 3, x_0 = 1, x_1 = 1
    Matrix M = {{1, 2, 3},                       // state (x_{n-1}, x_{n-2}, 1); first row:
                {1, 0, 0},                       //   x_n = 1*x_{n-1} + 2*x_{n-2} + 3*1
                {0, 0, 1}};                      // the extra "1" carries the constant
    if (n < 2) { cout << 1; return 0; }
    Matrix P = matPow(M, n - 1);
    cout << (P[0][0] * 1 + P[0][1] * 1 + P[0][2] * 1) % MOD << "\n";   // times (x_1, x_0, 1)
}
```

---

## 4. Tricks

- **Constant term** (`+ k`) or **polynomial term** (`+ n`): add extra state entries that stay `1` or count `n`, as above.
- **Graph walks:** `matPow(adj, L)[u][v]` = walks with exactly `L` edges. "At most L": add a self-loop on an extra sink node.
- **Exponents mod (p − 1):** if the recurrence is on exponents (`f_n = f_{n−1} · f_{n−2}`), take logs: track exponents with a matrix mod `p − 1` (1182E).
- **Transition depends on a small periodic pattern:** multiply the per-step matrices of one period, then power that.
- **Speed:** with `d = 100` and `log n = 60`, that's 60 · 2 · 10⁶ ≈ 10⁸: fine. `d = 200` is borderline.

---

## 5. Pitfalls

- Off-by-one: `Mⁿ` vs `M^(n−1)`. Check with `n = 0, 1, 2` by hand.
- `matMul` reduces mod `MOD` after **every** product; values must be in `[0, MOD)` going in (no negatives).
- Matrix order: `M · state`, not `state · M`. The first row of `M` is the new value.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [185A Plant](https://codeforces.com/problemset/problem/185/A) | 1300 | a 2-state transition, powered |
| [450B Jzzhu and Sequences](https://codeforces.com/problemset/problem/450/B) | 1300 | recurrence (or notice the period 6) |
| [222E Decoding Genome](https://codeforces.com/problemset/problem/222/E) | 1900 | letter-transition matrix, walks of length n |
| [691E Xor-sequences](https://codeforces.com/problemset/problem/691/E) | 1900 | build an adjacency matrix, walk length k |
| [1182E Product Oriented Recurrence](https://codeforces.com/problemset/problem/1182/E) | 2300 | exponents with a matrix mod p − 1 |
