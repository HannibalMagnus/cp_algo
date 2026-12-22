#include <iostream>
#include <vector>
typedef long long ll;

using namespace std;

ll n;
int prime[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131, 137, 139, 149, 151, 157, 163, 167, 173, 179, 181, 191, 193, 197, 199, 211, 223, 227, 229, 233, 239, 241, 251, 257, 263, 269, 271};
vector <int> v; 

pair<int, ll> find(ll prd = 1, int pr = 0) {
    int div = 1;
    for (auto i: v) div *= i + 1;
    // printf("prd: %lld pr: %d div: %d v: ", prd, pr, div);
    // for (auto i: v) printf("%d ", i);
    // printf("\n");
    pair<int, ll> mx = {div, -prd};
    if (prd * prime[pr] <= n && pr < 50) {
        if (v.size() == 0) {
            v.push_back(1);
            mx = max(mx, find(prd * prime[pr], pr));
            v.resize(0);
            v.push_back(0);
            v.push_back(0);
            mx = max(mx, find(prd, pr + 1));
            v.resize(0);
        } else {
            if (v.size() == 1) {
                v[v.size() - 1]++;
                mx = max(mx, find(prd * prime[pr], pr));
                v[v.size() - 1]--;
            } else if (v[v.size() - 2] > v[v.size() - 1]) {
                v[v.size() - 1]++;
                mx = max(mx, find(prd * prime[pr], pr));
                v[v.size() - 1]--;
            }
            v.push_back(0);
            mx = max(mx, find(prd, pr + 1));
            v.pop_back();
        }
    }
    return mx;
}

int main() {
    scanf("%lld", &n);
    printf("%lld\n", -find().second);
}