#include <iostream>
#include <queue>
#include <unordered_map>
#include <iomanip>
#include <algorithm>
#include <vector>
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
#define red "\x1b[38;2;255;75;75m"
#define blue "\x1b[38;2;75;75;255m"
#define green "\x1b[38;2;75;255;75m"
#define gray "\x1b[38;2;140;140;140m"
#define cyan "\x1b[38;2;75;255;255m"
#define yellow "\x1b[38;2;255;255;75m"
#define violet "\x1b[38;2;190;100;255m"
#define orange "\x1b[38;2;255;180;50m"
#define reset "\x1b[0m"
#define bold "\x1b[1m"
#define underline "\x1b[4m"
#define italic "\x1b[3m"
#define strikethrough "\x1b[9m"
#define invert "\x1b[7m"
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define deb(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#define debug(c, x...) cerr << "[" #x "]: " << c, [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define deb(...)
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << red << bold << "Assertion failed: " << reset << italic << #x << reset << " in line " << __LINE__ << endl; exit(1); }
#else
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 1'000'000'000
#define llinf 2'000'000'000'000'000'000
#define ntmod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn 2'000
#define int long long
typedef long long ll;
typedef long double ld;
inline int popcount(int x) {
    static int scr;
    scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

int arr[maxn + 5];
int cnt_val[maxn + 5];

vector <int> queries;

inline void solve() {
    queries.clear();
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cnt_val[i] = 0;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        cnt_val[arr[i]]++;
    }
    for (int i = 1; i <= n; i++) {
        debug(blue, i, cnt_val[i]);
        if (cnt_val[i]) continue;
        vector <int> candidates;
        for (int j = 1; j <= n; j++)
         if (arr[j] < i && cnt_val[arr[j]] > 1)
         candidates.push_back(j);
        candidates.push_back(-1);
        debug(green, i, candidates);
        for (int j: candidates) {
            if (j == -1) {
                cout << "NO\n";
                return;
            }
            if (cnt_val[j] > 1 || arr[j] != j || i - arr[j] == 1) {
                int pointer = -1;
                for (int k = 1; k <= n; k++) 
                 if (arr[k] == j && (k != j || i - arr[j] == 1)) {
                    pointer = k;
                    break;
                }
                debug(yellow, j, pointer);
                cnt_val[arr[j]]--;
                cnt_val[i]++;
                while (arr[j] < i) {
                    debug(red, arr[j], i);
                    queries.push_back(pointer);
                    arr[j]++;
                }
                break;
            }
        }
        
        for (int ind = 1; ind <= n; ind++) debug(cyan, ind, arr[ind]);
    }
    cout << "YES\n" << queries.size() << "\n";
    for (auto q: queries) cout << q << " ";
    cout << "\n";
}

signed main() {
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    cin >> t;
    while (t--) solve();
}
