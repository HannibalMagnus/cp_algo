#include <iostream>

using namespace std;

int n = 0;
int m;

void sum(int i){
    if(i<m){
        int temp;
        cin>>temp;
        n+=temp;
        sum(i+1);
    }
}

int main(){
    cin>>m;
    sum(0);
    cout<<n;
    return 0;
}