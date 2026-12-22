#include <iostream>

using namespace std;

int main() {
    int n;
    cin>>n;
    for (int i=1; i<=n; i+=2) {
        for (int j=0; j<(n-i)/2; j++) {
            printf(" ");
        }
        for (int j=0; j<i; j++) {
            printf("*");
        }
        printf("\n");
        if (i!=n) {
            for (int j=0; j<n/2; j++) {
                printf(" ");
            }
            printf("*\n");
        }
    }
    string s;
    for (int i=0; i<n/2; i++) {
        s+=' ';
    }
    s+='|';
    cout<<s;
}