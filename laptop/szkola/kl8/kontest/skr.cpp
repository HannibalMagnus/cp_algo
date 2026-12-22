#include <iostream>

using namespace std;

int tab[1000006];

int main() {
    long long n, k, c=0, s=0;
    cin>>n>>k;
    for (int i=0; i<n; i++) {
        cin>>tab[i];
        s+=(tab[i]-1)/2;
    }
    c+=n;
    if (s>=k) {
        c+=2*k-1;
    } else {
        k-=s;
        c+=2*s;
        c+=k;
    }
    cout<<c;
}