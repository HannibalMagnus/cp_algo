#include <iostream>

using namespace std;

int main(){
    int n, x;
    cin>>n>>x;
    for(int i=0; i<n; i++){
        if(i+1==(n+1)/2){
            for(int j=0; j<x; j++){
                cout<<'H';
            }
        }else{
            cout<<'H';
            for (int j = 0; j<x-2; j++)
            {
                cout<<' ';
            }
            cout<<'H';
        }
        cout<<"\n";
    }
}