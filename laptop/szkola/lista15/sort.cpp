#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector <int> S;

int main(){
    int n;
    cin>>n;

    S.resize(n);
    for(int i=0; i<n; i++){
        cin>>S[i];
    }
    sort(S.begin(), S.end());

    for(int i=0; i<n; i++){
        cout<<S[i]<<" ";
    }
}