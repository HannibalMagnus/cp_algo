#include <bits/stdc++.h>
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
#define inf 2'000'000'000
#define llinf 2'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn 3'000
typedef long long ll;
typedef long double ld;
int popcount(int x) {
    int scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

int n, m;

int arr[maxn + 5][maxn + 5];

inline int solve_for_thin() {
    // single
    int scr = 0;
    for (int i = 1; i <= n; i++) {
        static int ind;
        ind = 1;
        while (ind < n) {
            static int start, diff;
            start = ind;
            ind++;
            diff = arr[i][ind] - arr[i][start];
            while (arr[i][ind + 1] - arr[i][ind] == diff) ind++;
            scr = max(scr, ind - start + 1);
        }
    }
    for (int i = 1; i <= n; i++) {
        static int ind;
        ind = 1;
        while (ind < n) {
            static int start, diff;
            start = ind;
            ind++;
            diff = arr[ind][i] - arr[start][i];
            while (arr[ind + 1][i] - arr[ind][i] == diff) ind++;
            scr = max(scr, ind - start + 1);
        }
    }
    //double
    for (int i = 1; i < n; i++) {
        static int ind;
        ind = 1;
        while (ind < n) {
            static int start, diff1, diff2;
            start = ind;
            ind++;
            diff1 = arr[i][ind] - arr[i][start];
            diff2 = arr[i + 1][ind] - arr[i + 1][start];
            while (arr[i][ind + 1] - arr[i][ind] == diff1 && arr[i + 1][ind + 1] - arr[i + 1][ind] == diff2) ind++;
            scr = max(scr, 2 * (ind - start + 1));
        }
    }
    for (int i = 1; i < n; i++) {
        static int ind;
        ind = 1;
        while (ind < n) {
            static int start, diff1, diff2;
            start = ind;
            ind++;
            diff1 = arr[ind][i] - arr[start][i];
            diff2 = arr[ind][i + 1] - arr[start][i + 1];
            while (arr[ind + 1][i] - arr[ind][i] == diff1 && arr[ind + 1][i + 1] - arr[ind][i + 1] == diff2) ind++;
            scr = max(scr, 2 * (ind - start + 1));
        }
    }
    return scr;
}

bool square[maxn + 5][maxn + 5];
void make_squares() {
    auto is_square = [&](int i, int j) {
        for (int d: {-1, 0, 1}) {
            if (arr[i + d][j + 1] - arr[i + d][j] != arr[i + d][j] - arr[i + d][j - 1]) return false;
            if (arr[i + 1][j + d] - arr[i][j + d] != arr[i][j + d] - arr[i - 1][j + d]) return false;
        }
        return true;
    };
    for (int i = 1; i <= n - 2; i++)
     for (int j = 1; j <= n - 2; j++)
     square[i][j] = is_square(i + 1, j + 1);
}


int dp[maxn + 5][maxn + 5];
int mx_on_left[maxn + 5];
int solve_on_squares() {
    int n2 = n - 2, m2 = m - 2, scr = 0;
    for (int i = 1; i <= n2; i++) {
        debug(blue, i);
        for (int j = 1; j <= m2; j++) {
            dp[i][j] = square[i][j]? dp[i - 1][j] + 1 : 0;
            debug(yellow, j, dp[i][j]);
        }
        stack <pii> minimal;
        minimal.push({-1, 0});
        for (int j = 1; j <= m2; j++) {
            debug(cyan, minimal.top());
            while (minimal.top().first >= dp[i][j]) {
                minimal.pop();
                assert(minimal.size() >= 1);
                if (!minimal.size() >= 1) cout << "sdfxgcvhbjkl\n";
            }
            mx_on_left[j] = minimal.top().second + 1;
            debug(orange, mx_on_left[j], j);
            minimal.push({dp[i][j], j});
        }
        while (!minimal.empty()) minimal.pop();
        minimal.push({-1, m2 + 1});
        for (int j = m2; j >= 1; j--) {
            while (minimal.top().first >= dp[i][j]) {
                minimal.pop();
                if (!minimal.size() >= 1) cout << "sdfxgcvhbjkl\n";
            }
            auto get_score = [](int height, int width) {return (height + 2) * (width + 2);};
            scr = max(scr, get_score(dp[i][j], minimal.top().second - mx_on_left[j]));
            minimal.push({dp[i][j], j});
        }
    }
    return scr;
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= m; j++)
     cin >> arr[i][j];
    int mx = solve_for_thin();
    make_squares();
    mx = max(mx, solve_on_squares());
    cout << mx << "\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    cin >> t;
    while (t--) solve();
}
