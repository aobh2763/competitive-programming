// =====================================================================
//  HEAVY-LIGHT DECOMPOSITION (HLD)
//  Turns "the path u -> v in a tree" into at most ~2 log n RANGES of an
//  array. You then run any range structure (Fenwick, segment tree, lazy
//  segment tree) on those ranges.  Nodes 0..n-1, global `adj`.
//
//  HOW TO USE  (after filling adj)
//    hldBuild(root);
//    hldPos[v]                       // v's index in the "flattened" array
//    hldPathRanges(u, v);            // vector of {l, r} ranges covering path u-v
//    hldPathRanges(u, v, true);      //   ...same, but WITHOUT the LCA node
//                                    //   (use this when values live on edges)
//    hldSubtreeRange(v);             // {l, r} covering v's whole subtree
//    hldLca(u, v);                   // lowest common ancestor
//
//  Typical pattern (node values, path sum, with the segtree.cpp snippet):
//    vector<ll> flat(n); for v: flat[hldPos[v]] = val[v]; segBuild(flat);
//    update node v:  segSet(hldPos[v], x);
//    path sum u-v :  ll s = 0; for (auto [l, r] : hldPathRanges(u, v)) s += segQuery(l, r);
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// --- your solution already has these (don't copy twice) ---
int n;
vector<vector<int>> adj;

// ======================= COPY FROM HERE =======================
vector<int> hldParent, hldDepth, hldSize, hldHeavy, hldHead, hldPos;
int hldTimer;

// Pass 1: sizes, and the "heavy" child = the child with the biggest subtree.
void hldDfsSize(int v, int p) {
    hldParent[v] = p;
    hldSize[v] = 1;
    hldHeavy[v] = -1;
    for (int u : adj[v]) {
        if (u == p) continue;
        hldDepth[u] = hldDepth[v] + 1;
        hldDfsSize(u, v);
        hldSize[v] += hldSize[u];
        if (hldHeavy[v] == -1 || hldSize[u] > hldSize[hldHeavy[v]]) hldHeavy[v] = u;
    }
}

// Pass 2: number the nodes. Visit the heavy child FIRST so every chain gets
// consecutive numbers. head = top node of the chain v belongs to.
void hldDfsNumber(int v, int head) {
    hldHead[v] = head;
    hldPos[v] = hldTimer++;
    if (hldHeavy[v] != -1) hldDfsNumber(hldHeavy[v], head);        // same chain
    for (int u : adj[v])
        if (u != hldParent[v] && u != hldHeavy[v]) hldDfsNumber(u, u); // new chain
}

void hldBuild(int root) {
    int N = adj.size();
    hldParent.assign(N, -1); hldDepth.assign(N, 0); hldSize.assign(N, 0);
    hldHeavy.assign(N, -1); hldHead.assign(N, 0); hldPos.assign(N, 0);
    hldTimer = 0;
    hldDfsSize(root, -1);
    hldDfsNumber(root, root);
}

vector<pair<int, int>> hldPathRanges(int u, int v, bool skipLca = false) {
    vector<pair<int, int>> ranges;
    while (hldHead[u] != hldHead[v]) {
        // move the one whose chain-top is DEEPER: take its whole chain piece
        if (hldDepth[hldHead[u]] < hldDepth[hldHead[v]]) swap(u, v);
        ranges.push_back({hldPos[hldHead[u]], hldPos[u]});
        u = hldParent[hldHead[u]];
    }
    // now on the same chain: the higher one is the LCA
    if (hldDepth[u] > hldDepth[v]) swap(u, v);
    int l = hldPos[u] + (skipLca ? 1 : 0);
    if (l <= hldPos[v]) ranges.push_back({l, hldPos[v]});
    return ranges;
}

pair<int, int> hldSubtreeRange(int v) { return {hldPos[v], hldPos[v] + hldSize[v] - 1}; }

int hldLca(int u, int v) {
    while (hldHead[u] != hldHead[v]) {
        if (hldDepth[hldHead[u]] < hldDepth[hldHead[v]]) swap(u, v);
        u = hldParent[hldHead[u]];
    }
    return hldDepth[u] < hldDepth[v] ? u : v;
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
    vector<ll> val = {1, 2, 3, 4, 5, 6};

    hldBuild(0);
    // Plain array as the "range structure" to keep the demo tiny.
    // In a real problem this would be a segment tree / Fenwick.
    vector<ll> flat(n);
    for (int v = 0; v < n; v++) flat[hldPos[v]] = val[v];
    auto pathSum = [&](int u, int v) {
        ll s = 0;
        for (auto [l, r] : hldPathRanges(u, v))
            for (int i = l; i <= r; i++) s += flat[i];
        return s;
    };

    cout << pathSum(3, 5) << "\n";       // 4 + 2 + 5 + 6 = 17
    auto [l, r] = hldSubtreeRange(1);
    ll sub = 0; for (int i = l; i <= r; i++) sub += flat[i];
    cout << sub << "\n";                 // 2 + 4 + 5 + 6 = 17
    flat[hldPos[4]] = 100;
    cout << pathSum(3, 5) << "\n";       // 4 + 2 + 100 + 6 = 112
    cout << hldLca(3, 5) << "\n";        // 1
}
#endif
