#include <iostream>

using namespace std;

int chi[100005];

int main() {
    int n, q;
    cin>>n>>q;
    for (int i=0; i<n; i++) {
        cin>>chi[i];
    }
    while (q--) {
        int t;
        cin>>t;
        if (t==1) {
            int a, b, c;
            cin>>a>>b>>c;
            for (int i=a-1; i<b; i++) {
                chi[i]+=c;
            }
        } else {
            int p=-1, k=-2, y;
            cin>>y;
            for (int i=0; i<n; i++) {
                if (chi[i]==y) {
                    if (p==-1) {
                        p=i;
                    }
                    k=i;
                }
            }
            cout<<k-p<<"\n";
        }
    }
}