#include <iostream>
#include <stack>

using namespace std;

pair <int, int> tab[200005];

int dpl[200005], dpr[200005];
stack <pair <int, int>> st;

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d%d", &tab[i].first, &tab[i].second);
    dpl[0] = 0;
    st.push({0, 0});
    for (int i = 1; i < n; i++) {
        int mn = i;
        while (!st.empty()) {
            if (abs(tab[st.top().first].first - tab[mn].first) > tab[mn].second) break;
            mn = min(mn, st.top().second);
            st.pop();
        }
        st.push({i, mn});
        dpl[i] = mn;
    }
    while(!st.empty()) st.pop();
    dpr[n - 1] = n - 1;
    st.push({n - 1, n - 1});
    for (int i = n - 2; i >= 0; i--) {
        int mx = i;
        while (!st.empty()) {
            if (abs(tab[st.top().first].first - tab[mx].first) > tab[mx].second) break;
            mx = max(mx, st.top().second);
            st.pop();
        }
        st.push({i, mx});
        dpr[i] = mx;
    }
    for (int i = 0; i < n; i++) printf("%d %d\n", dpl[i], dpr[i]);
    return 0;
}