#include <iostream>

using namespace std;

int pow(int a, int b){
    if(b==0){
        return 1;
    }else if (b%2==0)
    {
        int n = pow(a, b/2);
        return n*n;
    }else{
        int n = pow(a, b/2);
        return n*n*a;
    }
    
}

int main(){
    int n, k;
    cin>>n;
    if(n>1){
        k = pow(10, n-1) * 9;
    }else{
        k = 10;
    }
    cout<<k;
    return 0;
}