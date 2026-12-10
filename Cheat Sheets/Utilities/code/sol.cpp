// "Fast" solution for the example problem (max subarray sum) WITH A DELIBERATE BUG:
// best starts at 0, so an all-negative array prints 0 instead of its largest element.
// Run ./stress.sh to watch it get caught, then fix it (best = a[0]) and run it again.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n; cin >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    ll best = 0, cur = 0;                       // BUG: should start from a[0]
    for (ll x : a) {
        cur = max(x, cur + x);
        best = max(best, cur);
    }
    cout << best << "\n";
}
