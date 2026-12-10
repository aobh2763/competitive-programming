// =====================================================================
//  GRAPH TRAVERSAL — BFS, path, components, bipartite check, grid BFS
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//  Nodes are 0..n-1, uses the usual global `adj` (adjacency lists).
//
//  HOW TO USE
//    graphBfs(src);               // dist[v] = fewest edges src -> v (-1 = unreachable)
//    bfsPath(t);                  //   ...and the path src -> t (call graphBfs first)
//    findComponents();            // compId[v] = group of v, returns the number of groups
//    isBipartite();               // can the nodes be 2-coloured? colors in bipColor
//    gridBfs(g, sr, sc);          // fewest steps on a grid of '.' and '#'
//
//  BFS = "fewest edges". If edges have different weights, use dijkstra.cpp instead.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;

// --- your solution already has these (don't copy twice) ---
int n;
vector<vector<int>> adj;

// ===== graphBfs + bfsPath =====
// Visit nodes in rings: first src, then everything 1 edge away, then 2 edges away...
// The first time a node is reached is through a shortest path.          O(n + m)
vector<int> bfsParent;   // bfsParent[v] = the node we came from (-1 for src / unreached)
int bfsSource;

vector<int> graphBfs(int src) {
    int N = adj.size();
    vector<int> dist(N, -1);
    bfsParent.assign(N, -1);
    bfsSource = src;
    queue<int> q;
    dist[src] = 0;
    q.push(src);
    while (!q.empty()) {
        int v = q.front(); q.pop();
        for (int u : adj[v])
            if (dist[u] == -1) {            // first visit = shortest
                dist[u] = dist[v] + 1;
                bfsParent[u] = v;
                q.push(u);
            }
    }
    return dist;
}

// The path src -> t found by the last graphBfs. Empty if t was not reached.
vector<int> bfsPath(int t) {
    vector<int> path;
    if (t != bfsSource && bfsParent[t] == -1) return path;     // not reached
    for (int v = t; v != -1; v = bfsParent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}

// ===== findComponents =====
// compId[v] = id of v's connected group (0, 1, 2, ...). Undirected graphs.   O(n + m)
vector<int> compId;

int findComponents() {
    int N = adj.size(), cnt = 0;
    compId.assign(N, -1);
    for (int s = 0; s < N; s++) {
        if (compId[s] != -1) continue;
        vector<int> st = {s};              // explicit stack: no recursion
        compId[s] = cnt;
        while (!st.empty()) {
            int v = st.back(); st.pop_back();
            for (int u : adj[v])
                if (compId[u] == -1) { compId[u] = cnt; st.push_back(u); }
        }
        cnt++;
    }
    return cnt;
}

// ===== isBipartite =====
// Colour every node 0 or 1 so that every edge joins different colours.
// Impossible exactly when the graph has a cycle of odd length.             O(n + m)
vector<int> bipColor;    // bipColor[v] = 0 or 1 (valid only if isBipartite() returned true)

bool isBipartite() {
    int N = adj.size();
    bipColor.assign(N, -1);
    for (int s = 0; s < N; s++) {
        if (bipColor[s] != -1) continue;
        queue<int> q;
        q.push(s); bipColor[s] = 0;
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int u : adj[v]) {
                if (bipColor[u] == -1) { bipColor[u] = bipColor[v] ^ 1; q.push(u); }
                else if (bipColor[u] == bipColor[v]) return false;   // same colour on an edge
            }
        }
    }
    return true;
}

// ===== gridBfs =====
// BFS on a grid from (sr, sc). '#' = wall, anything else = free. 4 directions.
// Returns d[r][c] = fewest steps, -1 = unreachable.                         O(R * C)
vector<vector<int>> gridBfs(const vector<string>& g, int sr, int sc) {
    int R = g.size(), C = g[0].size();
    const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
    vector<vector<int>> d(R, vector<int>(C, -1));
    queue<pair<int, int>> q;
    d[sr][sc] = 0;
    q.push({sr, sc});
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nc < 0 || nr >= R || nc >= C) continue;   // outside
            if (g[nr][nc] == '#' || d[nr][nc] != -1) continue;      // wall / seen
            d[nr][nc] = d[r][c] + 1;
            q.push({nr, nc});
        }
    }
    return d;
}
// =====

#ifdef LOCAL
int main() {
    n = 6;
    adj.assign(n, {});
    auto addEdge = [](int a, int b) { adj[a].push_back(b); adj[b].push_back(a); };
    addEdge(0, 1); addEdge(1, 2); addEdge(0, 3); addEdge(3, 2); addEdge(4, 5);
    vector<int> d = graphBfs(0);
    cout << d[2] << " " << d[4] << "\n";                 // 2 -1
    for (int v : bfsPath(2)) cout << v << " ";           // 0 1 2
    cout << bfsPath(4).size() << " ";                    // 0
    cout << "\n" << findComponents() << "\n";            // 2
    cout << isBipartite() << "\n";                       // 1 (the cycle 0-1-2-3 is even)
    vector<string> grid = {"..#", ".#.", "..."};
    cout << gridBfs(grid, 0, 0)[2][2] << "\n";           // 4
}
#endif
