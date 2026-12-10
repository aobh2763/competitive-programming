# Stress Testing

**Code:** [`stress.sh`](../code/stress.sh) · [`gen.cpp`](../code/gen.cpp) · [`sol.cpp`](../code/sol.cpp) · [`brute.cpp`](../code/brute.cpp)

> **In one sentence:** when you get Wrong Answer and can't see why, write a slow obviously-correct solution and a random small-test generator, and let a script compare the two until it finds an input where they disagree.

---

## 1. When do I reach for it?

- WA on a hidden test and the samples pass.
- You're not sure a greedy idea is right: compare it with a brute force on thousands of tiny cases.
- Before submitting a tricky solution with time to spare.

---

## 2. The idea (in pictures)

![stress loop](images/stress_loop.png)

The brute force can be as slow as you like (try everything, O(2ⁿ) is fine) as long as it is
**surely correct**. Small tests matter: a failing input with 4 numbers can be traced by hand, a
failing input with 10⁵ can't.

---

## 3. How to use it

1. Copy the 4 files into a folder (or use them in `Utilities/code`).
2. Put your solution in `sol.cpp`, a brute force in `brute.cpp`.
3. Edit `gen.cpp` to print **one small random input** in the problem's format. Keep the line
   `mt19937 rng(atoi(argv[1]));` so test number `i` is always the same input.
4. Run:

```bash
./stress.sh 1000
```

It stops at the first mismatch and prints the input and both outputs; `in.txt` keeps the input.
Rerun one test with `./gen 37 > in.txt && ./sol < in.txt`.

**Try it now:** the provided `sol.cpp` has a planted bug (max subarray sum starting from 0).
`./stress.sh` finds an all-negative array within a few tests. Fix it (`best = a[0]`) and it passes.

---

## 4. Tricks

- **Tiny values** (`rnd(1, 3)`, `n ≤ 6`) produce ties, duplicates and edge cases much faster than big ones.
- **Several answers allowed?** Replace the `diff` with a checker program that validates `sol`'s output.
- **Crash hunting:** compile `sol` with `-fsanitize=address,undefined` in `stress.sh` (change `FLAGS`).
- **TLE hunting:** make the generator print the largest input once and time `sol` on it.
- Generators for trees, graphs and strings: [random_utils](random_utils.md).

---

## 5. Pitfalls

- A wrong brute force makes the whole thing useless: keep it dead simple.
- Tests too big → the first failure is unreadable. Start tiny, grow only if nothing fails.
- Forgetting `atoi(argv[1])` → every test is the same (or not reproducible).
- `stress.sh` needs bash: on Windows run it in Git Bash, MSYS2 or WSL.
