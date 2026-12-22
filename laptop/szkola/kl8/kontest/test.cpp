#include <iostream>

using namespace std;

int nwd(int a, int b) {
    if (b==0) 
        return a;
    return nwd(b, a%b);
}

int nww(int a, int b) {
    return a*b/nwd(a, b);
}

int main() {
    int n, c=0;
    cin>>n;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=i; j++) {
            for (int k=1; k<=j; k++) {
                if (nww(i, nww(j, k))==n) {
                    c++;
                }
            }
        }
    }
    cout<<c;
}