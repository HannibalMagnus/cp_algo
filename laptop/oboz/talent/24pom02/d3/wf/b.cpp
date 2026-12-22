#include <iostream>
#include <algorithm>
#include <unordered_set>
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
#define maxn 2'000
typedef long long ll;
typedef long double ld;

int arr[maxn + 5];

int solve_for_k(int n, int k) {
    unordered_set <int> st;
    int cnt = 0;
    for (int i = 1; i <= n; i++) {
        st.insert(arr[i]);
        if ((int)st.size() > k) {
            cnt++;
            st.clear();
            st.insert(arr[i]);
        }
    }
    if (st.size() > 0) cnt++;
    return cnt;
}

void solve() {
    int n;
    cin >> n;
    int n2 = n;
    for (int i = 1; i <= n2; i++) {
        cin >> arr[i];
        if (arr[i] == arr[i - 1]) {
            i--;
            n2--;
        }
    }
    for (int k = 1; k <= n; k++) {
        if (k >= n2) cout << "1 ";
        else cout << solve_for_k(n2, k) << " ";
    }
    cout << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
