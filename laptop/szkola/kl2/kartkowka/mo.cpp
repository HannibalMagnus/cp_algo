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
#define maxn 10'000
typedef long long ll;
typedef long double ld;
const int b_size = 150;
const int min_x = -1'000'000'000;

bool compare(pair <int, int> a, pair <int, int> b) {
    int a_bucket = a.first / b_size;
    int b_bucket = b.first / b_size;
    if (a_bucket != b_bucket) return a_bucket < b_bucket;
    if (a_bucket & 1) return a.second < b.second;
    return a.second > b.second;
}

const ll base = 1 << 31;
struct Tree{
    unordered_map <ll, pair <int, int> > T;
    public:
    void update(int x, int val = 1) {
        int pos = x;
        x += base;
        x -= min_x;
        T[x].first += val;
        T[x].second = -pos;
        while (x > 0) {
            x >>= 1;
            T[x] = max(T[2 * x], T[2 * x + 1]);
        }
    }
    int query(ll a, ll b) {
        // a += base - min_x;
        // b += base - min_x;
        // pair <int, int> scr = {0, 0};
        // while (a <= b) {
        //     scr = max(scr, T[a], T[b]);
        //     a = (a + 1) / 2;
        //     b = (b - 1) / 2;
        // }
        // return -scr.second;
        return -T[1].second;
    }
};

vector<pair <int, int>> query;
int arr[maxn + 5];
Tree interval;

void add(int i) {
    interval.update(i);
}
void remove(int i) {
    interval.update(i, -1);
}

void adjust(int a1, int b1, int a2, int b2) {
    while (b1 < b2) {
        b1++;
        add(arr[b1]);
    }
    while (a1 > a2) {
        a1--;
        add(arr[a1]);
    }
    while (b1 > b2) {
        b1--;
        remove(arr[b1]);
    }
    while (a1 < a2) {
        a1++;
        remove(arr[a1]);
    }
}

void solve() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &arr[i]);
    }
    add(arr[1]);
    int a = 1, b = 1;
    int q;
    scanf("%d", &q);
    for (int i = 1; i <= q; i++) {
        int x, y;
        scanf("%d%d", &x, &y);
        query.push_back({x, y});
    }
    sort(all(query));
    for (auto i: query) {
        adjust(a, b, i.first, i.second);
        a = i.first;
        b = i.second;
        printf("%d", interval.query(1, 2));
    }
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}
