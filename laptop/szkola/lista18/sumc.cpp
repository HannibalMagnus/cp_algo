#include <iostream>

using namespace std;

int n=0;

void sumc(int a){
    if(a>0){
        n+=a-((a/10)*10);
        sumc(a/10);
    }else{
        cout<<n;
    }
}

int main(){
    int m;
    cin>>m;
    sumc(m);
    return 0;
}