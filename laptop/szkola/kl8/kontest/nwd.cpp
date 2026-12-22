#include <iostream>
#include <vector>

using namespace std;
#define MAXN 1000006

int spf[MAXN], alp[MAXN], bp[MAXN], ap[MAXN];
bool pr[MAXN];
vector <int> primes;

void sieve() {
    spf[1] = 1;
    for (int i=2; i<MAXN; i++) {
        spf[i] = i;
        pr[i]=true;
    }
    for (int i=2; i<MAXN; i++) {
        if (pr[i]) {
            primes.push_back(i);
            for (int j=i*2; j<MAXN; j+=i) {
                pr[j]=false;
            }
        }
    }
    for (int i=4; i<MAXN; i+=2) {
        spf[i] = 2;
    }
    for (int i=3; i*i<MAXN; i++) {
        if (spf[i] == i) {
            for (int j=i*i; j<MAXN; j+=i) {
                if (spf[j]==j) {
                    spf[j] = i;
                }
            }
        }
    }
}

vector<int> getFactorization(int x)
{
    vector<int> ret;
    while (x != 1) {
        ret.push_back(spf[x]);
        x = x / spf[x];
    }
    return ret;
}

long long gcd(long long a, long long b) {
    if (b==0) {
        return a;
    } else {
        return gcd(b, a%b);
    }
}

int main() {
    //sieve();
    long long l, r, a, b;
    cin>>l>>r>>a>>b;
    // vector <int> fb = getFactorization(b);
    // vector <int> fa = getFactorization(a);
    // for (auto i: fb) {
    //     bp[i]++;
    // }
    // for (auto i: fa) {
    //     ap[i]++;
    // }
    if (b%a!=0||a>b) {
        cout<<0;
        return 0;
    }
    long long c=0;
    for (long long i=l; i<=r; i++) {
        if (gcd(i, b)==a) {
            c++;
        }
    }
    cout<<c;
}