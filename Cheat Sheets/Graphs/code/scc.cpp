// =====================================================================
//  SCC — Strongly Connected Components (Kosaraju), DIRECTED graphs
//  An SCC is a group of nodes where every node can reach every other one.
//  Squeezing each SCC into one node gives a graph WITHOUT cycles (a DAG).
//  Nodes 0..n-1, usual global `adj` (adj[u].push_back(v) = edge u -> v).
//
//  HOW TO USE
//    int cnt = sccRun();          // number of SCCs; sccId[v] = SCC of v (0..cnt-1)
//    sccCondense();               // the DAG between SCCs (no duplicate edges)
//
//  sccId is in TOPOLOGICAL order: every edge between two SCCs goes from a SMALLER id to a
//  LARGER id. So "for id = 0..cnt-1" visits sources first, "cnt-1..0" visits sinks first.
//  O(n + m), no recursion.
// =====================================================================
#include <bits/stdc++.h>
using namespace std;

// --- your solution already has these (don't copy twice) ---
int n;
vector<vector<int>> adj;

// ======================= COPY FROM HERE =======================
vector<int> sccId;

int sccRun() {
    int N = adj.size();
    // Pass 1: DFS on the graph, list nodes in the order they FINISH.
    vector<int> finished, it(N, 0);
    vector<char> seen(N, 0);
    for (int s = 0; s < N; s++) {
        if (seen[s]) continue;
        vector<int> st = {s};
        seen[s] = 1;
        while (!st.empty()) {
            int v = st.back();
            if (it[v] < (int)adj[v].size()) {
                int u = adj[v][it[v]++];
                if (!seen[u]) { seen[u] = 1; st.push_back(u); }
            } else {
                finished.push_back(v);              // all of v's descendants are done
                st.pop_back();
            }
        }
    }
    // Pass 2: on the REVERSED graph, start from the last finished node. Everything it
    // reaches backwards (and is not taken yet) is exactly its SCC.
    vector<vector<int>> radj(N);
    for (int v = 0; v < N; v++) for (int u : adj[v]) radj[u].push_back(v);
    sccId.assign(N, -1);
    int cnt = 0;
    for (int i = N - 1; i >= 0; i--) {
        int s = finished[i];
        if (sccId[s] != -1) continue;
        vector<int> st = {s};
        sccId[s] = cnt;
        while (!st.empty()) {
            int v = st.back(); st.pop_back();
            for (int u : radj[v]) if (sccId[u] == -1) { sccId[u] = cnt; st.push_back(u); }
        }
        cnt++;
    }
    return cnt;
}

// The DAG between SCCs: node = SCC id, edges deduplicated, no self loops. Call after sccRun.
vector<vector<int>> sccCondense() {
    int cnt = *max_element(sccId.begin(), sccId.end()) + 1;
    vector<vector<int>> dag(cnt);
    for (int v = 0; v < (int)adj.size(); v++)
        for (int u : adj[v]) if (sccId[v] != sccId[u]) dag[sccId[v]].push_back(sccId[u]);
    for (auto& out : dag) { sort(out.begin(), out.end()); out.erase(unique(out.begin(), out.end()), out.end()); }
    return dag;
}
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    n = 6;
    adj.assign(n, {});
    adj[0].push_back(1); adj[1].push_back(2); adj[2].push_back(0);   // SCC {0,1,2}
    adj[2].push_back(3); adj[3].push_back(4); adj[4].push_back(3);   // SCC {3,4}
    adj[4].push_back(5);                                             // SCC {5}
    cout << sccRun() << "\n";                                        // 3
    cout << (sccId[0] == sccId[2]) << (sccId[3] == sccId[4]) << (sccId[0] == sccId[3]) << "\n"; // 110
    cout << (sccId[0] < sccId[3]) << (sccId[3] < sccId[5]) << "\n";  // 11 (edges go small -> large)
    cout << sccCondense()[sccId[0]].size() << "\n";                  // 1
}
#endif
