#include <bits/stdc++.h>
#pragma GCC optimize("O3", "unroll-loops")
#define pb emplace_back
#define ins insert
#define ssize(x) (int)x.size()
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
#define pii pair <int, int>
#define pll pair <ll, ll>
#define pld pair <ld, ld>
#define st first
#define nd second

using namespace std;
using ll = int_fast64_t;
// using lll = __int128_t;
using ld = long double;
const int oo = 1e9 + 7;
const ll ool = 1e18;
const int mod = 1e9 + 7;

ld dist(pii a, pii b){
    return sqrt((a.st - b.st) * (a.st - b.st) + (a.nd - b.nd) * (a.nd - b.nd));
}

void solve(){
    auto calc = [&](vector <pii> &a, vector <pii> &b){
        int n = ssize(a), m = ssize(b);
        vector <bool> aus(n, 1), bus(m, 1);
        vector <tuple<ld, int, int>> v;
        for(int i = 0; i < n; i ++){
            for(int j = 0; j < m; j ++) v.pb(dist(a[i], b[j]), i, j);
        }
        sort(all(v));
        ld ans = 0;
        int idx = 0;
        while(idx < ssize(v)){
            while(!aus[get<1>(v[idx])] || !bus[get<2>(v[idx])]){
                ++ idx;
                if(idx >= ssize(v)) break;
            }
            ans += get<0>(v[idx]);
            aus[get<1>(v[idx])] = 0;
            bus[get<2>(v[idx])] = 0;
        }
        return ans;
    };
    int n, m, l; cin >> n >> m >> l;
    vector <pii> a(n), b(m), c(l);
    for(auto &[x, y]: a) cin >> x >> y;
    for(auto &[x, y]: b) cin >> x >> y;
    for(auto &[x, y]: c) cin >> x >> y;
    cout << fixed << setprecision(8) << calc(a, b) + calc(a, c) << '\n';
}

signed main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    int t; t = 1;
    // cin >> t;
    while(t --) solve();
    return 0;
}