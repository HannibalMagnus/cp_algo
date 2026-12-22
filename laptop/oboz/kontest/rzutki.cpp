#include <iostream>

using namespace std;

int main(){
    int T;
    cin>>T;
    for(int i=0; i<T; i++){
        long long t, r;
        cin>>r>>t;
        //k*(2r+2k+1)
        bool b=true;
        int p=0;
        long long k=1000000000;
        while(b){
            if(p==k+1){
                if(t>k*(2*r+2*k+1)){
                    cout<<k<<"\n";
                }else{
                    cout<<p<<"\n";
                }
            }
            int j=(p+k)/2;
            if(t>j*(2*r+2*j+1)){
                p=j;
            }else if(t>j*(2*r+2*j+1)){
                k=j;
            }else{
                cout<<j<<"\n";
                b=false;
            }
        }
        
    }
}