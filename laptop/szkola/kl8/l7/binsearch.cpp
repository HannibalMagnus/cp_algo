#include <iostream>

using namespace std;

int tab[1000000];

int binsearch(int n, int p, int k) {
    int mid=(p+k)/2;
    if(tab[mid]<=n&&tab[mid+1]>n){
        return mid+1;
    }else if(p==k-1){
        if(tab[k]<=n&&tab[k+1]>n){
            return k+1;
        }else{
            return k;
        }
    }else if(tab[mid+1]<=n){
        p=mid+1;
    }else{
        k=mid;
    }
    return binsearch(n, p, k);
}

int main() {
    int n;
    cin>>n;
    for (int i=0; i<n; i++) {
        cin>>tab[i];
    }
    int m;
    cin>>m;
    for (int i=0; i<m; i++) {
        int x;
        cin>>x;
        cout<<n-binsearch(x, 0, n-1)<<" ";
    }
}