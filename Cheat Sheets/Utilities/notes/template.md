# Contest Template

**Code:** [`template.cpp`](../code/template.cpp)

> **In one sentence:** the file you copy at the start of every problem: fast `cin`/`cout`, short type names, a `solve()` for multi-test input, and a `dbg(...)` printer that only exists on your machine.

---

## 1. When do I reach for it?

Every problem. Paste it, write `solve()`, uncomment `cin >> T` if the input has test cases.

---

## 2. What each part is for

| Part | Why |
|---|---|
| `ios::sync_with_stdio(false); cin.tie(nullptr);` | makes `cin`/`cout` as fast as `scanf`/`printf` |
| `solve()` + `while (T--)` | multi-test problems are a one-line change; `return;` = "next test" |
| `ll`, `vi`, `pii`, `all(x)`, `sz(x)` | less typing: `sort(all(a))` |
| `chmin(a, b)` / `chmax(a, b)` | `a = min(a, b)` that also tells you if it changed (DP) |
| `dbg(x, v)` | prints `[x, v]: 5 {1, 2, 3}` to **stderr**, only with `-DLOCAL` |
| timer at the end | how close you are to the time limit, locally |

---

## 3. How to use it

```cpp
void solve() {
    int n; cin >> n;
    vi a(n);
    for (int& x : a) cin >> x;
    dbg(n, a);                 // [n, a]: 3 {1, -2, 10}   (only on your machine)
    cout << accumulate(all(a), 0LL) << '\n';
}
```

Compile locally with the debug flags (see [workflow](workflow.md)):

```bash
g++ -std=c++17 -O2 -Wall -Wextra -DLOCAL sol.cpp -o sol
```

`dbg` works on numbers, strings, pairs, and any container of them (`vector<pair<int, set<int>>>`…).

---

## 4. Tricks

- Put your most-used snippets (MOD, `power`, `dsuFind`) **below** the template, not inside `solve()`.
- Global arrays are zero-initialised; local ones are not.
- Multi-test: **reset** global vectors at the start of `solve()` (`adj.assign(n, {})`).

---

## 5. Pitfalls

- After `sync_with_stdio(false)` don't mix `cin/cout` with `scanf/printf`.
- `rep(i, a, b)` is `[a, b)`; `per(i, a, b)` goes from `b − 1` down to `a`.
- Macros are text substitution: `sz(v++)` evaluates `v++` twice.
- `endl` flushes every time; use `'\n'`.
- `#define int long long` hides overflow bugs but slows things down and breaks `int main`. This template avoids it on purpose.
