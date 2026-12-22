#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>

using namespace std;

template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
}
template<class T>
auto operator<<(ostream& o, const T& x) -> decltype(x.end(), o) {
    o << '{';
    int i = 0;
    for (const auto& e : x) {
        o << (", ") + 2 * !i++ << e;
    }
    return o << '}';
}
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define check(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define check(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define all(x) x.begin(),x.end()
#define maxn
typedef long long ll;

void construct_array(int n, int k, int mx = 1000) {
    // if (n == 0) return;
    if (n == 1) {
        if (k == 1) printf("1 ");
        else printf("-1 ");
        return;
    }
    if (n == 2) {
        if (k == 3) printf("1 1 ");
        else if (k == 2) printf("-1 2 ");
        else if (k == 1) printf("-2 1 ");
        else printf("-1 -1 ");
        return;
    }
    if (n == 3) {
        switch (k) {
            case 6:
                printf("1 1 1 ");
                break;
            case 5:
                printf("1 2 -1 ");
                break;
            case 4:
                printf("2 1 -2 ");
                break;
            case 3:
                printf("1 1 -3 ");
                break;
            case 2:
                printf("1 -3 1 ");
                break;
            case 1:
                printf("-2 1 -2 ");
                break;
            case 0:
                printf("-1 -1 -1 ");
        }
        return;
    }
    //divide to subarrays of n/2 and (n-1)/2
    int temp = (n / 2 + 1) * ((n - 1) / 2 + 1);
    bool b = false;
    if (k >= temp) {
        b = true;
        k -= temp;
    }
    construct_array(n / 2, (k + 1) / 2, (mx / n) * 2 - 1);
    if (b) printf("%d ", mx);
    else printf("%d ", -mx);
    construct_array((n - 1) / 2, k / 2, (mx / n) * 2 - 1);
}

signed main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n, k;
        scanf("%d%d", &n, &k);
        construct_array(n, k);
        printf("\n");
    }
}
