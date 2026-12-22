#include <iostream>

using namespace std;

int main () {
    int n, k, s=0, c=0;
    cin>>n>>k;
    for (int i=0; i<n; i++) {
        int t;
        cin>>t;
        if (s+t>k) {
            c++;
            s=t;
        } else {
            s+=t;
        }
    }
    cout<<c;
}