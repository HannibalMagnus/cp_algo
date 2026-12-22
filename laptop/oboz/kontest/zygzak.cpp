#include <iostream>

using namespace std;

int dzielnik(int a, int b){
    if(a==b){
        return a;
    }else if (a>b)
    {
        return dzielnik(a%b,b);
    }else{
        return dzielnik(a,b%a);
    }
    
}

int main(){
    string s, wlasciwy;
    float P=0, G=0;
    cin>>s;

    for(int i=0; i<s.size(); i++){
        if(s[i]=='P'){
            P++;
        }else{
            G++;
        }
    }

    

    float p=0, g=0;
    for(int i=0; i<s.size(); i++){
        if(p==0){
            wlasciwy+='P';
        }
        if(p!=0){
            if((g+1)/p<=G/P){
            wlasciwy+='G';
        }else{
            wlasciwy+='P';
        }}
    }

    cout<<(G/dzielnik(P, G))<<"/"<<(P/dzielnik(P, G));

    return 0;
}