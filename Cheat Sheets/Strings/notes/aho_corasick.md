# Aho–Corasick (many patterns at once)

**Code:** [`aho_corasick.cpp`](../code/aho_corasick.cpp)

> **In one sentence:** put all patterns in a trie and add "suffix links" so that reading the text one letter at a time always tells you the longest pattern-prefix you are currently in; every occurrence of every pattern is found in one pass.

---

## 1. When do I reach for it?

- *"Count occurrences of each of these k patterns in the text"*, total length up to ~10⁶.
- *"How many strings of length n contain none of these words?"*: DP over (position, automaton node).
- *"Sum over all pairs of patterns of occurrences of p_i + p_j"* (1202E): counts of patterns ending / starting at each position.

---

## 2. The idea (in pictures)

![Aho-Corasick](images/aho_links.png)

When the next letter has no trie edge, jump to the longest suffix that **is** in the trie and try
again. `acBuild` precomputes this for every node and letter, so `acGo[v][c]` is always a single
step. A node also "contains" everything along its suffix links (being at `she` means `he` just
ended too).

---

## 3. How to use it

| Call | Meaning | Time |
|---|---|---|
| `acInit()` | empty automaton (once per test case) | O(1) |
| `acAdd(p)` | add a pattern, returns its id 0, 1, … | O(\|p\|) |
| `acBuild()` | links + full transitions; after all `acAdd` | O(26 · total length) |
| `acCount(text)` | `occ[id]` = occurrences of each pattern | O(\|text\| + nodes) |
| `acContainsAny(text)` | some pattern occurs? | O(\|text\|) |
| `acGo[v][c]`, `acHit[v]` | for your own DP: next node, "a pattern ends here" | O(1) |

```cpp
int main() {
    int k; cin >> k;
    acInit();
    for (int i = 0; i < k; i++) { string p; cin >> p; acAdd(p); }
    acBuild();
    string t; cin >> t;
    for (ll c : acCount(t)) cout << c << "\n";
}
```

DP "strings of length n avoiding every pattern":

```cpp
vector<ll> dp(acGo.size(), 0); dp[0] = 1;
for (int step = 0; step < n; step++) {
    vector<ll> nd(acGo.size(), 0);
    for (int v = 0; v < (int)acGo.size(); v++) if (dp[v])
        for (int c = 0; c < 26; c++) { int u = acGo[v][c]; if (!acHit[u]) nd[u] = (nd[u] + dp[v]) % MOD; }
    dp = nd;
}
```

---

## 4. Tricks

- **Occurrences ending at each position of the text:** at text position `i` you are at node `v`; the number of patterns ending there is `endCount[v]` summed along suffix links (precompute in BFS order like `acHit`).
- **n up to 10¹⁸ in the avoiding-DP:** the transition is a matrix over nodes → [matrix power](../../Number%20Theory/notes/matrix_expo.md) (696D).
- **Patterns added online** (710F): rebuild groups of sizes 1, 2, 4, … (binary counter).

---

## 5. Pitfalls

- Lowercase only. Other alphabets: change `26` and `ch - 'a'` everywhere.
- Forgetting `acBuild()` → `acGo` still contains `-1`.
- Duplicate patterns get different ids but the same end node: both get the same count (correct).
- Memory: 26 ints per node. 10⁶ nodes ≈ 100 MB.

---

## 6. Practice (Codeforces, easiest first)

| Problem | Rating | What it trains |
|---|---|---|
| [1202E You Are Given Some Strings...](https://codeforces.com/problemset/problem/1202/E) | 2400 | pattern ends per position, forward and reversed |
| [710F String Set Queries](https://codeforces.com/problemset/problem/710/F) | 2400 | add/remove patterns online, rebuild in groups |
| [963D Frequency of String](https://codeforces.com/problemset/problem/963/D) | 2500 | all occurrence positions of each pattern |
| [696D Legen...](https://codeforces.com/problemset/problem/696/D) | 2500 | automaton + matrix power |
