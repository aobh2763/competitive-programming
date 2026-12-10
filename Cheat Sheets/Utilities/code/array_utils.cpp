// =====================================================================
//  ARRAY UTILITIES — the small tricks that show up everywhere
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//  Values are long long: read your array into vector<ll>.
//
//  HOW TO USE
//    compress(a);                 // a[i] -> rank among distinct values; returns sorted distinct values
//    prefixSums(a);               // P[i] = a[0] + ... + a[i-1];  sum a[l..r] = P[r+1] - P[l]
//    prefix2D(g); rectSum(P, r1, c1, r2, c2);     // rectangle sums in O(1)
//    diffAdd(d, r1, c1, r2, c2, v); diffBuild(d); // add v to many rectangles, build once
//    nextGreater(a), nextSmaller(a);  // index of the next bigger / smaller to the right (n if none)
//    prevGreater(a), prevSmaller(a);  // ... to the left (-1 if none)
//    slidingMax(a, k), slidingMin(a, k);  // max / min of every window of k
//    lisLength(a);                // longest strictly increasing subsequence
//    countInversions(a);          // pairs i < j with a[i] > a[j]
//    kadane(a);                   // max sum of a non-empty subarray
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== compress =====
// Sort + unique the values, then replace each value by its position.       O(n log n)
vector<ll> compress(vector<ll>& a) {
    vector<ll> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    for (ll& x : a) x = lower_bound(vals.begin(), vals.end(), x) - vals.begin();
    return vals;                               // original value of rank r: vals[r]
}

// ===== prefixSums =====
vector<ll> prefixSums(const vector<ll>& a) {
    vector<ll> P(a.size() + 1, 0);
    for (size_t i = 0; i < a.size(); i++) P[i + 1] = P[i] + a[i];
    return P;
}

// ===== prefix2D + rectSum =====
// P[i][j] = sum of g[0..i-1][0..j-1]. A rectangle = big - top - left + corner.  O(R*C), O(1)
vector<vector<ll>> prefix2D(const vector<vector<ll>>& g) {
    int R = g.size(), C = g[0].size();
    vector<vector<ll>> P(R + 1, vector<ll>(C + 1, 0));
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            P[i + 1][j + 1] = g[i][j] + P[i][j + 1] + P[i + 1][j] - P[i][j];
    return P;
}

ll rectSum(const vector<vector<ll>>& P, int r1, int c1, int r2, int c2) {   // inclusive corners
    return P[r2 + 1][c2 + 1] - P[r1][c2 + 1] - P[r2 + 1][c1] + P[r1][c1];
}

// ===== diffAdd + diffBuild =====
// d must be (R + 1) x (C + 1) zeros:  vector<vector<ll>> d(R + 1, vector<ll>(C + 1, 0));
// Mark the 4 corners, then a 2D prefix sum spreads v over the rectangle.     O(1), O(R*C)
void diffAdd(vector<vector<ll>>& d, int r1, int c1, int r2, int c2, ll v) {
    d[r1][c1] += v; d[r1][c2 + 1] -= v;
    d[r2 + 1][c1] -= v; d[r2 + 1][c2 + 1] += v;
}

vector<vector<ll>> diffBuild(const vector<vector<ll>>& d) {      // returns the R x C grid
    int R = d.size() - 1, C = d[0].size() - 1;
    vector<vector<ll>> g(R, vector<ll>(C, 0));
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            g[i][j] = d[i][j] + (i ? g[i - 1][j] : 0) + (j ? g[i][j - 1] : 0) - (i && j ? g[i - 1][j - 1] : 0);
    return g;
}

// ===== nextGreater, nextSmaller, prevGreater, prevSmaller =====
// Monotonic stack: keep indices whose answer is still unknown. A new element answers every
// smaller (resp. bigger) element on the stack.                                         O(n)
vector<int> nextGreater(const vector<ll>& a) {
    int N = a.size();
    vector<int> res(N, N), st;
    for (int i = 0; i < N; i++) {
        while (!st.empty() && a[st.back()] < a[i]) { res[st.back()] = i; st.pop_back(); }
        st.push_back(i);
    }
    return res;
}

vector<int> nextSmaller(const vector<ll>& a) {
    int N = a.size();
    vector<int> res(N, N), st;
    for (int i = 0; i < N; i++) {
        while (!st.empty() && a[st.back()] > a[i]) { res[st.back()] = i; st.pop_back(); }
        st.push_back(i);
    }
    return res;
}

vector<int> prevGreater(const vector<ll>& a) {
    int N = a.size();
    vector<int> res(N, -1), st;
    for (int i = 0; i < N; i++) {
        while (!st.empty() && a[st.back()] <= a[i]) st.pop_back();
        if (!st.empty()) res[i] = st.back();
        st.push_back(i);
    }
    return res;
}

vector<int> prevSmaller(const vector<ll>& a) {
    int N = a.size();
    vector<int> res(N, -1), st;
    for (int i = 0; i < N; i++) {
        while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
        if (!st.empty()) res[i] = st.back();
        st.push_back(i);
    }
    return res;
}

// ===== slidingMax + slidingMin =====
// Deque of indices with decreasing values: the front is the max of the window. An element
// that has a bigger one after it can never be the max again, so it is dropped.          O(n)
vector<ll> slidingMax(const vector<ll>& a, int k) {
    deque<int> dq;
    vector<ll> res;
    for (int i = 0; i < (int)a.size(); i++) {
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - k) dq.pop_front();
        if (i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}

vector<ll> slidingMin(const vector<ll>& a, int k) {
    deque<int> dq;
    vector<ll> res;
    for (int i = 0; i < (int)a.size(); i++) {
        while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
        dq.push_back(i);
        if (dq.front() <= i - k) dq.pop_front();
        if (i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}

// ===== lisLength =====
// tails[len-1] = smallest possible last value of an increasing subsequence of length len.
// Non-decreasing instead of strictly increasing: use upper_bound.                  O(n log n)
int lisLength(const vector<ll>& a) {
    vector<ll> tails;
    for (ll x : a) {
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x); else *it = x;
    }
    return tails.size();
}

// ===== countInversions =====
// Merge sort; when an element of the right half goes first, it is smaller than every
// element still waiting in the left half.                                         O(n log n)
ll countInversions(vector<ll> a) {
    int N = a.size();
    vector<ll> tmp(N);
    ll inv = 0;
    for (int w = 1; w < N; w *= 2)                          // bottom-up: merge blocks of size w
        for (int l = 0; l + w < N; l += 2 * w) {
            int m = l + w, r = min(l + 2 * w, N), i = l, j = m, k = l;
            while (i < m || j < r) {
                if (j == r || (i < m && a[i] <= a[j])) tmp[k++] = a[i++];
                else { tmp[k++] = a[j++]; inv += m - i; }
            }
            copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
        }
    return inv;
}

// ===== kadane =====
// cur = best sum of a subarray ending here: either extend the previous one or start fresh. O(n)
ll kadane(const vector<ll>& a) {
    ll best = a[0], cur = a[0];
    for (size_t i = 1; i < a.size(); i++) {
        cur = max(a[i], cur + a[i]);
        best = max(best, cur);
    }
    return best;
}
// =====

#ifdef LOCAL
int main() {
    vector<ll> a = {50, 10, 50, 30};
    vector<ll> vals = compress(a);
    for (ll x : a) cout << x << " ";                             // 2 0 2 1
    cout << "| " << vals.size() << "\n";                         // 3
    vector<ll> P = prefixSums({1, 2, 3, 4});
    cout << P[3] - P[1] << "\n";                                 // 5
    auto P2 = prefix2D({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}});
    cout << rectSum(P2, 1, 1, 2, 2) << "\n";                     // 28
    vector<vector<ll>> d(4, vector<ll>(4, 0));
    diffAdd(d, 0, 0, 1, 1, 5);
    auto g = diffBuild(d);
    cout << g[1][1] << g[2][2] << "\n";                          // 50
    vector<ll> b = {2, 1, 5, 3, 4};
    cout << nextGreater(b)[1] << prevSmaller(b)[3] << prevGreater(b)[4] << nextSmaller(b)[2] << "\n";   // 2123
    for (ll x : slidingMax({1, 3, -1, -3, 5, 3, 6, 7}, 3)) cout << x << " ";   // 3 3 5 5 6 7
    cout << "\n";
    for (ll x : slidingMin({1, 3, -1, -3, 5, 3, 6, 7}, 3)) cout << x << " ";   // -1 -3 -3 -3 3 3
    cout << "\n" << lisLength({10, 9, 2, 5, 3, 7, 101, 18}) << "\n";          // 4
    cout << countInversions({3, 1, 2}) << " " << kadane({-2, 1, -3, 4, -1, 2, 1, -5, 4}) << "\n";  // 2 6
    mt19937 rng(7);                                                           // brute-force check
    for (int it = 0; it < 500; it++) {
        vector<ll> c(rng() % 30 + 1);
        for (ll& x : c) x = rng() % 6;
        ll slow = 0;
        for (size_t i = 0; i < c.size(); i++) for (size_t j = i + 1; j < c.size(); j++) slow += c[i] > c[j];
        vector<int> ng = nextGreater(c), ps = prevSmaller(c);
        for (int i = 0; i < (int)c.size(); i++) {
            int j = i + 1; while (j < (int)c.size() && c[j] <= c[i]) j++;
            int k = i - 1; while (k >= 0 && c[k] >= c[i]) k--;
            if (ng[i] != j || ps[i] != k) { cout << "BAD stack\n"; return 0; }
        }
        if (slow != countInversions(c)) { cout << "BAD inv\n"; return 0; }
    }
    cout << "brute OK\n";
}
#endif
