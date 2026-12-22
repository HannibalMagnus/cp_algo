#include <iostream>
#include <cmath>

using namespace std;

int main() {
    int t;
    cin>>t;
    while (t--) {
        int n;
        cin>>n;
        int k=sqrt(n)*2;
        while (!((k*k+k)/2>=n&&(k*k-k+1)/2<n)) {
            k--;
        }
        cout<<k<<"\n";
    }
}