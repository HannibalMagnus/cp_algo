#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#define maxn 20
#define maxs 100000
#define inf 1000000000

using namespace std;

int pi[2 * maxs + 10];
void make_pi(string s) {
    pi[0] = 0;
    for (int i = 1; i < s.size(); i++) {
        int x = pi[i - 1];
        while (x > 0 && s[x] != s[i]) {
            x = pi[x - 1];
        }
        if (s[x] == s[i]) x++;
        pi[i] = x;
    }
}

string names[maxn + 2];
vector <int> name_candidates;

int cost[maxn + 2][maxn + 2];
void make_edge(int a, int b) {
    make_pi(names[b] + " " + names[a]);
    cost[a][b] = names[b].size() - pi[names[a].size() + names[b].size()];
}

int pop_count[1 << maxn];
int make_pop_count(int x) {
    int scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

vector <int> bitmasks;
bool compare(int a, int b) {
    return pop_count[a] <= pop_count[b];
}
void create_bitmasks(int n) {
    for (int i = 0; i < (1 << n); i++) {
        bitmasks.push_back(i);
        pop_count[i] = make_pop_count(i);
    }
    sort(bitmasks.begin(), bitmasks.end(), compare);
}

int dp[(1 << maxn) + 10][maxn + 2];
void clear_dp() {
    for (int i = 0; i < (1 << maxn) + 10; i++) for (int j = 0; j < maxn + 2; j++) dp[i][j] = inf;
}

void set_dp(int bitmask, int v, int n) {
    for (int i = 0; i < n; i++) {
        if ((bitmask & (1 << i)) == 0) {
            dp[bitmask | (1 << i)][i] = min(dp[bitmask | (1 << i)][i], dp[bitmask][v] + cost[v][i]);
        }
    }
}

int main() {
    // ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        cin >> names[i];
    }

    // cerr << "DEBUG\n" << n;
    // for (int i = 0; i < n; i++) {
    //     cout << names[i] << "|";s
    // }
    // cout << "\n";

    for (int i = 0; i < n; i++)
     for (int j = 0; j < n; j++)
     if (i != j) 
    make_edge(i, j);

    create_bitmasks(n);

    clear_dp();
    for (auto bitmask: bitmasks) {
        for (int v = 0; v < n; v++) {
            if((1 << v) == bitmask) dp[bitmask][v] = names[v].size();
            set_dp(bitmask, v, n);
        }
    }

    int mn = inf;
    for (int v = 0; v < n; v++) mn = min(mn, dp[(1 << n) - 1][v]);
    printf("%d\n", mn);
}