// =====================================================================
//  TREE BASICS — parent, depth, subtree size, Euler tour, diameter
//  All O(n). Nodes are 0..n-1. Uses the usual global `adj` list.
//
//  HOW TO USE  (after filling adj)
//    treeDfs(root);           // fills parent, depth, subSize, tin, tout, order
//      parent[v]              //   -1 for the root
//      depth[v]               //   root has depth 0
//      subSize[v]             //   number of nodes in v's subtree (v included)
//      tin[v], tout[v]        //   v's subtree = positions tin[v] .. tout[v]
//      order[p]               //   the node visited p-th   (order[tin[v]] == v)
//    isAncestor(u, v);        // is u above v (or u == v)?        O(1)
//    bfsDist(src);            // vector of distances (in edges) from src
//    treeDiameter();          // longest path length in edges
// =====================================================================
#include <bits/stdc++.h>
using namespace std;

// --- your solution already has these (don't copy twice) ---
int n;
vector<vector<int>> adj;   // adj[v] = neighbours of v

// ======================= COPY FROM HERE =======================
vector<int> parent, depth, subSize, tin, tout, order;

void treeDfsRec(int v, int p) {
    parent[v] = p;
    tin[v] = order.size();          // I am the tin[v]-th node visited
    order.push_back(v);
    subSize[v] = 1;
    for (int u : adj[v]) {
        if (u == p) continue;       // don't walk back up
        depth[u] = depth[v] + 1;
        treeDfsRec(u, v);
        subSize[v] += subSize[u];
    }
    tout[v] = order.size() - 1;     // last position used by my subtree
}

void treeDfs(int root) {
    int N = adj.size();
    parent.assign(N, -1); depth.assign(N, 0); subSize.assign(N, 0);
    tin.assign(N, 0); tout.assign(N, 0); order.clear();
    treeDfsRec(root, -1);
}

bool isAncestor(int u, int v) { return tin[u] <= tin[v] && tout[v] <= tout[u]; }

vector<int> bfsDist(int src) {
    vector<int> d(adj.size(), -1);
    queue<int> q;
    d[src] = 0; q.push(src);
    while (!q.empty()) {
        int v = q.front(); q.pop();
        for (int u : adj[v]) if (d[u] == -1) { d[u] = d[v] + 1; q.push(u); }
    }
    return d;
}

// Trick: the farthest node from ANY node is one end of a diameter.
int treeDiameter() {
    vector<int> d = bfsDist(0);
    int a = max_element(d.begin(), d.end()) - d.begin();    // one end
    vector<int> d2 = bfsDist(a);
    return *max_element(d2.begin(), d2.end());              // distance to other end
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

    treeDfs(0);
    cout << subSize[1] << "\n";          // 4  (1,3,4,5)
    cout << depth[5] << "\n";            // 3
    cout << isAncestor(1, 5) << "\n";    // 1
    cout << treeDiameter() << "\n";      // 4  (2-0-1-4-5)
}
#endif
