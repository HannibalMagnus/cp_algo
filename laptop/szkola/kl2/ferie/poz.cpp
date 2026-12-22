#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/trie_policy.hpp>

using namespace __gnu_pbds;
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
#define decrease(x) x,vector<x>,greater<x>
#define maxn 250'000
#define maxq 15'000
typedef long long ll;
typedef long double ld;

typedef tree<
pair <int, int>,
null_type,
less<pii>,
rb_tree_tag,
tree_order_statistics_node_update>
ordered_set;

const int b_size = 1000;
vector <tuple <int, int, int, int> > events;
bool compare(tuple <int, int, int, int> &a, tuple <int, int, int, int> &b) {
    auto [a1, a2, a3, a4] = a;
    auto [b1, b2, b3, b4] = b;
    a1 /= b_size;
    b1 /= b_size;
    if (a1 < b1) return true;
    if (a1 > b1) return false;
    if (a1 % 2 == 1) {
        a2 = -a2;
        b2 = -b2;
    }
    if (a2 < b2) return true;
    if (a2 > b2) return false;
    if (a3 < b3) return true;
    if (a3 > b3) return false;
    if (a4 < b4) return true;
    return false;
}

int arr[maxn + 5];
int ans[maxq + 5];

ordered_set os;
void extend(int left, int right, int a, int b) {
    while (right < b) {
        right++;
        os.insert({arr[right], right});
    }
    while (a < left) {
        left--;
        os.insert({arr[left], left});
    }
    while (b < right) {
        os.erase({arr[right], right});
        right--;
    }
    while (left < a) {
        os.erase({arr[left], left});
        left++;
    }
}

void solve() {
    int n, q;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &arr[i]);
    }
    scanf("%d", &q);
    for (int i = 1; i <= q; i++) {
        int a, b, k;
        scanf("%d%d%d", &a, &b, &k);
        events.push_back({a, b, k, i});
    }
    sort(all(events), compare);
    int left = 0, right = 0;
    for (auto [a, b, k, i] : events) {
        extend(left, right, a, b);
        left = a;
        right = b;
        ans[i] = os.find_by_order(k - 1)->first;
    }
    for (int i = 1; i <= q; i++) printf("%d\n", ans[i]);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
