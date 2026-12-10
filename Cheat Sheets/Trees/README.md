# Trees & Range Queries

Every topic has **code** (`code/*.cpp`) and an **explanation** (`notes/*.md`). Read the note first, then paste the code.

## How the code files work

Every `.cpp` file has the same 4 parts, from top to bottom:

1. a big comment saying what it does, with a **HOW TO USE** list of the function calls,
2. (tree files only) `int n; vector<vector<int>> adj;`, meaning "your solution already has these",
3. the code between `// ===== COPY FROM HERE =====` and `// ===== COPY UNTIL HERE =====`: plain global vectors + plain functions,
4. a small example `main()` inside `#ifdef LOCAL`.

- **Paste only the part between the COPY lines** into your solution (above `main`).
- Every function starts with its topic name (`fenAdd`, `segQuery`, `dsuUnite`, `lcaDist`…), so you can paste **several snippets into the same solution** without name clashes.
- Everything is **0-based**, and every range is **inclusive** `[l, r]`, exactly like a normal `vector`. Input is often 1-based: do `l--, r--`.
- Tree snippets use the global `adj` (adjacency list) that your solution already fills.
- To run a file's example: `g++ -DLOCAL fenwick.cpp && ./a.out`.

## Which one do I need?

![Which tool do I need?](notes/images/chooser.png)

| Topic | Code | Notes | Per operation |
|---|---|---|---|
| Fenwick tree | [fenwick.cpp](code/fenwick.cpp) | [fenwick.md](notes/fenwick.md) | O(log n) |
| Segment tree | [segtree.cpp](code/segtree.cpp) | [segtree.md](notes/segtree.md) | O(log n) |
| Lazy segment tree | [lazy_segtree.cpp](code/lazy_segtree.cpp) | [lazy_segtree.md](notes/lazy_segtree.md) | O(log n) |
| Sparse table | [sparse_table.cpp](code/sparse_table.cpp) | [sparse_table.md](notes/sparse_table.md) | O(1) query, no updates |
| DSU | [dsu.cpp](code/dsu.cpp) | [dsu.md](notes/dsu.md) | ~O(1) |
| Tree basics | [tree_basics.cpp](code/tree_basics.cpp) | [tree_basics.md](notes/tree_basics.md) | O(n) once |
| LCA | [lca.cpp](code/lca.cpp) | [lca.md](notes/lca.md) | O(log n) |
| HLD | [hld.cpp](code/hld.cpp) | [hld.md](notes/hld.md) | O(log² n) per path |

All the pictures in the notes are drawn with LaTeX/TikZ: sources in [`notes/images/src/`](notes/images/src/), rebuild them with `notes/images/src/build.sh`.

**Suggested learning order:** DSU → Fenwick → Segment tree → Tree basics → Sparse table → LCA → Lazy segment tree → HLD.

## How big can n be? (≈ 10⁸ simple operations per second)

| n up to | You can afford |
|---|---|
| 10 | O(n!) |
| 20 | O(2ⁿ · n) |
| 500 | O(n³) |
| 5 000 | O(n²) |
| 2·10⁵ – 10⁶ | O(n log n) |
| 10⁷ | O(n) |

## Bugs that hit everything in this folder

- **Overflow:** 2·10⁵ values of 10⁹ add up to 2·10¹⁴ → use `long long` (the code does).
- **1-based input:** subtract 1 from every index and node you read.
- **Multiple test cases:** call the `...Init` / `...Build` function again, and `adj.assign(n, {})` so old edges disappear.
- **Disconnected graphs (forests):** one DFS only covers one tree.
