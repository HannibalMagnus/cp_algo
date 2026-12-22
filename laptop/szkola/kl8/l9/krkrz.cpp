#include <iostream>

using namespace std;

char s[1003][1003];
bool visited[1003][1003];
void dfs(int x, int y) {
    visited[x][y]=true;
    if (!visited[x+1][y]&&s[x+1][y]=='X') {
        dfs(x+1, y);
    }
    if (!visited[x][y+1]&&s[x][y+1]=='X') {
        dfs(x, y+1);
    }
    if (!visited[x-1][y]&&s[x-1][y]=='X') {
        dfs(x-1, y);
    }
    if (!visited[x][y-1]&&s[x][y-1]=='X') {
        dfs(x, y-1);
    }
}

int main() {
    int t;
    cin>>t;
    while (t--) {
        int n, c=0;
        cin>>n;
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) {
                cin>>s[i][j];
            }
        }
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) {
                if (s[i][j]=='X'&&!visited[i][j]) {
                    dfs(i, j);
                    c++;
                }
            }
        }
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) {
                s[i][j]='.';
                visited[i][j]=false;
            }
        }
        cout<<c<<"\n";
    }
}