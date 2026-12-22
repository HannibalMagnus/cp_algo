#include <iostream>
#include <vector>

using namespace std;

int n, k;
bool visited[200];
vector <int> route;
vector <int> graph[200];

int search(int crossed) {
    // printf("'%d\n", route.back());
    int mx = 0;
    for (auto i: graph[route.back()]) {
        if (!visited[i]) {
            int crossings = 0;
            if (route.size() > 2) {
                for (int j = 1; j < route.size() - 1; j++) {
                    int a = route.back(), b = i, c = route[j], d = route[j - 1];
                    if (c > d) swap(c, d);
                    if (a > b) swap(a, b);
                    if ((a < c && c < b && b < d) || (c < a && a < d && d < b)) crossings++;
                }
            }
            if (crossings + crossed <= k) {
                route.push_back(i);
                visited[i] = true;
                mx = max(mx, search(crossed + crossings) + 1);
                visited[i] = false;
                route.pop_back();
            }
        }
    }
    // printf("\"%d %d\n", route.back(), mx);
    return mx;
}

pair <int, int> search_init() {
    pair<int, int> mx = {0, 0};
    for (int i = 1; i <= n; i++) {
        route.push_back(i);
        visited[i] = true;
        mx = max(mx, {search(false), i});
        visited[i] = false;
        route.pop_back();
    }
    return mx;   
}

int main() {
    scanf("%d%d", &n, &k);
    for (int i = 1; i <= n; i++) {
        int x;
        scanf("%d", &x);
        while (x != 0) {
            graph[i].push_back(x);
            scanf("%d", &x);
        }
    }
    pair <int, int> x = search_init();
    printf("%d\n%d\n", x.first, x.second);
}