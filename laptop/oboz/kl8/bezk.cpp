#include <iostream>

using namespace std;

bool primes[10004];
bool exprimes[1000006];
int dp[1000006];

void generate() {
    for (int i=2; i*i<1000; i++) {
        if (!primes[i]) {
            for (int p=i*2; p<1000; p+=i) {
                primes[p]=true;
            }
        }
    }
    for (int i=2; i<1000; i++) {
        if (!primes[i]) {
            for (int j=i*i; j<=1000000; j+=i*i) {
                exprimes[j]=true;
            }
        }
    }
    for (int i=1; i<1000001; i++) {
        dp[i]+=dp[i-1];
        if (!exprimes[i]) {
            dp[i]++;
        }
    }
}

int main() {
    int n;
    cin>>n;
    generate();
    cout<<dp[n];
}