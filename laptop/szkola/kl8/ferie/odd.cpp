#include <iostream>

using namespace std;

int d[1000006];

void generate() {
    for (int i=1; i*i<1000006; i++) {
        for (int j=i*i; j<1000006; j+=i) {
            if (j==i*i) {
                d[j]++;
            } else {
                d[j]+=2;
            }
        }
    }
}

int main() {
    generate();
    int n;
    cin>>n;
    while (n--) {
        int t;
        cin>>t;
        cout<<d[t]<<"\n";
    }
}