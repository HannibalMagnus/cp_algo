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
#define maxa 1'000'000
#define maxn 100'000
typedef long long ll;

bool st[1000006];
vector <int> primes;

void generate() {
    for (int i = 2; i * i <= maxa; i++) 
     if (!st[i]) 
     for (int p = i*2; p <= maxa; p += i) 
     st[p] = true;
    for (int i = 2; i <= maxa; i++)
     if (!st[i])
     primes.push_back(i);
}

vector <int> primificate(int x) {
    vector <int> res(primes.size(), 0);
    for (int i = 0; i < (int)primes.size(); i++) {
        while (x % primes[i] == 0) {
            x /= primes[i];
            res[i]++;
        }
    }
    return res;
}

int dist(int a, int b) {
    vector <int> va = primificate(a);
    vector <int> vb = primificate(b);
    int scr = 0;
    for (int i = 0; i < (int)va.size(); i++) {
        scr += abs(va[i] - vb[i]);
    }
    return scr;
}

int arr[maxn + 3];

signed main() {
    generate();
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
     scanf("%d", &arr[i]);
    for (int i = 1; i <= n; i++) {
        pii mn = {inf, inf};
        for (int j = 1; j <= n; j++)
         if (i != j)
         mn = min(mn, {dist(arr[i], arr[j]), j});
        printf("%d\n", mn.second);
    }
}