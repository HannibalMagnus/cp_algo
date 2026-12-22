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
#define maxn 1'000'000
typedef long long ll;
typedef long double ld;

vector<int> manacher_odd(string s) {
    int n = s.size();
    s = "$" + s + "^";
    vector<int> p(n + 2);
    int l = 1, r = 1;
    for(int i = 1; i <= n; i++) {
        p[i] = max(0, min(r - i, p[l + (r - i)]));
        while(s[i - p[i]] == s[i + p[i]]) {
            p[i]++;
        }
        if(i + p[i] > r) {
            l = i - p[i], r = i + p[i];
        }
    }
    return vector<int>(begin(p) + 1, end(p) - 1);
}

int arr[maxn + 5];

void extend(string &s, int n) {
    while ((int)s.size() < n) {
        int i = s.size() - 1;
        if (arr[i] == 0) s.push_back((s[i - 1] == '0') ? '1' : '0');
        else s.push_back(s[i - 1]);
    }
}

bool check(string s) {
    int n = s.size();
    auto temp = manacher_odd(s);
    for (int i = 0; i < n; i++)
     if (temp[i] != arr[i] + 1)
     return false;
    return true;
}

vector <string> res;

void solve() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);
    if (n == 1) {
        if (arr[0] == 0) printf("2\n0\n1\n");
        else printf("0\n");
        return;
    }
    string s = "00";
    extend(s, n);
    if (check(s)) res.push_back(s);
    s = "01";
    extend(s, n);
    if (check(s)) res.push_back(s);
    s = "10";
    extend(s, n);
    if (check(s)) res.push_back(s);
    s = "11";
    extend(s, n);
    if (check(s)) res.push_back(s);
    printf("%ld\n", res.size());
    for (auto str: res) {
        for (auto c: str) printf("%c", c);
        printf("\n");
    }
    res.clear();
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    scanf("%d", &t);
    while (t--) solve();
}
