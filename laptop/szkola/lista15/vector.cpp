#include <iostream>
#include <vector>

using namespace std;

vector <int> V;

int main(){
    int n, temp;
    cin>>n;
    for(int i=0; i<n; i++){
        cin>>temp;
        if(temp==0){
            for(int j=0; j<V.size(); j++){
                cout<<V[j]<<" ";
            }
            cout<<"\n";
        }else{
            cin>>temp;
            V.push_back(temp);
        }
    }
}