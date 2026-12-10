// =====================================================================
//  BRIDGES & ARTICULATION POINTS (cut vertices), UNDIRECTED graphs
//  bridge            = an edge whose removal splits its component
//  articulation point = a node whose removal splits its component
//
//  HOW TO USE
//    brInit(n);                   // n nodes, no edges
//    brAddEdge(u, v);             // edges get ids 0, 1, 2, ... in the order you add them
//    brRun();
//    isBridge[id];                // is edge number id a bridge?
//    isCut[v];                    // is node v an articulation point?
//
//  Parallel edges are handled (two edges between the same pair are NOT bridges).
//  O(n + m), no recursion.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;

// ======================= COPY FROM HERE =======================
vector<vector<pair<int, int>>> brAdj;   // brAdj[v] = {(neighbour, edge id)}
int brEdges;
vector<char> isBridge, isCut;

void brInit(int N) { brAdj.assign(N, {}); brEdges = 0; }

void brAddEdge(int u, int v) {
    brAdj[u].push_back({v, brEdges});
    brAdj[v].push_back({u, brEdges});
    brEdges++;
}

// DFS numbers every node with tin (discovery time).
// low[v] = smallest tin that v's subtree can reach using ONE edge that is not a tree edge.
//   tree edge p - v is a bridge   iff low[v] >  tin[p]   (v's subtree cannot climb above v)
//   p (not root) is a cut vertex  iff low[v] >= tin[p]   for some child v
//   the root is a cut vertex      iff it has 2 or more DFS children
void brRun() {
    int N = brAdj.size();
    isBridge.assign(brEdges, 0);
    isCut.assign(N, 0);
    vector<int> tin(N, -1), low(N, 0), it(N, 0), parentEdge(N, -1);
    int timer = 0;
    for (int s = 0; s < N; s++) {
        if (tin[s] != -1) continue;
        int rootChildren = 0;
        vector<int> st = {s};
        tin[s] = low[s] = timer++;
        while (!st.empty()) {
            int v = st.back();
            if (it[v] < (int)brAdj[v].size()) {
                auto [u, id] = brAdj[v][it[v]++];
                if (id == parentEdge[v]) continue;          // don't go back on the same edge
                if (tin[u] != -1) low[v] = min(low[v], tin[u]);   // back edge
                else {                                       // tree edge: go down
                    parentEdge[u] = id;
                    tin[u] = low[u] = timer++;
                    st.push_back(u);
                }
            } else {                                         // v is finished
                st.pop_back();
                if (st.empty()) break;
                int p = st.back();
                low[p] = min(low[p], low[v]);
                if (low[v] > tin[p]) isBridge[parentEdge[v]] = 1;
                if (p == s) rootChildren++;
                else if (low[v] >= tin[p]) isCut[p] = 1;
            }
        }
        if (rootChildren >= 2) isCut[s] = 1;
    }
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    // triangle 0-1-2, edge 2-3, triangle 3-4-5
    brInit(6);
    brAddEdge(0, 1); brAddEdge(1, 2); brAddEdge(2, 0);
    brAddEdge(2, 3);                                         // edge id 3
    brAddEdge(3, 4); brAddEdge(4, 5); brAddEdge(5, 3);
    brRun();
    for (int id = 0; id < brEdges; id++) if (isBridge[id]) cout << id << " ";   // 3
    cout << "\n" << (int)isCut[2] << (int)isCut[3] << (int)isCut[0] << "\n";    // 110
    brAddEdge(2, 3);                                         // a parallel edge
    brRun();
    cout << (int)isBridge[3] << "\n";                        // 0
}
#endif
