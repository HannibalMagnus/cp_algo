#include <iostream>
#include <algorithm>

using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n;
    cin>>n;
    int o=n;
    int h[n], w[n];
    pair <int, int> s[n];
    for(int i=0; i<n; i++){
        cin>>w[i]>>h[i];
        s[i].first=h[i];
        s[i].second=i;
    }

    sort(s, s+n);
    
    for(int i=0; i<n-1; i++){
        if(s[i].first==s[i+1].first){
            bool b=true;
            for(int j=s[i].second; j<s[i+1].second; j++){
                if(h[j]<s[i].first){
                    b=false;
                    j=n;
                }
            }
            if(b){
                o--;
            }
        }
    }

    cout<<o;
}