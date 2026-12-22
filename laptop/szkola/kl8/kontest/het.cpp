#include <iostream>

using namespace std;

bool p[1000006], l[1000006], x[500005];

int main() {
    int n, c=0;
    cin>>n;
    for (int i=1; i<=n; i++) {
        int t;
        cin>>t;
        if((!x[t])&&(!l[t-i+n])&&(!p[t+i-1])) {
            x[t]=true;
            l[t-i+n]=true;
            p[t+i-1]=true;
            c++;
        }
    }
    cout<<c;
}