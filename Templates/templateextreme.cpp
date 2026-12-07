#include <bits/stdc++.h>

using namespace std;

// --- Speed Optimization ---
#define FAST_IO                       \
    ios_base::sync_with_stdio(false); \
    cin.tie(NULL);

// --- Type Aliases ---
using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
using vll = vector<ll>;

// --- Macros ---
#define pb push_back
#define all(v) (v).begin(), (v).end()
#define sz(x) ((int)(x).size())

// ==========================================
//                  INPUT
// ==========================================
// cin >> v;   reads every element of a pre-sized vector / array (nested OK)
// cin >> p;   reads a pair
// read(a, b, c);              reads several variables at once
// read_map(m, n);             reads n "key value" lines into a map
template <class A, class B>
istream &operator>>(istream &is, pair<A, B> &p);
template <class T>
istream &operator>>(istream &is, vector<T> &v);
template <class T, size_t N>
istream &operator>>(istream &is, array<T, N> &a);

template <class A, class B>
istream &operator>>(istream &is, pair<A, B> &p) { return is >> p.first >> p.second; }
template <class T>
istream &operator>>(istream &is, vector<T> &v)
{
    for (auto &x : v)
        is >> x;
    return is;
}
template <class T, size_t N>
istream &operator>>(istream &is, array<T, N> &a)
{
    for (auto &x : a)
        is >> x;
    return is;
}

template <class... T>
void read(T &...a) { (cin >> ... >> a); }
template <class M>
void read_map(M &m, int n)
{
    while (n--)
    {
        typename M::key_type k;
        typename M::mapped_type v;
        cin >> k >> v;
        m[k] = v;
    }
}

// ==========================================
//                  OUTPUT
// ==========================================
// cout << x;  works for vector, set, map, multiset, unordered_*, deque, list,
//             array, pair, tuple, stack, queue, priority_queue — nested too.
//   vector/set -> [1, 2, 3]      map -> {1: 2, 3: 4}      pair -> (1, 2)
template <class T, class = void>
struct is_iterable : false_type
{
};
template <class T>
struct is_iterable<T, void_t<decltype(begin(declval<T &>())), decltype(end(declval<T &>()))>> : true_type
{
};
template <class T, class = void>
struct is_mapish : false_type
{
};
template <class T>
struct is_mapish<T, void_t<typename T::mapped_type>> : true_type
{
};
template <class C>
constexpr bool is_container_v = is_iterable<C>::value && !is_convertible_v<const C &, string_view>;

// forward declarations so nested types (vector<pair<int, set<int>>>) resolve
template <class A, class B>
ostream &operator<<(ostream &os, const pair<A, B> &p);
template <class... T>
ostream &operator<<(ostream &os, const tuple<T...> &t);
template <class C, enable_if_t<is_container_v<C>, int> = 0>
ostream &operator<<(ostream &os, const C &c);
template <class T, class S>
ostream &operator<<(ostream &os, stack<T, S> s);
template <class T, class S>
ostream &operator<<(ostream &os, queue<T, S> q);
template <class T, class S, class Cmp>
ostream &operator<<(ostream &os, priority_queue<T, S, Cmp> q);

template <class A, class B>
ostream &operator<<(ostream &os, const pair<A, B> &p)
{
    return os << "(" << p.first << ", " << p.second << ")";
}
template <class... T>
ostream &operator<<(ostream &os, const tuple<T...> &t)
{
    os << "(";
    apply([&](const auto &...xs)
          { size_t i = 0; ((os << (i++ ? ", " : "") << xs), ...); }, t);
    return os << ")";
}
template <class C, enable_if_t<is_container_v<C>, int>>
ostream &operator<<(ostream &os, const C &c)
{
    constexpr bool mapish = is_mapish<C>::value;
    os << (mapish ? "{" : "[");
    bool first = true;
    for (const auto &x : c)
    {
        if (!first)
            os << ", ";
        first = false;
        if constexpr (mapish)
            os << x.first << ": " << x.second;
        else
            os << x;
    }
    return os << (mapish ? "}" : "]");
}
template <class T, class S>
ostream &operator<<(ostream &os, stack<T, S> s) // top first
{
    vector<T> v;
    while (!s.empty())
        v.pb(s.top()), s.pop();
    return os << "stack" << v;
}
template <class T, class S>
ostream &operator<<(ostream &os, queue<T, S> q) // front first
{
    vector<T> v;
    while (!q.empty())
        v.pb(q.front()), q.pop();
    return os << "queue" << v;
}
template <class T, class S, class Cmp>
ostream &operator<<(ostream &os, priority_queue<T, S, Cmp> q) // top first
{
    vector<T> v;
    while (!q.empty())
        v.pb(q.top()), q.pop();
    return os << "pq" << v;
}

// print answers: print(a, b, c) -> "a b c\n";  print_v(v) -> "1 2 3\n" (no brackets)
template <class T, class... Ts>
void print(const T &x, const Ts &...xs)
{
    cout << x;
    ((cout << ' ' << xs), ...);
    cout << '\n';
}
template <class C>
void print_v(const C &c)
{
    bool f = true;
    for (const auto &x : c)
        cout << (f ? "" : " ") << x, f = false;
    cout << '\n';
}

// ==========================================
//                  DEBUG
// ==========================================
// dbg(x, v, m);  ->  [L42] x, v, m = 5 | [1, 2, 3] | {1: 2}   (to stderr)
// Only active when compiled with -DLOCAL; becomes a no-op on the judge.
#ifdef LOCAL
template <class T, class... Ts>
void _dbg(const T &x, const Ts &...xs)
{
    cerr << x;
    ((cerr << " | " << xs), ...);
    cerr << endl;
}
#define dbg(...) (cerr << "[L" << __LINE__ << "] " << #__VA_ARGS__ << " = ", _dbg(__VA_ARGS__))
#else
#define dbg(...) ((void)0)
#endif

// ==========================================
//             SOLVE FUNCTION
// ==========================================
void solve()
{
}

int main()
{
    FAST_IO

    int t = 1;
    cin >> t; // Comment this out if the problem has only 1 test case
    while (t--)
    {
        solve();
    }

    return 0;
}
