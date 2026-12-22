#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>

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
typedef long long ll;

int trees[1000][1000];

int score(int x1, int y1, int x2, int y2) {
    int scr = 0;
    for (int i = y1; i <= y2; i++)
     scr += trees[x1][i] + trees[x2][i];
    for (int i = x1 + 1; i < x2; i++)
     scr += trees[i][y1] + trees[i][y2];
    return scr;
}

signed main() {
    int n;
    scanf("%d", &n);
    while (n--) {
        int x, y;
        scanf("%d%d", &x, &y);
        trees[x][y]++;
    }
    int t;
    scanf("%d", &t);
    while (t--) {
        int x1, y1, x2, y2;
        scanf("%d%d%d%d", &x1, &y1, &x2, &y2);
        printf("%d\n", score(x1, y1, x2, y2));
    }
}
