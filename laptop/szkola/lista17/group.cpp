#include <iostream>
#include <vector>

using namespace std;

vector <int> group;

int find(int a){
    if(group[a]==a){
        return a;
    }else{
        group[a]=find(group[a]);
        return group[a];
    }
}

void merge(int a, int b){
    group[find(a)]=find(b);
}

int main(){
    int n, k;
    cin>>n>>k;

    group.resize(n);
    for(int i=0; i<n; i++){
        group[i]==i;
    }

    for(int i=0; i<k; i++){
        int o, a, b;
        cin>>o>>a>>b;
        if(o==0){
            if(find(a)==find(b)){
                cout<<"Tak\n";
            }else{
                cout<<"Nie\n";
            }
        }else{
            merge(a, b);
        }
    }
}