#include <iostream>

using namespace std;

int main(){
    ios_base::sync_with_stdio(0);

    bool b;
    int n, m;
    cin>>n>>m;

    char tab[n][m];
    for(int i=0; i<n; i++){
        for(int j=0; j<m; j++){
            cin>>tab[i][j];
        }
    }

    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            if(tab[i][j]=='W'){
                if (tab[i-1][j]=='S'){
                    b=false;
                }
                if (tab[i][j-1]=='S'){
                    b=false;
                }
                if (tab[i+1][j]=='S'){
                    b=false;
                }
                if (tab[i][j+1]=='S'){
                    b=false;
                }
                
            }
            if(tab[i][j]=='.'){
                tab[i][j]='D';
            }
            if(!b){
                break;
            }
        }
        if(!b){
            break;
        }
    }

    if(b){
        cout<<"Tak\n";
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                cout<<tab[i][j]<<" ";
            }
            cout<<"\n";
        }
    }else{
        cout<<"Nie";
    }

    return 0;
}