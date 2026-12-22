#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <chrono>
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
#define f first
#define s second
#define inf 2'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define all(x) x.begin(),x.end()
#define maxn 1'000
typedef long long ll;

vector <int> g[maxn + 5];

vector <bool> construct(int n, int a, int b) {
    vector <bool> result(n, false);
    result[a] = true;
    result[b] = true;
    return result;
}

void go(vector <int>& res, int v, int father = -1) {
    res.push_back(v + 1);
    if (g[v].size() == 1) {
        if (father == -1) go(res, g[v][0], v);
        return;
    } else {
        if (g[v][0] == father) go(res, g[v][1], v);
        else go(res, g[v][0], v);
    }
}

vector <pair<int, int> > pairs;

void rozwiaz(int n) {
    srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    if (n == 1) {
        odpowiedz(vector<int>(1, 1));
        return;
    }
    for (int i = 0; i < n; i++)
     for (int j = i + 1; j < n; j++) {
        pairs.push_back({i, j});
    }
    random_shuffle(pairs.begin(), pairs.end());
    for (pair <int, int> i: pairs)
     if (g[i.f].size() < 2)
     if (g[i.s].size() < 2)
     if (zapytaj(construct(n, i.f, i.s)) == 1) {
        g[i.f].push_back(i.s);
        g[i.s].push_back(i.f);
    }
    vector <int> res;
    for (int i = 0; i < n; i++)
     if (g[i].size() < 2) {
        go(res, i);
        break;
    }
    odpowiedz(res);
}