// =====================================================================
//  TOPOLOGICAL SORT (Kahn's algorithm) — order tasks so every edge u -> v has u first
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//  DIRECTED graph in the usual global `adj`:  adj[u].push_back(v)  means "u before v".
//
//  HOW TO USE
//    topoSort();                  // a valid order; order.size() < n  <=>  there is a cycle
//    topoSortSmallest();          // the lexicographically smallest valid order
//    longestPathDag();            // len[v] = most edges on a path ending at v ({} if cycle)
// =====================================================================
#include <bits/stdc++.h>
using namespace std;

// --- your solution already has these (don't copy twice) ---
int n;
vector<vector<int>> adj;

// ===== topoSort =====
// indeg[v] = how many tasks must still happen before v. Tasks with indeg 0 are ready:
// do one, cross out its edges, and new tasks may become ready.             O(n + m)
vector<int> topoSort() {
    int N = adj.size();
    vector<int> indeg(N, 0), order;
    for (int v = 0; v < N; v++) for (int u : adj[v]) indeg[u]++;
    queue<int> ready;
    for (int v = 0; v < N; v++) if (indeg[v] == 0) ready.push(v);
    while (!ready.empty()) {
        int v = ready.front(); ready.pop();
        order.push_back(v);
        for (int u : adj[v]) if (--indeg[u] == 0) ready.push(u);
    }
    return order;          // nodes on a cycle never become ready, so they are missing
}

// ===== topoSortSmallest =====
// Same, but always do the SMALLEST ready task (min-heap).                O((n + m) log n)
vector<int> topoSortSmallest() {
    int N = adj.size();
    vector<int> indeg(N, 0), order;
    for (int v = 0; v < N; v++) for (int u : adj[v]) indeg[u]++;
    priority_queue<int, vector<int>, greater<int>> ready;
    for (int v = 0; v < N; v++) if (indeg[v] == 0) ready.push(v);
    while (!ready.empty()) {
        int v = ready.top(); ready.pop();
        order.push_back(v);
        for (int u : adj[v]) if (--indeg[u] == 0) ready.push(u);
    }
    return order;
}

// ===== longestPathDag =====
// DP in topological order: when v is processed, every path into v is already known.
// len[u] = max(len[u], len[v] + 1) for every edge v -> u.                 O(n + m)
vector<int> longestPathDag() {
    int N = adj.size();
    vector<int> indeg(N, 0), order;
    for (int v = 0; v < N; v++) for (int u : adj[v]) indeg[u]++;
    queue<int> ready;
    for (int v = 0; v < N; v++) if (indeg[v] == 0) ready.push(v);
    while (!ready.empty()) {
        int v = ready.front(); ready.pop();
        order.push_back(v);
        for (int u : adj[v]) if (--indeg[u] == 0) ready.push(u);
    }
    if ((int)order.size() < N) return {};            // cycle: no longest path
    vector<int> len(N, 0);
    for (int v : order) for (int u : adj[v]) len[u] = max(len[u], len[v] + 1);
    return len;
}
// =====

#ifdef LOCAL
int main() {
    n = 6;
    adj.assign(n, {});
    adj[5].push_back(2); adj[5].push_back(0); adj[4].push_back(0);
    adj[4].push_back(1); adj[2].push_back(3); adj[3].push_back(1);
    for (int v : topoSortSmallest()) cout << v << " ";   // 4 5 0 2 3 1
    cout << "\n" << longestPathDag()[1] << "\n";         // 3 (5->2->3->1)
    adj[1].push_back(5);                                 // creates a cycle
    cout << (topoSort().size() < 6) << "\n";             // 1
}
#endif
