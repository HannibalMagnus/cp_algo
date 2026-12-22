#include <iostream>

using namespace std;

bool st[1000009];

int primes [1000009];

void generate() {
    for (int i=2; i*i<=1000005; i++) {
        if (!st[i]) {
            for (int p=i*2; p<1000005; p+=i) {
                st[p]=true;
            }
        }
    }
    for (int i=1; i<1000005; i++) {
        primes[i]=primes[i-1];
        if (!st[i]) {
            primes[i]++;
        }
    }
}

int main() {
    generate();
    int n;
    cin>>n;
    
    while (n--) {
        int a, b;
        cin>>a>>b;
        if (st[a]) {
            cout<<primes[b]-primes[a]<<"\n";
        } else {
            cout<<primes[b]-primes[a]+1<<"\n";
        }
    }

    return 0;
}