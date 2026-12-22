#include <assert.h>
#include <iostream>
#include <queue>
#include <vector>
typedef long long ll;

using namespace std;

ll groups[6];
int dist[40004];
bool visited[40004];
vector<int> graph[40004];

int BFS(int v) {
  int cnt = 0;
  queue<int> q;
  q.push(v);
  visited[v] = true;
  dist[v] = 0;

  while (!q.empty()) {
    int current = q.front();
    q.pop();
    if (dist[current] > 2)
      continue;
    cnt++;
    if (v == 1) {
      groups[dist[current]]++;
    } else {
      // cerr << '"' << current << "\n";
      groups[5 - dist[current]]++;
    }

    for (int i : graph[current]) {
      if (visited[i] == false) {
        visited[i] = true;
        dist[i] = dist[current] + 1;
        q.push(i);
      }
    }
  }
  return cnt;
}

int main() {

  int n; // l miast
  int m; // l drog

  cin >> n >> m;

  for (int i = 0; i < m; i++) {
    int a, b;
    cin >> a >> b;
    graph[a].push_back(b);
    graph[b].push_back(a);
  }

  n -= BFS(1) + BFS(2);
  // cerr << '"' << n << "\n";
  if (groups[1] < groups[4]) {
    groups[3] += n;
  } else {
    groups[2] += n;
  }

  ll x = 0;
  // groups[0] = groups[5] = 1;
  assert(groups[0] == 1 && groups[5] == 1);
  // cerr << groups[0] << "\n";
  for (int i = 1; i <= 5; i++) {
    x += ((groups[i] * (groups[i] - 1)) / 2);
    x += groups[i] * groups[i - 1];
    // cerr << groups[i] << "\n";
  }

  cout << x - m << "\n";

  return 0;
}