#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int root = 0;
vector<int> son[100005];
int min_tree[100005];
bool ball[100005];
int nxt[100005][20];
priority_queue <pair<int, int>> pq;
int order_index[100005];
int index = 100005;

int mn_tr(int v) {
    if (son[v].size() == 0) {
        min_tree[v] = v;
        return v;
    }
    int mn = v;
    for (int i = 0; i < son[v].size(); i++) mn = min(mn, mn_tr(son[v][i]));
    min_tree[v] = mn;
    return mn;
}

// int add(int n) {
//     int v = root;
//     while (n > 0) {
//         if (son[v].size() == 0) {
//             ball[v] = true;
//             n--;
//             if (n > 0) v = nxt[v][0];
//         } else if (son[v].size() == 1) {
//             if (ball[son[v][0]]) {
//                 ball[v] = true;
//                 n--;
//                 if (n > 0) v = nxt[v][0];
//             } else v = son[v][0];
//         } else {
//             int mn = 100005, mns = -1;
//             for (int i: son[v]) {
//                 if (min_tree[i] < mn && !ball[i]) {
//                     mn = min_tree[i];
//                     mns = i;
//                 }
//             }
//             if (mns == -1) {
//                 ball[v] = true;
//                 n--;
//                 if (n > 0) v = nxt[v][0];
//             } else v = mns;
//         }
//     }
//     return v;
// }

void dfs(int v) {
    vector <pair<int, int>> vec;
    for (int i: son[v]){
        vec.push_back({-min_tree[i], i});
    }
    sort(vec.begin(), vec.end());
    while (!vec.empty()) {        
        auto vl = vec[vec.size()-1];
        vec.pop_back();
        dfs(vl.second);
    }
    pq.push({index, v});
    order_index[v] = index;
    index--;
    return;
}

int add(int n) {
    int last_added = -1;
    while (n--) {
        last_added = pq.top().second;
        ball[last_added] = true;
        pq.pop();
    }
    return last_added;
}

int del(int v) {
    int n = 0;
    for (int j = 19; j >= 0; j--) {
        if (ball[nxt[v][j]]) {
            v = nxt[v][j];
            n += 1 << j;
        }
    }
    ball[v] = false;
    pq.push({order_index[v], v});
    return n;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;
        if (a == 0) root = i;
        else {
            nxt[i][0] = a;
            son[a].push_back(i);
        }
    }
    // for (int i = 1; i <= n; i++) {
    //     cout << "\n" << i << "---------\n";
    //     for (int j: son[i]) {
    //         cout << j << " ";
    //     }
    // }
    mn_tr(root);
    dfs(root);
    for (int j = 1; j < 20; j++) {
        for (int i = 1; i <= n; i++) {
            nxt[i][j] = nxt[nxt[i][j-1]][j-1];
        }
    }
    while (q--) {
        int type, x;
        cin >> type >> x;
        if (type == 1) {
            cout << add(x) << "\n";
        } else {
            cout << del(x) << "\n";
        }
    }
}