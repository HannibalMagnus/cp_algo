#include <iostream>

using namespace std;

int main() {
    int t;
    cin>>t;
    while (t--) {
        int n, c=0, m=0;
        cin>>n;
        int x=n;
        while (x>0) {
            if (x%10!=0) {
                c++;
            }
            x/=10;
        }
        cout<<c<<"\n";
        while (n>0) {
            if (n%10!=0) {
                cout<<n%10;
                for (int i=0; i<m; i++) {
                    cout<<0;
                }
                cout<<" ";
            }
            m++;
            n/=10;
        }
        cout<<"\n";
    }
}