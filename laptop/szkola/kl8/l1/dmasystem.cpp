#include <iostream>

using namespace std;
using num=long long;

int main(){
    num n;
    int p;
    string s;
    cin>>n>>p;
    while(n>0){
        s+=(char)(48+n%p);
        n/=p;
    }
    for (num i = s.size()-1; i>=0; i--){
        cout<<s[i];
    }
    
}