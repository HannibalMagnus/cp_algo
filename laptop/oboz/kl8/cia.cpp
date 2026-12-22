#include <iostream>

using namespace std;

int dp1[100005], dp2[100005], cia[100005];

int main() {
    int n;
    cin>>n;
    for (int i=1; i<=n; i++) {
        cin>>cia[i];
    }
    for (int i=1; i<=n; i++) {
        int mx=0;
        for (int j=2; j*j<=cia[i]; j++) {
            if (cia[i]%j==0) {
                mx=max(mx, max(dp2[j], dp2[cia[i]/j]));
            }
        }
        dp1[i]=max(mx+1, dp1[i]);
        dp2[cia[i]]=max(dp1[i], dp2[cia[i]]);
        for (int j=2; j*j<=cia[i]; j++) {
            if (cia[i]%j==0) {
                dp2[j]=max(dp2[j], dp1[i]);
                dp2[cia[i]/j]=max(dp2[cia[i]/j], dp1[i]);
            }
        }
    }
    int mx=0;
    for (int i=1; i<=n; i++) {
        mx=max(mx, dp1[i]);
    }
    for (int i=1; i<=cia[n]; i++) {
        mx=max(mx, dp2[i]);
    }
    cout<<mx;
}