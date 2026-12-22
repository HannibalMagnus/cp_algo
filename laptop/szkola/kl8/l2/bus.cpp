#include <iostream>

using namespace std;
using num=int;

int main(){
    num n, x;
    cin>>n>>x;
    if (n==1) {
        cout<<1;
    } else if (x==n-1) {
        cout<<n;
    } else {
        cout<<n-1;
    }
}