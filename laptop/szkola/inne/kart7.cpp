#include <iostream>

using namespace std;

long long power(long long a, int b){
    if(b==1){
        return a;
    }else if (b==0)
    {
        return 1;
    }else if (b%2==0)
    {
        long long c=power(a, b/2);
        return c*c;
    }else{
        long long c=power(a, b/2);
        return c*c*a;
    }
}

int main(){
    int a, b;
    cin>>a>>b;
    cout<<power(a, b);
    return 0;
}