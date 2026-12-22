#include <iostream>

using namespace std;

int nwd(int a, int b){
    if(a>b){
        return nwd(a%b,b);
    }else if (a<b){
        return nwd(b%a, a);
    }else{
        return a;
    }
    
}

int logarithm(int a){
    int count = 0;
    if((a/2)*2==a){
        a/=2;
        count++;
    }else{
        return count;
    }
}

int main(){
    int n;
    cin>>n;
    int a, b;
    for(int i=0; i<n; i++){
        cin>>a>>b;
        b/=nwd(a, b);
        b=logarithm(b);
        if(b>0){
            cout<<b;
        }else{
            cout<<"NIE";
        }
    }
}