#include <iostream>
#include <algorithm>
#include <queue>

using namespace std;

int movies[250005];
queue <int> movies_watched[250005];
priority_queue <int> watchers;
priority_queue <pair <int, pair <int, int>>> events;

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        int beg, end;
        scanf("%d%d", &beg, &end);
        events.push({-beg, {0, i}});
        events.push({-end, {1, i}});
        watchers.push(-i);
    }
    int max_watching = 0;
    while (!events.empty()) {
        int type = events.top().second.first;
        int index = events.top().second.second;
        events.pop();
        if (type == 1) {
            watchers.push(-movies[index]);
        } else {
            int x = -watchers.top();
            watchers.pop();
            max_watching = max(max_watching, x);
            movies[index] = x;
            movies_watched[x].push(index);
        }
    }
    cout << max_watching << "\n";
    for (int i = 1; i <= max_watching; i++) {
        cout << movies_watched[i].size() << " ";
        while (!movies_watched[i].empty()) {
            printf("%d ", movies_watched[i].front());
            movies_watched[i].pop();
        }
        printf("\n");
    }
}