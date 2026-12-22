#include <iostream>
#include <queue>
typedef std::deque<std::pair<int,int>> qpii;

using namespace std;

qpii q;

void empty(qpii &q, int d) {
    while (!q.empty()) {
        if (q.front().second <= d) {
            d -= q.front().second;
            q.pop_front();
        } else {
            auto temp = q.front();
            temp.second -= d;
            q.pop_front();
            q.push_front(temp);
            break;
        }
    }
}

int main() {
    int cost = 0;
    int p;
    scanf("%d", &p);
    int fill = 0;
    int n;
    scanf("%d", &n);
    while (n--) {
        int c, d;
        scanf("%d%d", &c, &d);
        if (!q.empty()) {
            while (q.back().first > c) {
                fill -= q.back().second;
                cost -= q.back().first * q.back().second;
                q.pop_back();
                if (q.empty()) break;
            }
        }
        cost += c * (p - fill);
        q.push_back({c, p - fill});
        fill = p;
        empty(q, d);
    }
    while (!q.empty()) {
        cost -= q.back().second * q.back().first;
        q.pop_back();
    }
    printf("%d\n", cost);
}