// =====================================================================
//  LCA (Lowest Common Ancestor) with BINARY LIFTING
//  Build O(n log n), each query O(log n). Nodes 0..n-1, global `adj`.
//
//  HOW TO USE  (after filling adj)
//    lcaBuild(root);
//    lca(u, v);               // lowest common ancestor
//    lcaDist(u, v);           // number of edges on the path u - v
//    kthAncestor(v, k);       // go k steps up from v  (-1 if past the root)
//    lcaDepth[v]              // depth of v (root = 0)
// =====================================================================
#include <bits/stdc++.h>
using namespace std;

// --- your solution already has these (don't copy twice) ---
int n;
vector<vector<int>> adj;

// ======================= COPY FROM HERE =======================
const int LCA_LOG = 20;                 // 2^20 > 10^6, enough for any tree size
vector<array<int, LCA_LOG>> up;         // up[v][j] = ancestor 2^j steps above v
vector<int> lcaDepth;               // (the root is its own parent, so jumps "stick" at the root)

void lcaDfs(int v, int p) {
    up[v][0] = p;
    for (int j = 1; j < LCA_LOG; j++)
        up[v][j] = up[up[v][j - 1]][j - 1];   // 2^j up = 2^(j-1) up, twice
    for (int u : adj[v]) {
        if (u == p) continue;
        lcaDepth[u] = lcaDepth[v] + 1;
        lcaDfs(u, v);
    }
}

void lcaBuild(int root) {
    up.assign(adj.size(), {});
    lcaDepth.assign(adj.size(), 0);
    lcaDfs(root, root);
}

int kthAncestor(int v, int k) {
    if (k > lcaDepth[v]) return -1;
    for (int j = 0; j < LCA_LOG; j++)
        if (k >> j & 1) v = up[v][j];          // k = sum of powers of two
    return v;
}

int lca(int u, int v) {
    if (lcaDepth[u] < lcaDepth[v]) swap(u, v);
    u = kthAncestor(u, lcaDepth[u] - lcaDepth[v]);   // step 1: same depth
    if (u == v) return u;
    for (int j = LCA_LOG - 1; j >= 0; j--)               // step 2: climb together,
        if (up[u][j] != up[v][j]) {                  // biggest jumps first,
            u = up[u][j];                            // as long as they stay
            v = up[v][j];                            // DIFFERENT
        }
    return up[u][0];                                 // now they are siblings
}

int lcaDist(int u, int v) {
    return lcaDepth[u] + lcaDepth[v] - 2 * lcaDepth[lca(u, v)];
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    //  The tree used in this example (root 0):
    //    0 ── 1 ── 3
    //    │    └─── 4 ── 5
    //    └── 2
    n = 6;
    adj.assign(n, {});
    int edges[5][2] = {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {4, 5}};
    for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }

    lcaBuild(0);
    cout << lca(3, 5) << "\n";          // 1
    cout << lca(2, 5) << "\n";          // 0
    cout << lcaDist(3, 5) << "\n";      // 3   (3-1-4-5)
    cout << kthAncestor(5, 2) << "\n";  // 1
    cout << kthAncestor(5, 9) << "\n";  // -1
}
#endif
