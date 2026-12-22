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
#define maxn 100'000
typedef long long ll;
typedef long double ld;

int arr[maxn + 5];
int pre[maxn + 5], nxt[maxn + 5], last[maxn + 5];

vector <pii> intervals;

void shift_intervals(int n, int k) {
    vector <pii> intervals2;
    auto shift_interval = [&](int i, int start) {
        int k2 = k - 1;
        auto [a, b] = intervals[i];
        while (a < start) {
            if (nxt[a] > b) k2--;
            a++;
        }
        while (k2 <= k && b <= n) {
            b++;
            if (pre[b] < a) k2++;
        }
        b--;
        intervals[i] = {a, b};
        intervals2.push_back({a, b});
    };
    shift_interval(0, 1);
    for (int i = 1; i < (int)intervals.size(); i++) {
        int start = intervals2.back().second + 1;
        if (intervals[i].second >= start) shift_interval(i, start);
    }
    intervals = intervals2;
}

void make_intervals(int n, int k) {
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
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        pre[i] = last[arr[i]];
        nxt[last[arr[i]]] = i;
        nxt[i] = n + 1;
        last[arr[i]] = i;
    }
    int previous = 1;
    for (int i = 1; i <= n; i++)
     if (arr[i] != arr[i + 1]) {
        intervals.push_back({previous, i});
        previous = i + 1;
    }
    cout << intervals.size() << " ";
    for (int k = 2; k <= n; k++) {
        shift_intervals(n, k);
        cout << intervals.size() << " ";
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
