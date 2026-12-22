#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>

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
#define check(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define check(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define mod 998'244'353
#define mod2 1'000'000'009
#define maxn 300'000
typedef long long ll;

vector <int> y_trees[maxn + 3];
vector <int> x_trees[maxn + 3];
pii temp_trees[maxn + 3];

unordered_map <int, bool> y_exists;
unordered_map <int, int> y_scale;
unordered_map <int, bool> x_exists;
unordered_map <int, int> x_scale;

void make_scale() {
    int i = 1;
    for (auto y: y_exists) {
        y_scale[y.first] = i++;
    }
    i = 1;
    for (auto x: x_exists) {
        x_scale[x.first] = i++;
    }
}

int bs(vector <int> &v, int x) {
    int l = 0, r = v.size() - 1;
    while (l < r) {
        int mid = (l + r) / 2;
        if (v[mid] > x) r = mid;
        else l = mid + 1;
    }
    if (v[l] <= x) l++;
    return l;
}

int score(int x1, int y1, int x2, int y2) {
    int scr = 0;
    if (y_exists[y1])
     scr += bs(y_trees[y_scale[y1]], x2) - bs(y_trees[y_scale[y1]], x1 - 1);
    debug(bs(y_trees[y_scale[y1]], x2), bs(y_trees[y_scale[y1]], x1 - 1));
    debug(scr);
    if (y_exists[y2])
     scr += bs(y_trees[y_scale[y2]], x2) - bs(y_trees[y_scale[y2]], x1 - 1);
    debug(bs(y_trees[y_scale[y2]], x2), bs(y_trees[y_scale[y2]], x1 - 1));
    debug(scr);
    if (x_exists[x1])
     scr += bs(x_trees[x_scale[x1]], y2 - 1) - bs(x_trees[x_scale[x1]], y1);
    debug(bs(x_trees[x_scale[x1]], y2 - 1), bs(x_trees[x_scale[x1]], y1));
    debug(scr);
    if (x_exists[x2])
     scr += bs(x_trees[x_scale[x2]], y2 - 1) - bs(x_trees[x_scale[x2]], y1);
    debug(bs(x_trees[x_scale[x2]], y2 - 1), bs(x_trees[x_scale[x2]], y1));
    debug(scr);
    return scr;
}

signed main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int x, y;
        scanf("%d%d", &x, &y);
        y_exists[y] = true;
        x_exists[x] = true;
        temp_trees[i] = {x, y};
    }
    make_scale();
    debug(y_scale);
    debug(x_scale);
    for (auto i: temp_trees) {
        y_trees[y_scale[i.second]].push_back(i.first);
    }
    for (int i = 1; i <= n; i++) {
        sort(y_trees[i].begin(), y_trees[i].end());
        debug(i, y_trees[i]);
    }
    for (auto i: temp_trees) {
        x_trees[x_scale[i.first]].push_back(i.second);
    }
    for (int i = 1; i <= n; i++) {
        sort(x_trees[i].begin(), x_trees[i].end());
        debug(x_trees[i], i);
    }
    int t;
    scanf("%d", &t);
    while (t--) {
        int x1, y1, x2, y2;
        scanf("%d%d%d%d", &x1, &y1, &x2, &y2);
        printf("%d\n", score(x1, y1, x2, y2));
    }
}
