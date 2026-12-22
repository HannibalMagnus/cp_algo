#include <iostream>

using namespace std;

int main() {
    int z;
    cin>>z;
    while (z--) {
        long long n, k, nk, cn=0, ck=0, cnk=0;
        cin>>n>>k;
        nk=n-k;
        long long t=3;
        while (t<=n) {
            cn+=n/t;
            ck+=k/t;
            cnk+=nk/t;
            t*=3;
        }
        if (cn>ck+cnk) {
            cout<<1<<"\n";
        } else {
            cout<<0<<"\n";
        }
    }
}