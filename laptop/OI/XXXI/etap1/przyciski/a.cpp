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
#define asrt(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define maxn 100'000
#define maxm 500'000
typedef long long ll;
typedef long double ld;

pair <int, int> buttons[maxm + 5];
vector <int> g[maxm + 5];

vector <tuple <int, int, int> > button_sort;
bool comp(tuple <int, int, int> a, tuple <int, int, int> b) {
    // if (get<1>(a) > get<1>(b)) return false;
    // if (get<1>(a) < get<1>(b)) return true;
    // if (get<0>(a) < get<0>(b)) return true;
    // if (get<0>(a) > get<0>(b)) return false;
    // return get<2>(a) < get<2>(b);
    swap(get<0>(a), get<1>(a));
    swap(get<0>(b), get<1>(b));
    return a < b;
}

void make_graph(int m) {
    // button_sort.resize(m);
    for (int i = 1; i <= m; i++) button_sort.push_back({buttons[i].first, buttons[i].second, i});
    sort(all(button_sort));
    int prev_i = -1, prev_ind;
    for (auto [i, j, ind]: button_sort) {
        if (prev_i == i) {
            g[ind].push_back(prev_ind);
            g[prev_ind].push_back(ind);
        }
        prev_i = i;
        prev_ind = ind;
    }
    sort(all(button_sort), comp);
    int prev_j = -1;
    for (auto [i, j, ind]: button_sort) {
        if (prev_j == j) {
            g[ind].push_back(prev_ind);
            g[prev_ind].push_back(ind);
        }
        prev_j = j;
        prev_ind = ind;
    }
}

bool visited[maxm + 5];
vector <int> cycle;
int find_cycle(int v, int prev = -1) {
    visited[v] = true;
    for (int i: g[v]) {
        if (i != prev) {
            if (visited[i]) {
                cycle.push_back(v);
                return i;
            } else {
                int x = find_cycle(i, v);
                if (x != 0) {
                    if (x != -1) cycle.push_back(v);
                    if (x != v) return x;
                    return -1;
                }
            }
        }
    }
    return false;
}

bool on[maxm + 5];
bool dp_done[maxm + 5];
int column_on[maxn + 5];
int row_on[maxn + 5];

void set_dp(int v, int father = -1) {
    // int row = 0, column = 0;
    for (int i: g[v])
     if (i != father)
     set_dp(i, v);
    int a = row_on[buttons[v].first], b = column_on[buttons[v].second];
    dp_done[v] = true;
    auto turn_on = [&](int x) {
        on[x] = true;
        row_on[buttons[x].first]++;
        column_on[buttons[x].second]++;
    };
    if (father == -1) {
        if ((a & 1) && (b & 1)) return;
        if (!(a & 1) && !(b & 1)) {turn_on(v); return;}
        printf("NIE\n");
        exit(0);
    }
    if (buttons[father].first == buttons[v].first) {
        if (!(b & 1)) turn_on(v);
        return;
    } else {
        if (!(a & 1)) turn_on(v);
        return;
    }
}

void solve() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; i++) scanf("%d%d", &buttons[i].first, &buttons[i].second);
    make_graph(m);
    // for (int i = 1; i <= m; i++) debug(i, g[i]);
    for (int i = 1; i <= m; i++)
     if (!visited[i])
     if (find_cycle(i) != 0) {
        // debug(cycle);
        cycle.push_back(cycle[0]);
        vector <int> res;
        for (int j = 1; j < (int)
        cycle.size() - 1; j++) {
            auto a = buttons[cycle[j - 1]], b = buttons[cycle[j + 1]];
            if (a.first != b.first && a.second != b.second) res.push_back(cycle[j]);
        }
        auto a = buttons[cycle[cycle.size() - 2]], b = buttons[cycle[1]];
        if (a.first != b.first && a.second != b.second) res.push_back(cycle[0]);
        printf("TAK\n%ld\n", res.size());
        for (int j: res) printf("%d ", j);
        printf("\n");
        exit(0);
    }
    for (int i = 1; i <= m; i++)
     if (!dp_done[i])
     set_dp(i);
    for (int i = 1; i <= n; i++) {
        // debug(i, row_on[i], column_on[i]);
        if (!(row_on[i] & 1) || !(column_on[i] & 1)) {
            printf("NIE\n");
            return;
        }   
    }
    printf("TAK\n");
    int lit = 0;
    for (int i = 1; i <= m; i++) 
     if (on[i])
     lit++;
    printf("%d\n", lit);
    for (int i = 1; i <= m; i++)
     if (on[i])
     printf("%d ", i);
    printf("\n");
}

signed main() {
    fastio();
    int t = 1;
    while (t--) solve();
}
 