#include <iostream>
#include <unordered_map>
#include <vector>
typedef long long ll;

using namespace std;

unordered_map <int, pair<int, int>> mp;

int main() {
    int k;
    scanf("%d", &k);
    for (int j = 1; j <= k; j++) {
        int n;
        scanf("%d", &n);
        vector<int> v(n);
        int sm = 0;
        for (int i = 0; i < n; i++) {
            scanf("%d", &v[i]);
            sm += v[i];
        }
        // cerr << "sm = " << sm << "\n";
        for (int i = 0; i < n; i++){
            if (mp[sm - v[i]].first) {
                printf("YES\n");
                printf("%d %d\n", mp[sm - v[i]].first, mp[sm - v[i]].second);
                printf("%d %d\n", j, i + 1);
                return 0;
            }
        }
        for (int i = 0; i < n; i++) {
            mp[sm - v[i]] = {j, i + 1};}
    }
    printf("NO\n");
}
//Maciej Boroń