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
#define assert(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define assert(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define mod 998'244'353
#define mod2 1'000'000'009
typedef long long ll;

bool check(vector <int> v, string s) {
    for (int i = 0; i < (int)s.size(); i++) {
        if ((s[i] == '<' && v[i] > v[i + 1]) ||
            (s[i] == '>' && v[i] < v[i + 1]))
        return false;
    }
    return true;
}

signed main() {
    int n;
    scanf("%d", &n);
    string s;
    cin >> s;
    vector <int> v(n);
    for (int i = 0; i < n; i++) v[i] = i;
    vector <int> vstart = v;
    int scr = check(v, s);
    next_permutation(v.begin(), v.end());
    while (v != vstart) {
        scr += check(v, s);
        next_permutation(v.begin(), v.end());
    }
    printf("%d\n", scr);
}
