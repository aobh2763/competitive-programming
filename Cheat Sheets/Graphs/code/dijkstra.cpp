// =====================================================================
//  DIJKSTRA (weights >= 0) and 0-1 BFS (weights 0 or 1)
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//  Nodes are 0..n-1. Weighted adjacency: wadj[v] = list of {neighbour, weight}.
//
//  HOW TO USE
//    wadj.assign(n, {});
//    wadj[u].push_back({v, w}); wadj[v].push_back({u, w});   // undirected edge
//    dijkstra(src);               // dist[v] = cheapest cost src -> v (INF = unreachable)
//    dijkstraPath(t);             //   ...and the path src -> t (call dijkstra first)
//    zeroOneBfs(src);             // same answer when every weight is 0 or 1, faster
//
//  NEVER use Dijkstra with negative weights (use bellman_ford.cpp).
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// --- your solution probably already has these (don't copy twice) ---
const ll INF = LLONG_MAX / 4;            // INF + w does not overflow
vector<vector<pair<int, ll>>> wadj;      // wadj[v] = {(neighbour, weight)}

// ===== dijkstra + dijkstraPath =====
// Always finish the unfinished node with the smallest distance: its distance can no longer
// improve (all weights are >= 0). A min-heap finds that node. Old heap entries are skipped
// ("lazy deletion").                                                  O((n + m) log n)
vector<int> dijParent;   // dijParent[v] = previous node on the best path (-1 = none)
int dijSource;

vector<ll> dijkstra(int src) {
    int N = wadj.size();
    vector<ll> dist(N, INF);
    dijParent.assign(N, -1);
    dijSource = src;
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;   // {dist, node}, smallest first
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [dv, v] = pq.top(); pq.pop();
        if (dv > dist[v]) continue;                 // outdated entry, v was already finished
        for (auto [u, w] : wadj[v])
            if (dv + w < dist[u]) {                 // found a cheaper way to u
                dist[u] = dv + w;
                dijParent[u] = v;
                pq.push({dist[u], u});
            }
    }
    return dist;
}

// The best path src -> t found by the last dijkstra call. Empty if t was not reached.
vector<int> dijkstraPath(int t) {
    vector<int> path;
    if (t != dijSource && dijParent[t] == -1) return path;
    for (int v = t; v != -1; v = dijParent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}

// ===== zeroOneBfs =====
// Every weight is 0 or 1: a deque replaces the heap. A 0-edge does not move you farther,
// so the node goes to the FRONT; a 1-edge goes to the BACK.            O(n + m)
vector<ll> zeroOneBfs(int src) {
    int N = wadj.size();
    vector<ll> dist(N, INF);
    deque<int> dq;
    dist[src] = 0;
    dq.push_back(src);
    while (!dq.empty()) {
        int v = dq.front(); dq.pop_front();
        for (auto [u, w] : wadj[v])
            if (dist[v] + w < dist[u]) {
                dist[u] = dist[v] + w;
                if (w == 0) dq.push_front(u); else dq.push_back(u);
            }
    }
    return dist;
}
// =====

#ifdef LOCAL
int main() {
    int N = 5;
    wadj.assign(N, {});
    auto addEdge = [](int a, int b, ll w) { wadj[a].push_back({b, w}); wadj[b].push_back({a, w}); };
    addEdge(0, 1, 4); addEdge(0, 2, 1); addEdge(2, 1, 2); addEdge(1, 3, 5); addEdge(2, 3, 8);
    vector<ll> d = dijkstra(0);
    cout << d[3] << " " << (d[4] == INF) << "\n";              // 8 1
    for (int v : dijkstraPath(3)) cout << v << " ";            // 0 2 1 3
    cout << "\n";
    wadj.assign(4, {});
    addEdge(0, 1, 1); addEdge(1, 2, 0); addEdge(0, 2, 1); addEdge(2, 3, 1);
    cout << zeroOneBfs(0)[3] << "\n";                          // 2
}
#endif
