// =====================================================================
//  BELLMAN-FORD — shortest paths when weights can be NEGATIVE
//  Also finds which nodes are affected by a negative cycle.
//
//  HOW TO USE
//    vector<Edge> edges;  edges.push_back({u, v, w});      // DIRECTED edge u -> v
//    vector<ll> d = bellmanFord(n, edges, src);
//      d[v] == INF   : v cannot be reached
//      d[v] == -INF  : a negative cycle can make the path to v as cheap as you want
//      otherwise     : the cheapest cost src -> v
//
//  O(n * m). Fine up to n * m ~ 1e7–1e8.
//  An UNDIRECTED negative edge is a negative cycle by itself (go back and forth).
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// --- your solution probably already has these (don't copy twice) ---
const ll INF = LLONG_MAX / 4;
struct Edge { int u, v; ll w; };

// ======================= COPY FROM HERE =======================
// Round 1..n-1: try every edge ("relax"): if going through it is cheaper, take it.
// A shortest path has at most n-1 edges, so n-1 rounds are enough... unless there is a
// negative cycle. Then n more rounds: whatever still improves is behind a negative cycle.
vector<ll> bellmanFord(int N, const vector<Edge>& edges, int src) {
    vector<ll> d(N, INF);
    d[src] = 0;
    for (int round = 0; round < N - 1; round++) {
        bool changed = false;
        for (auto& e : edges)
            if (d[e.u] < INF && d[e.u] + e.w < d[e.v]) { d[e.v] = d[e.u] + e.w; changed = true; }
        if (!changed) return d;             // nothing moves: done early, no negative cycle
    }
    for (int round = 0; round < N; round++)  // spread -INF to everything a cycle can reach
        for (auto& e : edges) {
            if (d[e.u] == INF) continue;
            if (d[e.u] == -INF || d[e.u] + e.w < d[e.v]) d[e.v] = -INF;
        }
    return d;
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    vector<Edge> edges = {{0, 1, 4}, {0, 2, 5}, {1, 2, -3}, {2, 3, 2}};
    vector<ll> d = bellmanFord(5, edges, 0);
    cout << d[3] << " " << (d[4] == INF) << "\n";             // 3 1
    edges.push_back({3, 1, -1});                               // cycle 1->2->3->1 costs -2
    d = bellmanFord(5, edges, 0);
    cout << (d[3] == -INF) << " " << (d[0] == 0) << "\n";     // 1 1
}
#endif
