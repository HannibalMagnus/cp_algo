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

vector <tuple <int, int, int> > events;

int father[maxn + 5];
vector <int> children[maxn + 5];

const int jumps = 23;
int jump_pointer[maxn + 5][jumps];
bool pointer_made[maxn + 5];
void make_pointer(int v) {
    if (pointer_made[v]) return;
    if (!pointer_made[father[v]] && v != father[v]) make_pointer(father[v]);
    pointer_made[v] = true;
    jump_pointer[v][0] = father[v];
    for (int i = 1; i < jumps; i++) jump_pointer[v][i] = jump_pointer[jump_pointer[v][i - 1]][i - 1];
}

int unifind[maxn + 5];
int find(int x) {return (unifind[x] == x)? x : unifind[x] = find(unifind[x]);}
void uni(int a, int b) {unifind[find(a)] = find(b);}

int depth[maxn + 5];
void make_depth(int v, int d = 1) {
    depth[v] = d;
    for (int i: children[v]) make_depth(i, d + 1);
}

int lca(int a, int b) {
    if (depth[a] < depth[b]) swap(a, b);
    for (int i = jumps - 1; i >= 0; i--)
        if (depth[jump_pointer[a][i]] >= depth[b])
        a = jump_pointer[a][i];
    if (a == b) return a;
    for (int i = jumps - 1; i >= 0; i--)
        if (jump_pointer[a][i] != jump_pointer[b][i]) {
        a = jump_pointer[a][i];
        b = jump_pointer[b][i];
    }
    return father[a];
}

vector <int> children_start = {-1};

vector <vector <tuple <int, int, int> > > questions = {{}};
vector <vector <pair <bool, int> > > possible = {{}};

vector <pair <int, bool> > answers;

void solve() {
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= q; i++) {
        int type, x, y;
        scanf("%d%d", &type, &x);
        if (type == 2) {
            y = -1;
            questions.push_back({});
        } else scanf("%d", &y);
        if (type == 3) questions[y].push_back({x, i, y});
        else events.push_back({type, x, y});
        // debug(questions);
    }
    for (int i = 1; i <= n; i++) unifind[i] = father[i] = i;
    for (auto [type, x, y]: events) {
        if (type == 1) {
            uni(x, y);
            father[x] = y;
            children[y].push_back(x);
        }
        if (type == 2) {
            debug(questions, x);
            for (auto [a, b]: questions[x])
             possible[x].push_back({find(x) == find(a), b});
            children_start.push_back(x);
        }
    }
    for (int i = 1; i <= n; i++) {
        if (father[i] != i) make_depth(i);
        make_pointer(i);
    }
    for (int i = 1; i < (int)questions.size(); i++) {
        for (int j = 1; j <= (int)questions[i].size(); j++) {
            auto a = questions[i][j].first;
            auto [b, ind] = possible[i][j];
            b |= lca(a, children_start[i]);
            answers.push_back({i, b});
        }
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