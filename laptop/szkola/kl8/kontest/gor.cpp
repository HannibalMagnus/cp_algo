#include <iostream>

using namespace std;

int tab[1000006];
pair <int,int> p[1000006];

int main() {
    int n;
    cin>>n;
    cin>>tab[0];
    for (int i=1; i<n; i++) {
        cin>>tab[i];
    }
    p[n-1]={tab[n-1], n-1};
    for (int i=n-2; i>=0; i--) {
        if (tab[i]>=p[i+1].first) {
            p[i]={tab[i], i};
        } else {
            p[i]=p[i+1];
        }
    }
    int mx=0, b, e;
    for (int i=0; i<n-1; i++) {
        if (mx<p[i+1].first-tab[i]) {
            mx=p[i+1].first-tab[i];
            b=i;
            e=p[i+1].second;
        }
    }
    cout<<mx<<"\n";
    if (mx>0) {
        cout<<b+1<<" "<<e+1;
    }
}