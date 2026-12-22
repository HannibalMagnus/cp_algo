#include <iostream>
#include <algorithm>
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
#define maxn 1000
typedef long long ll;
typedef long double ld;

vector <char> review1 = {'0'};
vector <char> review2 = {'0'};

bool check(int a, int b) {
    int balance = 0;
    for (int i = a; i <= b; i++) {
        if (review1[i] == 'T') balance++;
        if (review2[i] == 'T') balance--;
    }
    return balance == 0;
}

void solve() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        char c;
        int temp;
        cin >> c >> temp;
        while(temp--) review1.push_back(c);
    }
    int m;
    scanf("%d", &m);
    for (int i = 0; i < m; i++){
        char c;
        int temp;
        cin >> c >> temp;
        while (temp--) review2.push_back(c);
    }
    int s = min(review1.size(), review2.size()) - 1;
    debug(review1);
    debug(review2);
    debug(s);
    int scr = 0;
    for (int i = 1; i <= s; i++)
     for (int j = i; j <= s; j++)
     if (check(i, j))
     scr = max(scr, j - i + 1);
    printf("%d\n", scr);
}

signed main() {
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}
