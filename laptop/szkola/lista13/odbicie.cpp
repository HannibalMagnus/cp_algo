#include <iostream>

using namespace std;

int main(){
    int x, y;
    cin>>y>>x;

    char obrazek[x][y];
    string obraz[y];
    for(int i = 0; i < y; i++){
        cin>>obraz[y];
    }

    for(int i=0; i<y; i++){
        string temp = obraz[i];
        for(int j=0; j<x; j++){
            obrazek[j][i]=temp[j];
        }
    }

    for(int i=0; i<y; i++){
        for(int j=x-1; j>=0; j++){
            cout<<obrazek[j][i];
        }
        cout<<"\n";
    }

    return 0;
}