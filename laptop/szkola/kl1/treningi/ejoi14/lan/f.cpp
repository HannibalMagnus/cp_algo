#include <bits/stdc++.h>
using namespace std;
constexpr int LIM = 1e5;
int l[LIM + 10];
int r[LIM + 10];
int ans[35];
int main() {
    int n;
    scanf("%d", &n);
    for(int i = 1; i <= n; i++) {
        scanf("%d%d", &l[i], &r[i]);
    }
    for(int i = 0; i <= 30; i++) {
        vector<pair<int, int> >p(n + 1);
        vector<pair<int, int> >zap;
        for(int j = 1; j <= n; j++) {
            p[j].first = (l[j] % (1 << i));
            p[j].second = (r[j] % (1 << i));
            if(r[j] - l[j] + 1 >= (1 << i)) {
                p[j].first = 0;
                p[j].second = (1 << i) - 1;
            }
            zap.push_back({p[j].first, 1});
            zap.push_back({p[j].second + 1, -1});
        }
        int mx = -1;
        int akt = 0;
        sort(zap.begin(), zap.end());
        for(auto x : zap) {
            akt += x.second;
            mx = max(mx, akt);
        }
        ans[i] = mx;
    }
    int t;
    scanf("%d", &t);
    while(t--) {
        int q;
        scanf("%d", &q);
        int lib = 0;
        for(int j = 0; j <= 30; j++) {
            if(q & (1 << j)) {
                lib = j;
                break;
            }
        }
        printf("%d\n", ans[lib]);
    }
}