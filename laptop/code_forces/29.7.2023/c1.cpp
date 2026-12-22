#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>

using namespace std;

template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
}
template<class T>
auto operator<<(ostream& o, const T& x) -> decltype(x.end(), o) {
    o << '{';
    int i = 0;
    for (const auto& e : x) {
        o << (", ") + 2 * !i++ << e;
    }
    return o << '}';
}
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define check(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define check(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define maxn
typedef long long ll;

void solve() {
    int n;
    scanf("%d", &n);
    pair <int, int> mn = {30, 100};
    pair <int, int> mx = {-30, -1};
    int pos = 0, neg = 0;
    vector <int> v(n, 0);
    for (int i = 0; i < n; i++) {
        scanf("%d", &v[i]);
        mn = min(mn, {v[i], i});
        mx = max(mx, {v[i], i});
        if (v[i] > 0) pos++;
        if (v[i] < 0) neg++;
    }
    auto v2 = v;
    // int cost_pos = pos;
    // int cost_neg = neg;
    
    vector <pair <int,int> > operations_pos;
    if (neg > 0 && pos > 0) {
        while (v[mx.second] < -mn.first) {
            v[mx.second] *= 2;
            operations_pos.push_back({mx.second, mx.second});
        }
        for (int i = 0; i < n; i++)
            if (v[i] < 0) {
            v[i] += v[mx.second];
            operations_pos.push_back({i, mx.second});
        }
    }
    if (pos > 0)
    for (int i = 0; i < n - 1; i++) {
        if (v[i] > v[i + 1])  {
            operations_pos.push_back({i + 1, i});
            v[i + 1] += v[i];
        }
    } else {
        for (int i = 0; i < 100; i++) operations_pos.push_back({0, 0});
    }

    vector <pair <int,int> > operations_neg;
    if (pos > 0 && neg > 0) {
        while (-v2[mn.second] < mx.first) {
            v2[mn.second] *= 2;
            operations_neg.push_back({mn.second, mn.second});
        }
        for (int i = 0; i < n; i++)
            if (v2[i] > 0) {
            v2[i] += v2[mn.second];
            operations_neg.push_back({i, mn.second});
        }
    }
    if (neg > 0)
        for (int i = n - 1; i > 0; i--) {
            if (v2[i] < v2[i - 1])  {
                operations_neg.push_back({i - 1, i});
                v2[i - 1] += v2[i];
            }
    } else {
        for (int i = 0; i < 100; i++) operations_neg.push_back({0, 0});
    }

    if (operations_neg.size() > 40 && operations_pos.size() > 40) {
        printf("0\n");
    } else
    if (operations_pos.size() <= operations_neg.size()) {
        debug(v);
        printf("%d\n", (int)operations_pos.size());
        for (auto i: operations_pos) {
            printf("%d %d\n", i.first + 1, i.second + 1);
        }
    } else {
        debug(v2);
        printf("%d\n", (int)operations_neg.size());
        for (auto i: operations_neg) {
            printf("%d %d\n", i.first + 1, i.second + 1);
        }
    }
}

signed main() {
    int t;
    scanf("%d", &t);
    while (t--) solve();
}
