#include <iostream>

using namespace std;

int main(){
    int m;
    cin>>m;
    bool b;

    for (int j = 0; j < m; j++){ 
        int n;
        b=true;
        cin>>n;   
        for (unsigned int i = 2; i*i <= n; i++)
        {
            if(n%i==0){
                cout<<"NO\n";
                i=n;
                b=false;
            }
        }
        if(b){
            cout<<"YES\n";
        }
    }

    return 0;    
}