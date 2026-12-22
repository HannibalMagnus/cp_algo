#include <iostream>

using namespace std;

int main() {
    int t;
    cin>>t;
    while (t--) {
        int n, k;
        cin>>n>>k;
        int add=k, sum=0;
        while (add>=n) {
            int t=add-add%n;
            sum+=t;
            add%=n;
            add+=t/n;
        }
        cout << add+sum << "\n";
    }
}