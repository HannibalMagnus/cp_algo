#include <iostream>
#include <cmath>
 
using namespace std;
 
int main(){
    int t;
    cin>>t;
    int r[t], c[t];
    for(int i=0; i<t; i++){
        cin>>r[i]>>c[i];
    }
 
    for(int i=0; i<t; i++){
        long long k=min(r[i],c[i])-1;
        k=k*(k+1)/2*r[i]*c[i]+k*(k+1)*(2*k+1)/6*(-r[i]-c[i])+(k*(k+1)/2)*(k*(k+1)/2);
        cout<<k<<"\n";
    }

    return 0;
}