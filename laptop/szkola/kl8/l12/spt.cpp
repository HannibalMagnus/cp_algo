#include <iostream>
#include <vector>

using namespace std;

bool tab[1000006];
vector <int> v[1000006];

int main() {
    int n, k;
    cin>>n>>k;
    for (int i; i<k; i++) {
        int a, b;
        cin>>a>>b;
        v[b].push_back(a);
    }
    for (int i=0; i<n; i++) {
        int t;
        cin>>t;
        tab[t]=true;
        for (auto j: v[t]) {
            if (!tab[j]) {
                cout<<t;
                return 0;
            }
        }
    }
    cout<<"OK";
    return 0;
}