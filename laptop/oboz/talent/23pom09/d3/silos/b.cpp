#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <cmath>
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
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define all(x) x.begin(),x.end()
#define epsilon 0.00000001
#define maxn 50'000
typedef long long ll;
typedef long double ld;

pair <int, int> robot_parts[maxn + 5];

bool check(pair <ld, ld> part1, pair <ld, ld> part2, ld r) {
    int dx = part1.first - part2.first;
    int dy = part1.second - part2.second;
    if (dx == 0)
     return abs(part1.first) > r;
    if (dy == 0)
     return abs(part1.second) > r;
    ld c = part1.first * dy - part1.second * dx;
    ld a = -c / dx;
    ld b = c / dy;
    ld h = (a * b) / sqrt(a * a + b * b);
    // debug(part1, part2);
    // debug(dx, dy, a, b, c, h);
    return abs(h) > r;
}

signed main() {
    int n, r;
    scanf("%d%d", &n, &r);
    for (int i = 1; i <= n; i++)
     scanf("%d%d", &robot_parts[i].first, &robot_parts[i].second);
    int scr = 0;
    for (int i = 1; i <= n; i++)
     for (int j = i + 1; j <= n; j++)
     if(check(robot_parts[i], robot_parts[j], r))
     scr++;
    printf("%d\n", scr);
}