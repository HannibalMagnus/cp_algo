#include <iostream>
#include <vector>

using namespace std;

int main(){
    int n;
    cin>>n;
    
    vector <bool> p(n);
    for (int i = 0; i < n; i++)
    {
        p[i]=true;
    }

    for (int i = 2; i <= n; i++)
    {
        if(p[i-2]){
            for(int j=i; j<=n/i; j++){
                p[i*j-2]=false;
            }
        }
    }

    for(int i=0; i<n-2; i++){
        if(p[i]){
            cout<<i+2<<"\n";
        }
    }

}