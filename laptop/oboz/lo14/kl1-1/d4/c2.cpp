#include <bits/stdc++.h>
#define max_n 100000
using namespace std;
typedef long long ll;

int tab[100005];

const int base = 1 << 18;
int tree[base << 1];
void clear_tree() {
    for (int i = 0; i < (base << 1); i++) tree[i] = 0;
}

void update(int x, int v) {
    x += base;
    tree[x] += v;
    while (x > 0) {
        x >>= 1;
        tree[x] = tree[2 * x] + tree[2 * x + 1];
    }
}

int ask(int a, int b) {
    a += base, b += base;
    int scr = 0;
    while (a <= b) {
        if (a % 2 == 1) scr += tree[a];
        if (b % 2 == 0) scr += tree[b];
        a++, a >>= 1;
        b--, b >>= 1;
    }
    return scr;
}

//scl original to scaled; rev_scl scaled to original
unordered_map <int, int> scl, rev_scl;
void scale(int n) {
    vector<int> v;
    for (int i = 0; i < n; i++) {
        v.push_back(tab[i]);
    }
    sort(v.begin(), v.end());
    for (int i = 0; i < n; i++) {
        scl[v[i]] = i + 1;
        rev_scl[i + 1] = v[i];
    }
}

int ones[max_n + 5];
int ones_sum[max_n + 5];
int get_sum(int x) {return (x < 0) ? 0: ones_sum[x];}
void set_ones(int n, int x) {
    for (int i = 0; i < n; i++) {
        if (scl[tab[i]] < x) ones[i] = -1;
        else ones[i] = 1;
        ones_sum[i] = ones[i] + get_sum(i - 1);
    }
}

//czy jest niemniejsza od mediany
bool check(int x, int n) {
    clear_tree();
    set_ones(n, x);
    int incr = max_n + 5;
    int greater = 0, smaller = 0;
    update(ones_sum[0] + incr, 1);
    for (int i = 1; i < n; i++) {
        int y = ones_sum[i];
        smaller += ask(0, y + incr - 1);
        greater += ask(y + incr + 1, 2 * incr);
        update(y + incr, 1);
    }
    cerr << x << " " << greater << " " << smaller << "\n";
    return (greater > smaller) ? false : true;
}

int bs(int n) {
    int l = 1, r = n;
    while (l < r) {
        int mid = (l + r) / 2;
        (check(mid, n)) ?  r = mid : l = mid + 1;
    }
    return l;
}

int main() {
    int n;
    scanf("%d", &n);
    scale(n);
    for (auto it: rev_scl) {
        cerr << it.first << " " << it.second << "\n";
    }
    // cerr << rev_scl[3] << "\n";
    for (int i = 0; i < n; i++) scanf("%d", &tab[i]);
    // for (int i = 1; i <= n; i++) cerr << check(i, n) << " ";
    printf("%d\n", rev_scl[bs(n)]);   
}