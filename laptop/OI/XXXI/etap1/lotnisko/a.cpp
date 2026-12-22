#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/trie_policy.hpp>

using namespace __gnu_pbds;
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
#define fastio() cin.tie(0);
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
#define maxn 1'500
typedef long long ll;
typedef long double ld;

char field[maxn + 5][maxn + 5];

pair <int, int> largest_horizontal(int n) {
    int mx1 = -inf, mx2 = -inf;
    for (int i = 1; i <= n; i++) {
        int cnt = 0;
        for (int j = 1; j <= n + 1; j++)
         if (field[i][j] == '.') cnt++;
         else {
            if (mx1 < cnt) {
                mx2 = mx1;
                mx1 = cnt;
            } else if (mx2 < cnt) {
                mx2 = cnt;
            }
            cnt = 0;
        }
    }
    return {mx1, mx2};
}

pair <int, int> largest_vertical(int n) {
    int mx1 = -inf, mx2 = -inf;
    for (int j = 1; j <= n; j++) {
        int cnt = 0;
        for (int i = 1; i <= n + 1; i++)
         if (field[i][j] == '.') cnt++;
         else {
            if (mx1 < cnt) {
                mx2 = mx1;
                mx1 = cnt;
            } else if (mx2 < cnt) {
                mx2 = cnt;
            }
            cnt = 0;
        }
    }
    return {mx1, mx2};
}

int pre[maxn + 5][maxn + 5];
int size_[maxn + 5][maxn + 5];
int sizes[maxn + 5];
void make_size_hor(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n + 1; j++) {
         if (field[i][j] == '.') {
            pre[i][j] = pre[i][j - 1];
            // debug(pre[i][j]);
        } else {
            pre[i][j] = j, size_[i][j] = j - pre[i][j - 1] - 1, sizes[size_[i][j]]++;
            // debug(pre[i][j], size_[i][j], sizes[size_[i][j]]);
        }
        debug(i, j, pre[i][j]);}
        for (int j = n; j >= 1; j--)
         if (field[i][j] == '.') 
         size_[i][j] = size_[i][j + 1];
    }
    for (int i = n; i >= 0; i--) sizes[i] += sizes[i + 1];
}

// int pre[maxn + 5][maxn + 5];
// int size_[maxn + 5][maxn + 5];
// int sizes[maxn + 5];
// void make_size(int n) {
//     for (int j = 1; j <= n; j++) {
//         for (int i = 1; i <= n; i++)
//          if (field[i][j] == '.') pre[i][j] = pre[i][j - 1];
//          else pre[i][j] = j, size_[i][j] = j - pre[i][j - 1] - 1, sizes[size_[i][j]]++;
//         for (int i = n; i >= 1; i--)
//          if (field[i][j] == '.') 
//          size_[i][j] = size_[i + 1][j];
//     }
//     for (int i = n; i >= 0; i--) sizes[i] += sizes[i + 1];
// }

bool check(int n, int x) {
    //all posibble vertical lanes
    for (int i = 1; i <= n; i++) {
        int used = 0;
        int bad = 0;
        auto do_i_use = [&](int j) {
            if (size_[j][i] >= x) {
                int left = i - pre[j][i];
                debug(j, i, size_[j][i], left);
                if (left - 1 < x && size_[j][i] - left < x)
                 return 1;
            }
            return 0;
        };
        for (int j = 1; j <= x; j++) {
            if (do_i_use(j)) used++;
            if (field[j][i] == 'X') bad++;
            debug(j, i, field[j][i], bad);
        }
        debug(used, bad, sizes[x]);
        if (used < sizes[x] && bad == 0) return true;
        for (int j = 1; j + x <= n; j++) {
            used += do_i_use(j + x) - do_i_use(j);
            bad += (field[j + x][i] == 'X') - (field[j][i] == 'X');
            debug(j, i, used, bad, sizes[x]);
            if (used < sizes[x] && bad == 0) return true;
        }
    }
    return false;
}

int bs(int n) {
    int l = 0, r = n;
    while (l < r) {
        int mid = (l + r + 1) / 2;
        if (check(n, mid)) l = mid;
        else r = mid - 1;
    }
    return l;
}

void solve() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++)
         cin >> field[i][j];
        field[i][n + 1] = 'X';
        field[n + 1][i] = 'X';
    }
    field[n + 1][n + 1] = 'X';
    make_size_hor(n);
    // for (int i = 1;i <= n; i++) {
    //     for (int j = 1; j <= n; j++)
    //     //  printf("%d", size_[i][j]);
    //      printf("%c", field[i][j]);
    //     printf("\n");
    // }
    // for (int i = 0; i <= n; i++) debug(i, sizes[i]);
    // for (int i = 0; i <= n; i++) cerr << check(n, i) << "\n";
    // cerr << check(n, 6) << "\n";
    auto a = largest_horizontal(n);
    auto b = largest_vertical(n);
    int mx;
    if (m == 1) mx = max(a.first, b.first);
    else mx = max({bs(n), a.first / 2, a.second, b.first / 2, b.second});
    debug (a, b);
    printf("%d\n", mx);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "waring - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}
