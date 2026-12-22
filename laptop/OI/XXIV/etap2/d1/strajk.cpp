#include <iostream>
#include <vector>
#define inf 1000000000000000000
typedef long long ll;

using namespace std;

const int base = 1 << 16;
class Tree {
    ll T[base << 1];
    public:
    Tree() {for (ll i = 0; i < (base << 1); i++) T[i] = 0;}
    void print_tree(ll n) {
        for (ll i = 1; i <= n; i++) cerr << T[i + base] << " ";
        cerr << "\n";
    }
    void update (ll x, ll value) {
        x += base;
        T[x] = value;
        while (x > 0) {
            x >>= 1;
            T[x] = T[2 * x] + T[2 * x + 1];
        }
    }
    ll query(ll a, ll b) {
        a += base, b += base;
        ll sm = 0;
        while (a <= b) {
            if (a % 2 == 1) sm += T[a];
            if (b % 2 == 0) sm += T[b]; 
            a = (a + 1) >> 1;
            b = (b - 1) >> 1;
        }
        return sm;
    }
    void prll_arr(ll n) {
        for (ll i = base + 1; i <= base + n; i++) {
            cerr << T[i] << " ";
        }
        cerr << "\n";
    }
};

vector <int> g[500005];

vector <int> sons[500005];
int father[500005];
bool visited[500005];
void create_tree(int n, int v = 1) {
    for (int i = 0; i < n; i++) {
        
    }
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i < n; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
    }
}