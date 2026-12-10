// =====================================================================
//  SORTING & SELECTION — custom orders, k-th smallest, counting / radix sort
//  Each block between two "=====" lines is INDEPENDENT: copy only the one you need.
//
//  BUILT-INS (no copying needed)
//    sort(a.begin(), a.end());                         // O(n log n)
//    sort(a.begin(), a.end(), greater<>());            // descending
//    sort(a.begin(), a.end(), [](auto& x, auto& y) { return x.second < y.second; });
//    stable_sort(...)                                  // equal elements keep their order
//    nth_element(a.begin(), a.begin() + k, a.end());   // a[k] = k-th smallest, O(n) average
//
//  HOW TO USE
//    sortedIndices(a);            // order of indices that sorts a (a itself unchanged)
//    kthSmallest(a, k);           // 0-based k-th smallest, O(n) average
//    countingSort(a, maxVal);     // values in [0, maxVal], O(n + maxVal)
//    radixSort(a);                // non-negative 64-bit values, O(8 n)
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ===== sortedIndices =====
// "argsort": sort the positions, compare by value. Ties keep the smaller index first.
vector<int> sortedIndices(const vector<ll>& a) {
    vector<int> idx(a.size());
    iota(idx.begin(), idx.end(), 0);
    stable_sort(idx.begin(), idx.end(), [&](int i, int j) { return a[i] < a[j]; });
    return idx;
}

// ===== kthSmallest =====
// nth_element puts the right value at position k, smaller ones before, bigger after
// (each side in no particular order). Takes a copy, so a is unchanged.
ll kthSmallest(vector<ll> a, int k) {
    nth_element(a.begin(), a.begin() + k, a.end());
    return a[k];
}

// ===== countingSort =====
// Count how often each value appears, then write the values out in order.
void countingSort(vector<int>& a, int maxVal) {
    vector<int> cnt(maxVal + 1, 0);
    for (int x : a) cnt[x]++;
    int pos = 0;
    for (int v = 0; v <= maxVal; v++) while (cnt[v]--) a[pos++] = v;
}

// ===== radixSort =====
// Stable counting sort on each byte, lowest byte first. After the last pass the numbers are
// sorted by all 8 bytes.                                                         O(8 (n + 256))
void radixSort(vector<unsigned long long>& a) {
    vector<unsigned long long> tmp(a.size());
    for (int shift = 0; shift < 64; shift += 8) {
        array<int, 257> cnt{};
        for (auto x : a) cnt[((x >> shift) & 255) + 1]++;
        for (int i = 0; i < 256; i++) cnt[i + 1] += cnt[i];
        for (auto x : a) tmp[cnt[(x >> shift) & 255]++] = x;
        a.swap(tmp);
    }
}
// =====

#ifdef LOCAL
int main() {
    vector<ll> a = {40, 10, 30, 10, 20};
    for (int i : sortedIndices(a)) cout << i << " ";               // 1 3 4 2 0
    cout << "\n" << kthSmallest(a, 2) << "\n";                     // 20
    vector<int> b = {3, 0, 2, 3, 1};
    countingSort(b, 3);
    for (int x : b) cout << x << " ";                              // 0 1 2 3 3
    cout << "\n";
    mt19937_64 rng(3);                                             // brute-force check
    vector<unsigned long long> c(1000);
    for (auto& x : c) x = rng() >> (rng() % 64);
    vector<unsigned long long> d = c;
    sort(d.begin(), d.end()); radixSort(c);
    cout << (c == d ? "brute OK" : "BAD") << "\n";
}
#endif
