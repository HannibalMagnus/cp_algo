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
#define maxq 300'000
typedef long long ll;
typedef long double ld;

struct query {
    int index;
    int node;
    bool possible;
    query(int set_index = 0, int set_node = 0, int set_possible = false) {
        index = set_index;
        node = set_node;
        possible = set_possible;
    }
};

vector <int> children_start = {-1};

vector <query> queries[maxq + 5];
vector <pair <int, int> > answers;

vector <tuple <int, int, int> > events;

int father[maxn + 5];
vector <int> children[maxn + 5];
int pre[maxn + 5];
int post[maxn + 5];

int pre_cnt = 1, post_cnt = 1;
void dfs(int v) {
    pre[v] = pre_cnt++;
    for (auto i: children[v])
     dfs(i);
    post[v] = post_cnt++;
}

int unifind[maxn + 5];
void generate(int n) {for (int i = 1; i <= n; i++) unifind[i] = i;}
int find(int x) {return (unifind[x] == x)? x : unifind[x] = find(unifind[x]);}
void uni(int a, int b) {unifind[find(a)] = find(b);}

void solve() {
    int n, q;
    scanf("%d%d", &n, &q);
    generate(n);
    for (int i = 1; i <= q; i++) {
        int type;
        scanf("%d", &type);
        if (type == 1) {
            int x, y;
            scanf("%d%d", &x, &y);
            events.push_back({type, x, y});
        } else if (type == 2) {
            int x;
            scanf("%d", &x);
            events.push_back({type, x, -1});
        } else {
            int x, j;
            scanf("%d%d", &x, &j);
            queries[j].push_back(query(i, x));
        }
    }
    int current_child = 0;
    for (auto [type, x, y]: events) {
        if (type == 1) {
            father[x] = y;
            children[y].push_back(x);
            uni(x, y);
        } else {
            current_child++;
            children_start.push_back(x);
            for (auto &i: queries[current_child])
             i.possible = (find(x) == find(i.node));
        }
    }
    for (int i = 1; i <= n; i++)
     if (father[i] == 0)
     dfs(i);
    for (int i = 1; i <= current_child; i++)
     for (auto q: queries[i]) {
        bool b = (pre[q.node] <= pre[children_start[i]]) && (post[children_start[i]] <= post[q.node]);
        answers.push_back({q.index, b && q.possible});
    }
    sort(all(answers));
    for (auto [i, b]: answers)
     printf(b? "TAK\n" : "NIE\n");
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}
