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
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn 1'000
typedef long long ll;
typedef long double ld;

int unifind[(maxn + 2) * (maxn + 2)];
int find(int x) {return (x == unifind[x])? x : unifind[x] = find(unifind[x]);}
bool uni(int a, int b) {
    if (find(a) == find(b)) return false;
    unifind[find(a)] = find(b);
    return true;
}
void prep() {for (int i = 0; i < (int)arrsize(unifind); i++) unifind[i] = i;}

int r, c;
int arr[maxn + 5][maxn + 5];

queue <pii> q1, q2;
bool visited[maxn + 5][maxn + 5];

int bfs() {
    int scr = 0;
    while (!q2.empty()) {
        auto [i, j] = q2.front();
        q2.pop();
        vector<pii> d = {{i, j+1}, {i, j-1}, {i+1, j}, {i-1, j}};
        for (auto [di, dj]: d)
         if (!visited[di][dj])
         if (arr[di][dj] == -arr[i][j]) {
            scr += uni(di * c + dj, i * c + j);
            visited[di][dj] = true;
            q1.push({di, dj});
        }
    }
    while (!q1.empty()) {
        auto [i, j] = q1.front();
        q1.pop();
        vector<pii> d = {{i, j+1}, {i, j-1}, {i+1, j}, {i-1, j}};
        bool edge = false;
        for (auto [di, dj]: d)
         if (!visited[di][dj]) {
            if (arr[i][j] == arr[di][dj]) {
                visited[di][dj] = true;
                q1.push({di, dj});
            }
            if (arr[i][j] == -arr[di][dj] && !edge) {
                edge = true;
                q2.push({i, j});
            }
        }
    }
    return scr;
}

void solve() {
    cin >> r >> c;
    prep();
    int components = 0;
    for (int i = 1; i <= r; i++) 
     for (int j = 1; j <= c; j++) {
        char temp;
        cin >> temp;
        if (temp == '*') continue;
        arr[i][j] = (temp == 'B')? 1 : -1;
        components++;
        if (arr[i - 1][j] == arr[i][j]) {
            components -= uni((i - 1) * c + j, i * c + j);
            debug(components, 'i');
        }
        if (arr[i][j - 1] == arr[i][j]) {
            int a = i * c + j - 1, b = i * c + j;
            debug(a, b, find(a), find(b));
            components -= uni(i * c + j - 1, i * c + j);
            debug(components, 'j');
        }
        debug(components, i, j);
    }
    int walks = 1;
    q1.push({1, 1});
    bfs();
    while (components > 1) {
        walks++;
        components -= bfs();
        debug(components);
        asrt(walks <= 5);
    }
    cout << walks << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
