#include <iostream>

using namespace std;

int exp(int a, int b) {
    if (b==0) {
        return 1;
    }
    if (b==1) {
        return a;
    }
    int c=exp(a, b/2);
    if (b%2==0) {
        return c*c;
    }
    return c*c*a;
}

int main() {
    int n;
    cin>>n;
    if (n==3) {
        cout<<1;
    }
    if(n==4) {
        cout<<2;
    }
    cout<<exp(2, n-5)*n;
}