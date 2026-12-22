#include <iostream>

using namespace std;

int main(){
    int n, m;
    cin>>n>>m;
    int index = n;

    string linie[n];
    for(int i=0; i<n; i++){
        linie[i]="";
    }

    for(int i=0; i<m; i++){
        if(i==0||i==m-1){
            for(int j=0; j<n; j++){
                linie[j]+='W';
            }
        }else{
            for(int j=0; j<n; j++){
                if(j==index){
                    linie[j]+='W';
                }else{
                    linie[j]+=' ';
                }
            }
        }
        if(i<=(m+1)/2){
            index--;
        }else{
            index++;
        }
    }

    for(int i=0; i<n; i++){
        cout<<linie[i]<<"\n";
    }

    return 0;
}