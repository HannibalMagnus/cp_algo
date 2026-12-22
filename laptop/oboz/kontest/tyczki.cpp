#include <iostream>

using namespace std;

int main(){
    int n, a, b, c;
    cin>>n>>a>>b>>c;
    int pole[n], can[n];
    for(int i=0; i<n; i++){
        cin>>pole[i];
        can[i]=0;
    }
    can[0]=1;
    for(int i=0; i<n; i++){
        if(can[i]==1){
            if(a+i<n&&pole[i+a]==0){
                can[i+a]=1;
            }
            if(b+i<n&&pole[i+b]==0){
                can[i+b]=1;
            }
        }
    }
    for(int i=n-1-c; i>=0; i--){
        if(can[i]==1){
            if(pole[i+c]==0)
            can[i+c]=1;
        }
    }
    for(int i=0; i<n; i++){
        if(can[i]==1){
            if(a+i<n&&pole[i+a]==0){
                can[i+a]=1;
            }
            if(b+i<n&&pole[i+b]==0){
                can[i+b]=1;
            }
        }
    }
    for(int i=n-1; i>=0; i++){
        if(can[i]==1){
            i++;
            cout<<i;
        }
    }
}