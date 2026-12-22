#include <iostream>

using namespace std;

int eleph[100][100];
int elephring[100][100];

int main() {
    int n, k;
    cin>>k>>n;
    for (int i=0; i<n; i++) {
        for (int j=0; j<k; j++) {
            cin>>eleph[i][j];
        }
    }
    for (int i=0; i<k-1; i++) {
        elephring[n-1][i+1]=eleph[n-1][i];
    }
    for (int i=0; i<n-1; i++) {
        elephring[i+1][0]=eleph[i][0];
    }
    for (int i=k-1; i>0; i--) {
        elephring[0][i-1]=eleph[0][i];
    }
    for (int i=n-1; i>0; i--) {
        elephring[i-1][k-1]=eleph[i][k-1];
    }
    for (int i=0; i<n; i++) {
        for (int j=0; j<k; j++) {
            if (i==0||j==0||i==n-1||j==k-1) {
                cout<<elephring[i][j]<<" ";
            } else {
                cout<<eleph[i][j]<<" ";
            }
        }
        cout<<"\n";
    }
}