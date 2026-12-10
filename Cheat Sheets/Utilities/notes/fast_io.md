# Fast I/O

**Code:** [`fast_io.cpp`](../code/fast_io.cpp)

> **In one sentence:** read and write numbers through one big buffer (`fread`/`fwrite`) for inputs of millions of numbers; for everything else `ios::sync_with_stdio(false)` is enough.

---

## 1. When do I reach for it?

- The input has **more than ~10⁶ numbers** and you got TLE with plain (already untied) `cin`.
- Almost never otherwise. Measure first: `cin` with `sync_with_stdio(false)` reads 10⁶ ints in ~0.1 s.

---

## 2. The idea

`cin` does a lot of work per number (locales, error states, formatting). These functions grab
64 KB of raw bytes at once and turn digits into numbers by hand. Output collects into a buffer
and is written once at the end.

---

## 3. How to use it

| Call | Meaning |
|---|---|
| `readInt()` | next integer, may be negative |
| `readWord()` | next whitespace-separated word |
| `writeInt(x)`, `writeChar(c)`, `writeStr(s)` | buffered output |
| `flushOut()` | write the buffer now (automatic at program end) |

```cpp
int main() {
    int n = readInt();
    ll sum = 0;
    for (int i = 0; i < n; i++) sum += readInt();
    writeInt(sum); writeChar('\n');
}
```

---

## 4. Tricks

- Usually the real fix for a slow output is `'\n'` instead of `endl`.
- Reading a grid of characters fast: `readWord()` per row.

---

## 5. Pitfalls

- **Don't mix** with `cin`, `scanf` or `getline`: each has its own buffer and they steal input from each other.
- **Interactive problems:** output must be flushed after each answer. Don't use this there.
- No doubles: read them with `cin` (or as a word + `stod`).
- If the program ends with `exit()` or crashes, `atexit` may not run and output can be lost.
