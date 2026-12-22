#include <iostream>
#include <unordered_set>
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
#define maxn 500'000
typedef long long ll;
typedef long double ld;

int unifind[maxn + 5];
unordered_set <int> elems[maxn + 5];
void generate(int n) {
    for (int i = 1; i <= n; i++) {
        unifind[i] = i;
        elems[i].insert(i);
    }
}

// int find(int x) {return (unifind[x] == x)? x : unifind[x] = find(unifind[x]);}

// void uni(int a, int b) {unifind[find(a)] = find(b);}

void uni(int a, int b) {
    a = unifind[a];
    b = unifind[b];
    if (elems[a].size() < elems[b].size()) swap(a, b);
    for (int i: elems[b]) {
        unifind[i] = a;
        elems[a].insert(i);
    }
    elems[b].clear();
}

int arr[maxn + 5];
vector <pair <int, int> > events;

bool is[maxn + 5];

void solve() {
    int n;
    scanf("%d", &n);
    generate(n);
    for (int i = 1; i <= n; i++) {
        int temp;
        scanf("%d", &temp);
        events.push_back({temp, i});
    }
    sort(all(events));
    ll scr = 0;
    for (auto [val, i]: events) {
        arr[i] = val;
        // for (int j = 1; j <= n; j++) cerr << unifind[j] << " ";
        // cerr << "\n";
        int a = unifind[arr[i - 1]];
        int b = unifind[arr[i + 1]];
        if (elems[a].size() > elems[b].size()) swap(a, b);
        for (auto j: elems[a])
         if (elems[b].find(val - j) != elems[b].end())
         scr++;
        if (arr[i + 1] != 0) uni(val, arr[i + 1]);
        if (arr[i - 1] != 0) uni(arr[i - 1], val);
    }
    printf("%lld\n", scr);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}