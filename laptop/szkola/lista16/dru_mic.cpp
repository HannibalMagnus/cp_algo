#include <iostream>
#include <vector>

using namespace std;

vector <int> small, same, big;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n, k;
    cin>>n>>k;

    int p[n];
    for(int i=0; i<n; i++){
        cin>>p[i];
    }

    for(int i=0; i<n; i++){
        if(p[i]<p[k]){
            small.push_back(p[i]);
        }else if(p[i]==p[k]){
            same.push_back(p[i]);
        }else{
            big.push_back(p[i]);
        }
    }

    for(int i=0; i<small.size(); i++){
        cout<<small[i]<<" ";
    }
    for(int i=0; i<same.size(); i++){
        cout<<same[i]<<" ";
    }
    for(int i=0; i<big.size(); i++){
        cout<<big[i]<<" ";
    }

    return 0;
}