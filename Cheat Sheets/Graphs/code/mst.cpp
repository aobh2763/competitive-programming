// =====================================================================
//  MST — Minimum Spanning Tree (Kruskal)
//  Connect all n nodes using a subset of the edges with the smallest total weight.
//
//  HOW TO USE
//    vector<Edge> edges;  edges.push_back({u, v, w});       // undirected edges
//    auto [cost, used] = kruskal(n, edges);
//      cost = total weight of the chosen edges
//      used = indices (into edges) of the chosen edges
//      used.size() == n - 1  <=>  the graph is connected (otherwise: a spanning FOREST)
//
//  O(m log m). Has its own tiny DSU (mstFind), so it does not clash with dsu.cpp.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// --- your solution probably already has this (don't copy twice) ---
struct Edge { int u, v; ll w; };

// ======================= COPY FROM HERE =======================
vector<int> mstParent;

int mstFind(int v) {
    while (mstParent[v] != v) v = mstParent[v] = mstParent[mstParent[v]];
    return v;
}

// Take edges from cheapest to most expensive; keep an edge only if it joins two groups
// that are not connected yet (otherwise it would close a cycle).
pair<ll, vector<int>> kruskal(int N, const vector<Edge>& edges) {
    vector<int> idx(edges.size());
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int a, int b) { return edges[a].w < edges[b].w; });
    mstParent.resize(N);
    iota(mstParent.begin(), mstParent.end(), 0);
    ll cost = 0;
    vector<int> used;
    for (int i : idx) {
        int a = mstFind(edges[i].u), b = mstFind(edges[i].v);
        if (a == b) continue;                       // already connected: skip
        mstParent[a] = b;
        cost += edges[i].w;
        used.push_back(i);
    }
    return {cost, used};
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    vector<Edge> edges = {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}};
    auto [cost, used] = kruskal(4, edges);
    cout << cost << " " << used.size() << "\n";      // 8 3
    for (int i : used) cout << i << " ";             // 1 2 3
    cout << "\n";
}
#endif
