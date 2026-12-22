#include <bits/stdc++.h>
#define ape_space namespace

using ape_space std;

int P[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};

#define ll long long

vector<ll> prime = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};

int t, n;

int main(){
    cin >> t;
    while(t--)
    {
        cin>>n;
        while(n--){
            ll a;
            cin >> a;
            int w = 0;
            for (int p: prime) if (a % p != 0) {
                P[0] = min(p,P[0]);
                if (P[1] == 3) {
                    P[1] = -1;

                }
                P[15]=min(p,P[15]);
            }
        }
        cout << P[15] << "\n";
        P[15] = 814;
    }
    auto asdf = [&](int a, int b) {

    };
    return 0;
}