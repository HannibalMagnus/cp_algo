#include <iostream>

using namespace std;

int check(){
    string nawias;
    cin>>nawias;
    int n=0;
    for(int i=0; i<nawias.size(); i++){
        if(nawias[i]=='('){
            n++;
        }else{
            n--;
        }
        if(n<0){
            cout<<"NIE";
            return 0;
        }
    }
    if(n==0){
        cout<<"TAK";
        return 0;
    }
    cout<<"NIE";
}

int main(){
    int n;
    for(int i=0; i<n; i++){
        check();
    }
}