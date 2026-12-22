#include <iostream>
#include <vector>

using namespace std;

vector <int> g[100005];
bool visited[100005];

void pre(int v) {
    cout<<v<<" ";
    for (auto i: g[v]) {
        pre(i);
    }
}

void post(int v) {
    for (auto i: g[v]) {
        post(i);
    }
    cout<<v<<" ";
}

void in(int v) {
    if (g[v].empty()) {
        cout<<v<<" ";
    } else {
        in(g[v][0]);
        cout<<v<<" ";
        in(g[v][1]);
    }
}

using namespace std;

int main() {
    int n;
    cin>>n;
    for (int i=1; i<n; i++) {
        int t;
        cin>>t;
        g[t].push_back(i);
    }
    pre(0);
    cout<<"\n";
    post(0);
    cout<<"\n";
    in(0);
}