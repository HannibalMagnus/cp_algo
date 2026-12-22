#include <iostream>

using namespace std;

int main(){
    int n, a, b;
    long long max = -1000000000000;
    cin>>n>>a>>b;

    if(a<0){
        max*=-1;
    }
    if(a==0){
        cout<<b;
        return 0;
    }

    int t[n];
    for (int i = 0; i < n; i++)
    {
        cin>>t[i];
    }

    for(int i=0; i<n; i++){
        for(int j=i; j<n; j++){
            int temp = 0;
            for(int k=i; k<=j; k++){
                temp+=t[k];
            }
            if(temp>max&&a>0){
                max=temp;
            }
            if(temp<max&&a<0){
                max=temp;
            }
        }
    }

    cout<<a*max+b;    

    return 0;
}