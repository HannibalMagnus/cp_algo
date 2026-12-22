#include <iostream>
#include <algorithm>

using namespace std;

int main(){
    int n, m;
    long long count;
    cin>>n>>m;
    int f[m], w[n];
    for(int i=0; i<m; i++){
        cin>>f[i];
    }
    for(int i=0; i<n; i++){
        w[i]=0;
    }
    sort(w, w+m);
    for(int i=0; i<m; i++){
        bool b=true;
        if(f[0]<n-f[m-1]){
            for(int k=m-1; k>=0; k--){
                if(b&&f[k]>0){
                    int low=f[k]-2;
                    int high=f[k];
                    while(low>=0&&w[low]!=0){
                        low--;
                        count++;
                    }
                    while(high<n&&w[high]!=0){
                        high++;
                        count++;
                    }
                    w[f[k]-1]=0;
                }
            }
        }else{
            for(int k=0; k<m; k++){
                if(b&&f[k]>0){
                    int low=f[k]-2;
                    int high=f[k];
                    while(low>=0&&w[low]!=0){
                        low--;
                        count++;
                    }
                    while(high<n&&w[high]!=0){
                        high++;
                        count++;
                    }
                    count--;
                    w[f[k]-1]=0;
                }
            }
        }
    }
    cout<<count;
}