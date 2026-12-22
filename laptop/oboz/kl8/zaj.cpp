#include <iostream>

using namespace std;

int tab[15004][15004];
int a[15004];
int b[15004];

int main() {
    int n, m;
    cin>>n>>m;
    for (int i=0; i<n; i++) {
        cin>>a[i];
    }    
    for (int i=0; i<m; i++) {
        cin>>b[i];
    }
    for (int i=0; i<n; ++i) {
        for (int j=0; j<m; ++j) {
            if (a[i]==b[j]) {
                tab[i][j]=tab[i-1][j-1]+1;
            }
            else {
                tab[i][j]=max(tab[i-1][j], tab[i][j-1]);
            }
        }
    }
    cout<<tab[n-1][m-1];
    return 0;
}