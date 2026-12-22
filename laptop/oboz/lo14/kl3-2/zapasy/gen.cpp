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
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 1'000'000'000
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
#define maxn
typedef long long ll;
typedef long double ld;

int random(int a, int b) {return rand() % (b - a + 1) + a;}

multiset <int> st;

signed main(int argc, char **argv) {
    if (argc >= 2) srand(atoi(argv[1]));
    else srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    int n = random(1, 10);
    cout << n << "\n";
    for (int i = 0; i < n; i++) {
        int x = random(1, 20);
        st.insert(x);
        cout << x << ((i < n - 1)? " " : "");
    }
    cout << "\n";
    int m = random(1, 10);
    cout << m << "\n";
    for (int i = 0; i < m; i++) {
        int t = random(1, 3 - (st.size() == 0));
        if (t == 1) {
            int a = random(1, 30);
            int b = random(a, 50);
            cout << t << " " << a << " " << b << "\n";
        } else if (t == 2) {
            int x = random(1, 20);
            st.insert(x);
            cout << t << " " << x << "\n";
        } else {
            auto x = st.lower_bound(random(1, 20));
            if (x == st.end()) x--;
            cout << t << " " << *x << "\n";
            st.erase(x);
        }
    }
    return 0;
}
