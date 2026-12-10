# Workflow: Compiling, Running, Debugging

> **In one sentence:** compile with warnings and debug checks while testing, compile like the judge when timing, and follow a fixed routine when the verdict is WA or TLE.

---

## 1. Compile commands

| Purpose | Command |
|---|---|
| Like the judge | `g++ -std=c++17 -O2 sol.cpp -o sol` |
| Debug build | `g++ -std=c++17 -g -Wall -Wextra -Wshadow -DLOCAL -D_GLIBCXX_DEBUG sol.cpp -o sol` |
| Find crashes | add `-fsanitize=address,undefined` (Linux / WSL / macOS) |
| Big stack (Windows) | add `-Wl,--stack=268435456` (Codeforces already has a large stack) |

What the flags catch:

- `-Wall -Wextra -Wshadow`: uninitialised or unused variables, a local hiding a global (`n`!), signed/unsigned comparisons.
- `-D_GLIBCXX_DEBUG`: `vector`/`string` check every index and crash with a message instead of corrupting memory.
- `-fsanitize=address,undefined`: out-of-bounds, use-after-free, signed overflow, with the exact line. Not available with MinGW on Windows; use `_GLIBCXX_DEBUG` there.
- `-DLOCAL`: turns on `dbg(...)` and the `#ifdef LOCAL` examples in these cheat sheets.

---

## 2. Running

```bash
./sol < in.txt
```

```bash
./sol < in.txt > out.txt && diff out.txt expected.txt
```

```bash
time ./sol < big.txt > /dev/null
```

On Windows PowerShell: `Get-Content in.txt | .\sol.exe`, and `Measure-Command { ... }` to time it.

---

## 3. Editor tips

- **CPH (VS Code):** add `-DLOCAL` (and `-D_GLIBCXX_DEBUG`) to its C++ compile arguments; add your own failing cases with "Add testcase".
- **Snippet for the template:** VS Code → *Configure Snippets* → `cpp.json`, one entry whose `body` is the lines of [template.cpp](../code/template.cpp), prefix `tmpl`.
- **Reading these notes:** `glow --images notes/xxx.md` (or any Markdown viewer that shows images).

---

## 4. When the verdict is wrong: a routine

**Wrong Answer**
1. Re-read the statement: limits, 0/1-based, "print any", multiple test cases?
2. Edge cases by hand: `n = 1`, all equal, sorted, reversed, maximum values (overflow!).
3. Debug build + samples: warnings and `_GLIBCXX_DEBUG` often point straight at it.
4. Still stuck → [stress test](stress.md) against a brute force.

**Time Limit Exceeded**
1. Count: `n` operations per test × number of tests. ~10⁸ simple operations per second.
2. Look for `endl`, vectors passed by value, `s = s + c`, O(n) `erase`/`insert` in a loop, `memset` of a big array per test.
3. Multi-test: is the work per test proportional to **that** test's `n`, not the max `n`?

**Runtime Error**
1. Debug build or sanitizers on the failing input.
2. Usual causes: index `-1` or `n`, deep recursion (2·10⁵ nested calls), dividing by 0, `s.size() - 1` on an empty string.

---

## 5. Pitfalls

- "Works on my machine" but not on the judge = **undefined behaviour** (uninitialised variable, out of bounds, overflow). The debug flags exist to expose it.
- Don't time a `-D_GLIBCXX_DEBUG` build: it is many times slower.
- Windows vs Linux: `long double` size, `%lld` printing and stack size differ. Prefer `cin`/`cout` and `mt19937`.
