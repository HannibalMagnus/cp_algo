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
// template<class T>
// auto operator<<(ostream& o, const T& x) -> decltype(x.end(), o) {
//     o << '{';
//     int i = 0;
//     for (const auto& e : x) {
//         o << (", ") + 2 * !i++ << e;
//     }
//     return o << '}';
// }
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
#define maxn 1000
typedef long long ll;
typedef long double ld;

vector <int> g[maxn + 10];

string codes[2 * maxn + 10];

void add_letters(int v, int n) {
    for (int i = 1; i <= n; i++) codes[i].push_back((v == i)? 'C' : 'A');
    sort(all(g[v]));
    int ind = 0;
    for (int i = n + 1; i <= 2 * n; i++) {
        if ((int)g[v].size() <= ind) codes[i].push_back('B');
        else if (g[v][ind] == i) codes[i].push_back('C'), ind++;
        else codes[i].push_back('B');
    }
}

void diversify(vector <int> ids) {
    // cerr << "Diversifying:";
    // for (int i: ids) cerr << " " << i;
    // cerr << "\n";
    if (ids.size() <= 1) return;
    vector <int> id1, id2;
    for (int i = 0; i < (int)ids.size() / 2; i++) {
        codes[ids[i]].push_back('B');
        id1.push_back(ids[i]);
    }
    for (int i = ids.size() / 2; i < (int)ids.size(); i++) {
        codes[ids[i]].push_back('C');
        id2.push_back(ids[i]);
    }
    diversify(id1);
    diversify(id2);
}

vector <pair <string, int> > code_sort;

void solve() {
    int n, p, M;
    scanf("%d%d%d", &n, &p, &M);
    while (p--) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
    }
    for (int i = 1; i <= n; i++) add_letters(i, n);
    for (int i = n + 1; i <= 2 * n; i++) code_sort.push_back({codes[i], i});
    sort(all(code_sort));
    vector <int> same_id;
    string prev_code;
    for (auto [s, i]: code_sort) {
        if (s == prev_code) same_id.push_back(i);
        else {
            diversify(same_id);
            same_id = {i};
            prev_code = s;
        }
    }
    diversify(same_id);
    int mx_size = 0;
    for (int i = 1; i <= 2 * n; i++) mx_size = max(mx_size, (int)(codes[i].size()));
    for (int i = 1; i <= 2 * n; i++)
     while ((int)codes[i].size() <= mx_size) 
     codes[i].push_back((i <= n)? 'A' : 'B');
    printf("%d\n", mx_size + 1);
    for (int i = 1; i <= 2 * n; i++) {
        for (char c: codes[i]) printf("%c", c);
        printf("\n");
    }
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}
