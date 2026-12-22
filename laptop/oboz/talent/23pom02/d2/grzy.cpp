#include <iostream>
#include <vector>
#include <queue>

using namespace std;

vector <pair <int, char> > g[30];
vector <char> letters = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z'};
vector < pair <char, pair <char, char> > > changes;

int code(int a, int b, char c) {
    return 10000 * a + 100 * b + (int)(c - 'A');
}

pair <pair <int, int>, char> uncode(int x) {
    return {{x / 10000, (x / 100) % 100}, (char)(x % 100 + 'A')};
}

vector <char> merge_letters(char a, char b) {
    vector <char> result;
    for (auto x: changes)
     if (x.second.first == a && x.second.second == b)
     result.push_back(x.first);
    return result;
}

int costs[1000000];
bool visited[1000000];

vector <pair <int, int> > go_out(int base, int n) {
    vector <pair <int, int> > result;
    int a = uncode(base).first.first;
    int b = uncode(base).first.second;
    char c = uncode(base).second;
    int p = letters.size();
    for (int i = 1; i <= n; i++)
     for (int j = 0; j < p; j++)
     if (costs[code(b, i, letters[j])])
     if (!visited[code(b, i, letters[j])])
     if (merge_letters(c, letters[j]).size() > 0)
     for (auto x: merge_letters(c, letters[j]))
     result.push_back({costs[code(b, i, letters[j])] + costs[code(a, b, c)], code(a, i, x)});
    return result;
}

priority_queue <pair <int, int> > pq;

void dijkstra(int n) {
    for (int i = 1; i <= n; i++)
     for (auto v: g[i]) {
        pq.push({1, code(i, v.first, v.second)});
        visited[code(i, v.first, v.second)] = true;
    }
    while (!pq.empty()) {
        auto x = pq.top();
        pq.pop();
        if (!visited[x.second]) {
            visited[x.second] = true;
            // int a = uncode(x.second).first.first;
            // int b = uncode(x.second).first.second;
            // char c = uncode(x.second).second;
            auto out_going = go_out(x.second, n);
            for (auto i: out_going) pq.push(i);
        }
    }
}

int main() {
    int p;

}