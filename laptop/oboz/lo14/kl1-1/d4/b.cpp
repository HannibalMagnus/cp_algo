#include <iostream>
#include <vector>
#include <algorithm>
typedef long long ll;

using namespace std;

pair<ll, ll> tab[2137];

bool check(ll b) {
    ll type_a = -1, type_b = -1, cnt_a = 0, cnt_b = 0;
    for (ll i = 0; (1 << i) <= b; i++) {
        if ((1 << i) & b) {
            if (tab[i].first != type_a && tab[i].first != type_b) {
                if (type_a == -1) type_a = tab[i].first;
                else if (type_b == -1) type_b = tab[i].first;
                else return false;
            }
            if (tab[i].first == type_a) cnt_a++;
            if (tab[i].first == type_b) cnt_b++;
        }
    }
    if (abs(cnt_a - cnt_b) > 1) return false;
    return true;
}

ll sum(ll b) {
    ll sm = 0;
    for (ll i = 0; (1 << i) <= b; i++) {
        if ((1 << i) & b) sm += tab[i].second;
    }
    return sm;
}

ll type_cnt[1000006];
vector <ll> types;
vector <ll> types_sum[1000006];
void set_sum(ll type) {
    sort(types_sum[type].begin(), types_sum[type].end(), greater<ll>());
    for (ll i = 1; i < types_sum[type].size(); i++) {
        types_sum[type][i] += types_sum[type][i - 1];
    }
}
void print_sum(ll type) {
    for (auto i: types_sum[type]) cerr << i << " ";
    cerr << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    ll n;
    scanf("%lld", &n);
    // O(2^n)---------------------------------------------------------------------------------------------------
    if (n <= 10) {
        for (ll i = 0; i < n; i++) scanf("%lld%lld", &tab[i].first, &tab[i].second);
        ll mx = 0;
        for (ll i = 0; i < (1 << n); i++) {
            if (check(i)) mx = max(mx, sum(i));
        }
        printf("%lld\n", mx);
        return 0;
    }
    //O(n*diff(k))----------------------------------------------------------------------------------------------
    for (ll i = 0; i < n; i++) {
        scanf("%lld%lld", &tab[i].first, &tab[i].second);
        if (type_cnt[tab[i].first] == 0) types.push_back(tab[i].first);
        type_cnt[tab[i].first]++;
        types_sum[tab[i].first].push_back((ll)tab[i].second);
    }
    for (auto type: types) set_sum(type);
    // for (auto type: types) print_sum(type);
    ll mx = 0;
    for (ll i = 0; i < types.size() - 1; i++) {
        for (ll j = i + 1; j < types.size(); j++) {
            ll i_cnt = type_cnt[types[i]] - 1, j_cnt = type_cnt[types[j]] - 1;
            if (i_cnt > j_cnt) {
                // cerr << '`' << types_sum[types[i]][j_cnt + 1] + types_sum[types[j]][j_cnt] << " ";
                mx = max(mx, types_sum[types[i]][j_cnt + 1] + types_sum[types[j]][j_cnt]);
            } else if (i_cnt < j_cnt) {
                // cerr << '"' << types_sum[types[i]][i_cnt] + types_sum[types[j]][i_cnt + 1] << " ";
                mx = max(mx, types_sum[types[i]][i_cnt] + types_sum[types[j]][i_cnt + 1]);
            } else {
                // cerr << "'" << types_sum[types[i]][i_cnt] + types_sum[types[j]][j_cnt] << " ";
                mx = max(mx, types_sum[types[i]][i_cnt] + types_sum[types[j]][j_cnt]);
            }
            // cerr << mx << " " << types[i] << " " << types[j] << "\n";
        }
    }
    // cerr << (sizeof(types_sum) + sizeof(types) + sizeof(type_cnt) + sizeof(tab)) / (1 << 20) << "\n";
    printf("%lld\n", mx);

}