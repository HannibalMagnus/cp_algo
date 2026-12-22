#include <iostream>
#include <vector>
#include <queue>
#include <list>

using namespace std;

class Graph
{
    int V;    // No. of vertices
    list<int> *adj;    // Pointer to an array containing adjacency lists
    bool isCyclicUtil(int v, bool visited[], bool *rs);  // used by isCyclic()
public:
    Graph(int V);   // Constructor
    void addEdge(int v, int w);   // to add an edge to graph
    bool isCyclic();    // returns true if there is a cycle in this graph
};
 
Graph::Graph(int V)
{
    this->V = V;
    adj = new list<int>[V];
}
 
void Graph::addEdge(int v, int w)
{
    adj[v].push_back(w);
}
 
bool Graph::isCyclicUtil(int v, bool visited[], bool *recStack)
{
    if(visited[v] == false)
    {
        visited[v] = true;
        recStack[v] = true;
        list<int>::iterator i;
        for(i = adj[v].begin(); i != adj[v].end(); ++i)
        {
            if ( !visited[*i] && isCyclicUtil(*i, visited, recStack) )
                return true;
            else if (recStack[*i])
                return true;
        }
 
    }
    recStack[v] = false;
    return false;
}

bool Graph::isCyclic()
{
    bool *visited = new bool[V];
    bool *recStack = new bool[V];
    for(int i = 0; i < V; i++)
    {
        visited[i] = false;
        recStack[i] = false;
    }
    for(int i = 0; i < V; i++)
        if (isCyclicUtil(i, visited, recStack))
            return true;
 
    return false;
}

vector <int> g[100005];
int st[100005];
bool vis[100005];
queue <int> q;

int check(int n, int m) {
    Graph ic(n);
    for (int i=0; i<m; i++) {
        int a, b;
        cin>>a>>b;
        g[a].push_back(b);
        st[b]++;
        ic.addEdge(a-1, b-1);
    }
    if (ic.isCyclic()) {
        cout<<"NIE";
        return 0;
    }
    for (int i=1; i<=n; i++) {
        if (st[i]==0) {
            q.push(i);
        }
    }
    if (q.size()>1) {
        cout<<"NIE";
        return 0;
    }
    while (!q.empty()) {
        int v=q.front();
        q.pop();
        int c=0;
        for (auto i: g[v]) {
            st[i]--;
            if (st[i]==0) {
                c++;
                q.push(i);
            }
        }
        if (c>1) {
            cout<<"NIE\n";
            return 0;
        }
    }
    cout<<"TAK\n";
    return 0;
}

int main() {
    int t;
    cin>>t;
    int n, m;
    cin>>n>>m;
    check(n, m);
    for (int i=1; i<=n; i++) {
        vis[i]=false;
        g[i].resize(0);
        st[i]=0;
    }
    while (!q.empty()) {
        q.pop();
    }
}