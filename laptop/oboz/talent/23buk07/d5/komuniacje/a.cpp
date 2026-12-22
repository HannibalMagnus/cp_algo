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
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define all(x) x.begin(),x.end()
#define maxk 13
typedef long long ll;

int to_num(string s) {
    int m = 1;
    int scr = 0;
    for (char c: s) {
        if (c == '1') scr += m;
        m *= 2;
    }
    return scr;
}

ll arr[(1 << maxk) + 5];

signed main() {
    cin.tie(0);
    int n, k;
    scanf("%d%d", &n, &k);
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        debug(to_num(s));
        arr[to_num(s)]++;
    }
    ll scr = 0;
    for (int i = 1; i < (1 << k); i++) {
        scr += arr[i] * (arr[i] - 1) / 2;
        for (int j = i + 1; j < (1 << k); j++) 
         if (i & j) {
         scr += arr[i] * arr[j];
    }
    printf("%lld\n", scr);
}
