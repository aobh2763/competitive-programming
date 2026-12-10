// =====================================================================
//  POLICY-BASED DATA STRUCTURES (GCC only)
//  An ordered set that also answers "k-th smallest" and "how many are < x" in O(log n),
//  and a hash map faster than unordered_map.
//
//  HOW TO USE
//    ordered_set s;               // set<ll> + two extra operations:
//    s.insert(x); s.erase(x); s.count(x); s.lower_bound(x) ...  (like std::set)
//    *s.find_by_order(k)          // k-th smallest, 0-based (check k < s.size()!)
//    s.order_of_key(x)            // how many elements are < x
//
//    ordered_multiset ms; int uid = 0;          // duplicates: store {value, unique id}
//    ms.insert({x, uid++});
//    ms.order_of_key({x, -1})                    // how many < x
//    ms.erase(ms.lower_bound({x, -1}))           // remove one copy of x (if present!)
//
//    gp_hash_table<ll, int, custom_hash> mp;     // like unordered_map, mp[key] = ...
// =====================================================================
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ======================= COPY FROM HERE =======================
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

typedef tree<ll, null_type, less<ll>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;
typedef tree<pair<ll, int>, null_type, less<pair<ll, int>>, rb_tree_tag, tree_order_statistics_node_update> ordered_multiset;

// Random hash so anti-hash tests can't slow the hash map down.
// The SAME struct as in random_utils.cpp: if you already copied it from there, skip it here.
struct custom_hash {
    size_t operator()(unsigned long long x) const {
        static const unsigned long long R = chrono::steady_clock::now().time_since_epoch().count();
        x += R + 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
};
// ======================= COPY UNTIL HERE ======================

#ifdef LOCAL
int main() {
    ordered_set s;
    for (ll x : {5, 1, 9, 3}) s.insert(x);
    cout << *s.find_by_order(2) << " " << s.order_of_key(5) << "\n";       // 5 2
    ordered_multiset ms; int uid = 0;
    for (ll x : {4, 4, 7}) ms.insert({x, uid++});
    cout << ms.order_of_key({4, -1}) << ms.order_of_key({5, -1}) << "\n";  // 02
    ms.erase(ms.lower_bound({4, -1}));
    cout << ms.size() << "\n";                                            // 2
    gp_hash_table<ll, int, custom_hash> mp;
    mp[3] = 9; cout << mp[3] << "\n";                                     // 9
}
#endif
