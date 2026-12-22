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
auto operator<<(ostream& o, const string& x) -> decltype(x.end(), o) {
    for (const auto& e : x) {
        o << e;
    }
    return o;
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
#define pii  pair<int,int> 
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define decrease(x) x,vector<x>,greater<x>
#define maxn 1'000
typedef long long ll;
typedef long double ld;

unordered_map <ll, bool> visited;
ll comp(int left, int right) {
    //kompresuje obie połówki do jednej liczby
    return ((ll)left << 20) + right;
}

int add(int mask, int x) {
    //dodaje x do połówki, łącząc elementy
    while (mask & (1 << x)) {
        mask ^= (1 << x);
        x++;
    }
    mask ^= (1 << x);
    return mask;
}

bool valid(int mask, int x) {
    //spradza czy można dołożyć element x do połówki
    for (int i = 0; i < x; i++) 
     if (mask & (1 << i))
     return false;
    return true;
}

tuple <int, int, int, int> merge(int left, int right) {
    // sprawdzam czy największe elementy z obu stron da się połączyć, zwraca możliwości na wrzucenie większego do lewej i do prawej
    if (left == 0 || right == 0) return {left, right, left, right};
    int lbig = 31 - __builtin_clz(left);
    int rbig = 31 - __builtin_clz(right);
    if (lbig == rbig) {
        left ^= 1 << lbig;
        right ^= 1 << rbig;
        return {left | (1 << (lbig + 1)), right, left, right | (1 << (rbig + 1))};
    }
    return {left, right, left, right};
}

string conv(int left, int right) {
    //do debugu, zmienia obie połówki na zapis bitowy
    string s1;
    while (left > 0) {
        s1.push_back(left % 2 + '0');
        left /= 2;
    }
    string s2;
    while (right > 0) {
        s2.push_back(right % 2 + '0');
        right /= 2;
    }
    reverse(all(s1));
    reverse(all(s2));
    return s1 + '|' + s2;
}

pii swap_biggest(int bigger, int smaller) {
    if (smaller == 0) return {0, bigger};
    int big = 31 - __builtin_clz(bigger);
    int sbig = 31 - __builtin_clz(smaller);
    if (sbig == big) return {bigger, smaller};
    return {bigger ^ (1 << big), smaller ^ (1 << big)};
}

int n;
int arr[maxn + 5];
vector <bool> decisions;
vector <string> res;
void bt(int left = 0, int right = 0, int i = 1) {
    //główny backtrack
    //left - maska bitowa lewej połówki
    //right - maska bitowa prawej połówki
    //i - index elementu który będę dodawał
    debug(conv(left, right), i);
    if (visited[comp(left, right)]) return;
    visited[comp(left, right)] = true;
    // if (__builtin_popcount(left) == 1 && right == 0) bt(right, left, i);
    if (left > right) {
        auto [l, r] = swap_biggest(left, right);
        bt(l, r, i);
    }
    if (i == n + 1) {
        if (__builtin_popcount(left) + __builtin_popcount(right) == 1) {
            res.push_back("");
            for (auto d: decisions)
             res.back().push_back(d? 'P' : 'L');
        }
        return;
    }
    int x = arr[i];
    //dodaje do lewej połówki
    if (valid(left, x)) {
        debug("adding left");
        int new_left = add(left, x);
        decisions.push_back(false);
        auto [l1, r1, l2, r2] = merge(new_left, right);
        bt(l1, r1, i + 1);
        bt(l2, r2, i + 1);
        decisions.pop_back();
    }
    //dodaje do prawej połówki
    if (valid(right, x)) {
        debug("adding right");
        int new_right = add(right, x);
        decisions.push_back(true);
        auto [l1, r1, l2, r2] = merge(left, new_right);
        bt(l1, r1, i + 1);
        bt(l2, r2, i + 1);
        decisions.pop_back();
    }
}

void solve() {
    scanf("%d", &n);
    //wczytując elementy zamienia je od razu na logarytm
    for (int i = 1; i <= n; i++) {
        scanf("%d", &arr[i]);
        arr[i] = 31 - __builtin_clz(arr[i]);
    }
    bt();
    if (res.size() > 0) {
        sort(all(res));
        cout << res[0] << "\n";
    } else printf("NIE\n");
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
