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
#define all(x) x.begin(),x.end()
#define maxn 100'000
typedef long long ll;

bool visited[maxn + 5];
vector <int> in[maxn + 5];
vector <int> out[maxn + 5];
vector <int> res;

bool dfs(int v, int rooms_left) {
    visited[v] = true;
    if (rooms_left == 1) {
        for (int i: out[v])
         if (i == 1) {
            res.push_back(1);
            res.push_back(v);
            return true;
        }
        visited[v] = false;
        return false;
    }
    for (int i: out[v])
     if (!visited[i])
     if (dfs(i, rooms_left-1)) {
        res.push_back(v);
        return true; 
    }
    visited[v] = false;
    return false;
}

void trim(int a, int b) {
    out[a].resize(1);
    out[a][0] = b;
}

signed main() {
    fastio();
    int n, m;
    scanf("%d%d", &n, &m);
    while(m--) {
        int a, b;
        scanf("%d%d", &a, &b);
        bool temp = false;
        for (int i: out[a]) temp |= (i == b);
        if (!temp) {
            out[a].push_back(b);
            in[b].push_back(a);
        }
    }
    for (int i = 1; i <= n; i++)
     if (in[i].size() == 1)
     trim(in[i][0], i);
    
    if (dfs(1, n)) {
        printf("TAK\n");
        reverse(all(res));
        for (int i: res) printf("%d ", i);
        printf("\n");
    } else {
        printf("NIE\n");
    }
}
