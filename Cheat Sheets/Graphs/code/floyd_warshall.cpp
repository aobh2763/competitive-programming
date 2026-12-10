// =====================================================================
//  FLOYD-WARSHALL — shortest distance between EVERY pair of nodes
//  O(n^3) time, O(n^2) memory: n <= ~400-500. Negative edges are fine.
//
//  HOW TO USE
//    fwInit(n);                   // no edges yet, fwDist[i][i] = 0
//    fwAddEdge(u, v, w);          // undirected (fwAddEdge(u, v, w, true) = u -> v only)
//    fwRun();
//    fwDist[u][v];                // cheapest cost u -> v (INF = unreachable)
//    fwPath(u, v);                // the nodes on that path
//    fwHasNegativeCycle();        // true if some node reaches itself with cost < 0
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// --- your solution probably already has this (don't copy twice) ---
const ll INF = LLONG_MAX / 4;

// ======================= COPY FROM HERE =======================
vector<vector<ll>> fwDist;
vector<vector<int>> fwNext;      // fwNext[i][j] = the first step on the best path i -> j

void fwInit(int N) {
    fwDist.assign(N, vector<ll>(N, INF));
    fwNext.assign(N, vector<int>(N, -1));
    for (int i = 0; i < N; i++) { fwDist[i][i] = 0; fwNext[i][i] = i; }
}

void fwAddEdge(int u, int v, ll w, bool directed = false) {
    if (w < fwDist[u][v]) { fwDist[u][v] = w; fwNext[u][v] = v; }      // keep the cheapest
    if (!directed && w < fwDist[v][u]) { fwDist[v][u] = w; fwNext[v][u] = u; }
}

// After step k, fwDist[i][j] = best path that only uses nodes 0..k in the middle.
// Step k asks: is going i -> k -> j better?   k MUST be the outer loop.
void fwRun() {
    int N = fwDist.size();
    for (int k = 0; k < N; k++)
        for (int i = 0; i < N; i++) {
            if (fwDist[i][k] == INF) continue;
            for (int j = 0; j < N; j++) {
                if (fwDist[k][j] == INF) continue;
                if (fwDist[i][k] + fwDist[k][j] < fwDist[i][j]) {
                    fwDist[i][j] = fwDist[i][k] + fwDist[k][j];
                    fwNext[i][j] = fwNext[i][k];
                }
            }
        }
}

bool fwHasNegativeCycle() {
    for (int i = 0; i < (int)fwDist.size(); i++) if (fwDist[i][i] < 0) return true;
    return false;
}

// Path u -> v (empty if unreachable). Only meaningful without negative cycles.
vector<int> fwPath(int u, int v) {
    vector<int> path;
    if (fwDist[u][v] == INF) return path;
    for (; u != v; u = fwNext[u][v]) path.push_back(u);
    path.push_back(v);
    return path;
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    fwInit(4);
    fwAddEdge(0, 1, 3, true); fwAddEdge(1, 2, 1, true);
    fwAddEdge(0, 2, 7, true); fwAddEdge(2, 3, 2, true);
    fwRun();
    cout << fwDist[0][3] << "\n";                       // 6
    for (int v : fwPath(0, 3)) cout << v << " ";        // 0 1 2 3
    cout << "\n" << fwHasNegativeCycle() << "\n";       // 0
}
#endif
