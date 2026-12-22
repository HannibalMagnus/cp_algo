#include <iostream>

using namespace std;

int a[1000006], b[1000006];
int za[1000006], zb[1000006];
int oa[1000006], ob[1000006];
int la[1000006], lb[1000006];

int main() {
    int n, m;
    cin>>n>>m;
    for (int i=0; i<n; i++) {
        cin>>a[i];
    }
    for (int i=0; i<m; i++) {
        cin>>b[i];
    }
    za[0]=1-a[0];
    for (int i=1; i<n; i++) {
        za[i]=za[i-1]+1-a[i];
    }
    zb[0]=1-b[0];
    for (int i=1; i<m; i++) {
        zb[i]=zb[i-1]+1-b[i];
    }
    oa[n-1]=a[n-1];
    for (int i=n-2; i>=0; i--) {
        oa[i]=oa[i+1]+a[i];
    }
    ob[n-1]=b[n-1];
    for (int i=m-2; i>=0; i--) {
        ob[i]=ob[i+1]+b[i];
    }
    for (int i=0; i<n; i++) {
        la[i]=-1;
    }
    for (int i=0; i<m; i++) {
        lb[i]=-1;
    }
    for (int i=0; i<n; i++) {
        la[oa[i]]=max(la[oa[i]], za[oa[i]]);
    }
    for (int i=0; i<m; i++) {
        lb[ob[i]]=max(lb[ob[i]], zb[ob[i]]);
    }
    int mx=0;
    for (int i=0; i<max(n, m); i++) {
        if (!(la[i]==-1||lb[i]==-1)) {
            mx=max(mx, i+min(la[i], lb[i]));
        }
    }
    cout<<mx-1;
}