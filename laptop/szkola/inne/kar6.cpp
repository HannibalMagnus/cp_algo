#include <iostream>

using namespace std;

int main(){
    long long n;
    cin>>n;
    bool run = true;
    for (long long i = 0; i*i*i <= n; i++)
    {
        if(i*i*i==n){
            cout<<i;
            return 0;
        }
    }
    
    cout<<-1;
    return 0;
}