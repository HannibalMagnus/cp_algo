#include <iostream>

using namespace std;

int pow(int a, int b){
    if(b==0){
        return 1;
    }else if(b%2==0){
        int c=pow(a, b/2);
        return c*c;
    }else{
        int c=pow(a, b/2);
        return c*c*a;
    }
    
}

void snap(){
    int n, k;
    cin>>n>>k;
    int p=pow(2, n);
    if(k%p-1==0){
        cout<<"ON\n";
    }else{
        cout<<"OFF\n";
    }
}

int main(){
    int t;
    cin>>t;
    for(int i=0; i<t; i++){
        snap();
    }
}