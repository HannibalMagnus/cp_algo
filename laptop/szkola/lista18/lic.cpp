#include <iostream>

using namespace std;

int n;

void count(int a){
    if(a<=n){
        cout<<a<<"\n";
        count(a+1);
    }
}

int main(){
    cin>>n;
    count(1);
    return 0;
}