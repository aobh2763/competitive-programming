// Slow but obviously correct solution for the example problem: try every subarray. O(n^3)
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n; cin >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    ll best = LLONG_MIN;
    for (int l = 0; l < n; l++)
        for (int r = l; r < n; r++) {
            ll s = 0;
            for (int i = l; i <= r; i++) s += a[i];
            best = max(best, s);
        }
    cout << best << "\n";
}
