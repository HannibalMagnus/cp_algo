#include <iostream>
#include <algorithm>

using namespace std;

int tab[1000006];
int dp[1000006];
int ind[1000006];
int n;

int binSearch(int arr[], int l, int r, int x) {
    if (r >= l) {
        int mid = (l+r)/2;
        if (arr[mid] == x) {
            return mid;
        }
        if (arr[mid] > x) {
            return binSearch(arr, l, mid - 1, x);
        }
        return binSearch(arr, mid + 1, r, x);
    }
    if (l==n) {
        return r;
    }
    if (arr[r]<x&&arr[l]>x) {
        return r;
    }
    return l;
}

int main() {
    int m;
    cin>>n>>m;
    for (int i=0; i<n; i++) {
        cin>>tab[i];
    }
    dp[0]=tab[0];
    for (int i=1; i<n; i++) {
        dp[i]=max(dp[i-1], tab[i]);
    }
    ind[n-1]=n;
    for (int i=n-2; i>=0; i--) {
        if (dp[i+1]==dp[i]) {
            ind[i]=ind[i+1];
        } else {
            ind[i]=i+1;
        }
    }
    for (int i=0; i<m; i++) {
        int t;
        cin>>t;
        if (tab[0]>=t) {
            cout<<"0\n";
        } else {
            int r = binSearch(dp, 0, n-1, t-1);
            cout<<ind[r]<<"\n";
        }
    }
}