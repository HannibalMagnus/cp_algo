#include <iostream>

using namespace std;

void inf(int a){
    if(a>0){
        cout<<"informatyka\n";
        inf(a-1);
    }
}

int main(){
    int n;
    cin>>n;
    inf(n);
    return 0;
}