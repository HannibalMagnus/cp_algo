#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds

using namespace std;

template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
}
template<class A, class B, class C>
ostream& operator<<(ostream& o, const tuple<A, B, C>& t) {
    return o << '(' << get<0>(t) << ", " << get<1>(t) << ", " << get<2>(t) << ')';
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
auto operator<<(ostream& o, const string& s) -> decltype(o) {
    for (const auto& e : s) {
        o << e;
    }
    return o;
}
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 1'000'000'000
#define llinf 2'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn
typedef long long ll;
typedef long double ld;

struct node {
    int index;
    pair <node*, int> pre;
    pair <node*, int> nxt;
};

auto operator<<(ostream &o, node n) -> decltype(o) {
    o << "{" << n.index << ", " << pii(n.pre.first->index,n.pre.second) << ", " << pii(n.nxt.first->index,n.nxt.second) << "}";
    return o;
}

void merge(node* a, node* b, int c) {
    a->nxt.first = b;
    a->nxt.second = c;
    b->pre.first = a;
    b->pre.second = c;
}

tuple <int, int, int> edge(node* a, node* b) {
    return {a->index, b->index, 6 - (a->nxt.second + b->pre.second)};
}

void solve() {
    int n;
    string s;
    cin >> n >> s;
    node* current = new node();
    node* start = current;
    vector <int> cnt(4, 0);
    debug(cnt, s);
    for (auto c: s)
     cnt[c - '0']++;
    int zeros = 0;
    if (cnt[1] == 0) zeros++;
    if (cnt[2] == 0) zeros++;
    if (cnt[3] == 0) zeros++;
    debug(cnt, zeros);
    if (cnt[1] % 2 != cnt[2] % 2 || cnt[1] % 2 != cnt[3] % 2 || zeros == 2) {
        cout << "NIE\n";
        return;
    }
    for (int i = 1; i < n; i++) {
        current->index = i;
        current->nxt = {new node(), s[i - 1] - '0'};
        current->nxt.first->pre = {current, s[i - 1] - '0'};
        current = current->nxt.first;
    }
    current->index = n;
    current->nxt = {start, s.back() - '0'};
    start->pre = {current, s.back() - '0'};
    debug(*current, *start);
    vector <tuple <int, int, int> > res;
    while (n > 3) {
        if (current->pre.second != current->nxt.second && (cnt[current->pre.second] > 1 || cnt[current->nxt.second] > 1)) {
            res.push_back(edge(current->pre.first, current->nxt.first));
            debug(res.back());
            cnt[current->pre.second]--;
            cnt[current->nxt.second]--;
            cnt[get<2>(res.back())]++;
            merge(current->pre.first, current->nxt.first, get<2>(res.back()));
            debug(res.back(), *current);
            node* to_delete = current;
            current = current->pre.first;
            delete to_delete;
            n--;
        } else current = current->nxt.first;
    }
    cout << "TAK\n";
    for (auto [a, b, c]: res) cout << a << " " << b << " " << c << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
