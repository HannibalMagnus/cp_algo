#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include "rob.h"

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
// #define DEBUG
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
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define all(x) x.begin(),x.end()
#define maxn
typedef long long ll;

bool check(int l, int r, int n, int x, int ex) {
    vector <bool> temp(n, false);
    for (int i = l; i <= r; i++) temp[i] = true;
    temp[ex] = false;
    temp[x] = false;
    int tr = 0;
    for (int i = 0; i < n; i++) tr += temp[i];
    if (tr == 0) return false;
    int scr;
    if (tr == 1) scr = 1;
    else scr = zapytaj(temp);
    temp[x] = true;
    scr -= zapytaj(temp);
    return scr + 1;
}

int bs(int x, int ex, int n) {
    if (!check(0, n - 1, n, x, ex)) {
        debug(x + 1, "end node");
        return -1;
    }
    int l = 0, r = n - 1;
    while (l < r) {
        debug(x+1, ex+1, l+1, r+1);
        int mid = (l + r) / 2;
        if (check(l, mid, n, x, ex)) r = mid;
        else l = mid + 1;
    }
    debug(x + 1, l + 1);
    return l;
}

// vector <int> g[maxn + 5];

void post(int x, int ex, int n, vector<int>& res) {
    int nxt = bs(x, ex, n);
    if (nxt != -1) post(nxt, x, n, res);
    res.push_back(x + 1);
}

void pre(int x, int ex, int n, vector<int>& res) {
    res.push_back(x + 1);
    int nxt = bs(x, ex, n);
    if (nxt != -1) pre(nxt, x, n, res);
}

void rozwiaz(int n) {
    if (n == 1) {
        odpowiedz(vector<int>(1, 1));
        return;
    }
    vector <int> g;
    vector <bool> temp(n, false);
    temp[0] = true;
    for (int i = 1; i < n; i++) {
        temp[i] = true;
        if (zapytaj(temp) == 1) g.push_back(i);
        // debug(i, temp, g);
        temp[i] = false;
    }
    // debug(g);
    vector <int> res;
    post(g[0], 0, n, res);
    res.push_back(1);
    if (g.size() == 2) pre(g[1], 0, n, res);
    debug(res);
    odpowiedz(res);
    return;
}
