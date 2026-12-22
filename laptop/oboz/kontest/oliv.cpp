#include <iostream>

using namespace std;

int oliv(){
    int n;
    cin>>n;
    int tab[n];
    for(int i=0; i<n; i++){
        cin>>tab[i];
    }
    bool checker=true;
    while(checker){
        for (int i=0;i<n-2;i++) {
            if(tab[i]>tab[i+2]){  
                swap(tab[i],tab[i+2]);
            }else{
                checker=false;
            }
        }
    }
    for(int i=0; i<n-1; i++){
        if(tab[i]>tab[i+1]){
            cout<<i<<"\n";
            return 0;
        }
    }
    cout<<"OK";
    return 0;
}

int main(){
    int t;
    cin>>t;
    for(int i=0; i<t; i++){
        oliv();
    }
}