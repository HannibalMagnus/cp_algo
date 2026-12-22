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
#define maxn 100'000
typedef long long ll;
typedef long double ld;

vector <int> arr;

void print(vector <int> v1, vector <int> v2) {
    cout << v1.size() << "\n";
    for (int i: v1) cout << i << " ";
    cout << "\n" << v2.size() << "\n";
    for (int i: v2) cout << i << " ";
    cout << "\n";
    exit(0);
}

void partition(int start1, int start2) {
    vector <int> v1, v2;
    vector <int> v = arr;
    swap(v[0], v[start1]);
    swap(v[1], v[start2]);
    v1.push_back(v[0]);
    v1.push_back(v[1]);
    int d = v[1] - v[0];
    int d_end = v[v.size() - 1] - v[v.size() - 2];
    int end_ind = v.size() - 1;
    for (int i = v.size() - 2; i >= 0; i--) {
        if (v[i + 1] - v[i] == d_end) end_ind--;
        else break;
    }
    int v2_d = -1;
    for (int i = 2; i < (int)v.size(); i++) {
        if (v[i] == v1.back() + d) {
            //checking if i can put everything in v2
            if (i == (int)v.size() - 1) {
                if (v2.size() <= 1) {
                    v2.push_back(v[i]);
                    print(v1, v2);
                    exit(0);
                } else if (v[i] - v2.back() == v2_d) {
                    v2.push_back(v[i]);
                    print(v1, v2);
                }
            } else if (i >= end_ind) {
                bool good = false;
                if (v2.size() == 0) good = true;
                else {
                    if (v2.size() == 1) v2_d = v[i] - v2.back();
                    if (v2_d == d_end) good = true;
                }
                if (good) {
                    for (int j = i; j < (int)v.size(); j++) v2.push_back(v[j]);
                    print(v1, v2);
                }
            }
            //can't put in v2
            v1.push_back(v[i]);
        } else {
            //can't put in v1
            if (v2.size() == 0) v2.push_back(v[i]);
            else if (v2.size() == 1) {
                v2.push_back(v[i]);
                v2_d = v2[1] - v2[0];
            } else {
                if (v[i] - v2.back() == v2_d) v2.push_back(v[i]);
                else return;
            }
        }   
    }
    if (v2.size() == 0) {
        v2.push_back(v1.back());
        v1.pop_back();
    }
    auto sub_check = [&](vector <int> &x) {
        if (x.size() == 1) return true;
        int dx = x[1] - x[0];
        for (int i = 1; i < (int)x.size(); i++) 
         if (x[i] - x[i - 1] != dx)
         return false;
        return true;
    };
    if (sub_check(v1) && sub_check(v2)) print(v1, v2);
}

void solve() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        arr.push_back(x);
    }
    if (n == 2) {
        cout << "1\n" << arr[0] << "\n1\n" << arr[1] << "\n";
        exit(0);
    }
    sort(all(arr));
    partition(0, 1);
    partition(1, 2);
    partition(0, 2);
    cout << -1 << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}