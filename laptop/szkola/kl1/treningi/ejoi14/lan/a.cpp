#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
typedef long long ll;

using namespace std;

int popcount(ll bitmask) {
    int count = 0;
    for (int i = 0; i < 63; i++) if (bitmask & (1 << i)) count++;
    return count;
}

struct mountain {
    int a;
    int b;
    int c;
};

vector <ll> masks;
priority_queue <pair <int, pair <int, int>>> edges;
mountain mountains[55];
pair <int, int> cities[100005];
ll bitmasks[100005];

//union-find algorithm
int unifind[200005];

int find(int x) {
    if (unifind[x] == x) return x;
    return unifind[x] = find(unifind[x]);
}

void uni(int a, int b) {
    unifind[find(a)] = find(b);
}

int main() {
    //reading cities
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d%d", &cities[i].first, &cities[i].second);
    }

    //reading mountains
    int m;
    scanf("%d", &m);
    for (int i = 0; i < m; i++) {
        scanf("%d%d%d", &mountains[i].a, &mountains[i].b, &mountains[i].c);
    }

    //generating bitmasks
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (mountains[j].a * cities[i].first + mountains[j].b * cities[i].second + mountains[j].c > 0) bitmasks[i] += 1 << j;
        }
    }

    //merging same bitmasks
    sort(bitmasks, bitmasks + n);
    masks.push_back(bitmasks[0]);
    for (int i = 1; i < n; i++) {
        if (bitmasks[i] == masks[masks.size() - 1]) continue;
        masks.push_back(bitmasks[i]);
    }
    int l = masks.size();

    //creating edges
    for (int i = 0; i < l; i++) {
        for (int j = 0; j < l; j++) {
            edges.push({-popcount(masks[i] ^ masks[j]), {i, j}});
        }
    }

    //aplying mst
    int cost = 0, edge_quant = 0;
    while (edge_quant < m) {
        int c = -edges.top().first;
        int i = edges.top().second.first;
        int j = edges.top().second.second;
        edges.pop();
        if (find(i) != find(j)) {
            //ading edgde
            edge_quant++;
            cost += c;
            uni(i, j);
        }
    }

    //printing output
    printf("%d\n", cost);
}