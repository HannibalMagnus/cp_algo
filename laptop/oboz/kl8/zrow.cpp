#include <iostream>
#include <vector>

using namespace std;

bool primes[32000];
vector <int> dp;

void generate() {
    for (int i=2; i*i<32000; i++) {
        if (!primes[i]) {
            for (int p=i*2; p<32000; p+=i) {
                primes[p]=true;
            }
        }
    }
    dp.push_back(0);
    for (int i=2; i<32000; i++) {
        if (!primes[i]) {
            dp.push_back(i*i);
        }
    }
}

int binscr(int p, int k, int n)
{
    if (k >= p) {
        int mid=p+(k-p)/2;
        if (dp[mid]==n) {
            return mid;
        } else if (dp[mid]>n) {
            return binscr(p, mid - 1, n);
        } else {
            return binscr(mid + 1, k, n);
        }
    } else {
        if (dp[p]>n&&dp[p-1]<n) {
            return p-1;
        } else {
            return p;
        }
    }
}
int dpi(int n) {
    return binscr(0, dp.size()-1, n);
}

int main() {
    generate();
    int t;
    cin>>t;
    while (t--) {
        int a, b;
        cin>>a>>b;
        cout<<dpi(b)-dpi(a-1)<<"\n";
    }
}