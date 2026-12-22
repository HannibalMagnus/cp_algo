#include <iostream>
#include <vector>
#include <assert.h>
#define maxn 250005
typedef long long ll;

using namespace std;

const int base = 1 << 20;
class Tree {
    public:
    ll T[base << 1];
    ll lz[base << 1];
    int a, b, c;
    void lazy(int u, int size) {
        if (lz[u] != -1) {
            T[u] = lz[u] * size;
            if (u < base) lz[u * 2] = lz[u], lz[u * 2 + 1] = lz[u];
        }
        lz[u] = -1;
    }
    void upd(int u = 1, int low = 0, int high = base - 1) {
        lazy(u, high - low + 1);
        if (high < a || low > b) return;
        if (a <= low && b >= high) {
            // cerr << low << " " << high << "\n";
            lz[u] = c;
            lazy(u, high - low + 1);
            return;
        }
        upd(2 * u, low, (low + high) / 2);
        upd(2 * u + 1, (low + high) / 2 + 1, high);
        T[u] = T[2 * u] + T[2 * u + 1];
    }
    ll que(int u = 1, int low = 0, int high = base - 1) {
        lazy(u, high - low + 1);
        if (high < a || low > b) return 0;
        if (a <= low && b >= high) {
            // cerr << low << " " << high << "\n";
            return T[u];
        }
        ll l = que(2 * u, low, (low + high) / 2);
        ll r = que(2 * u + 1, (low + high) / 2 + 1, high);
        return l + r;
    }
    public:
    void update(int x, int val) {
        a = x; b = x; c = val;
        upd();
    }
    ll query(int left, int right) {
        a = left; b = right;
        return que();
    }
};

Tree T;

vector<int> g[maxn];

int pre_count = 1;
int pre[maxn];
int size_arr[maxn];
int set_pre(int x = 1, int father = -1) {
    pre[x] = pre_count;
    pre_count++;
    size_arr[x] = 1;
    for (auto i: g[x]) {
        if (i != father) size_arr[x] += set_pre(i, x);
    }
    return size_arr[x];
}

void pre_tree(int n) {
    // cerr << '"';
    for (int i = 2; i <= n; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        // cerr << a << " " << b << "'\n";
        g[a].push_back(b);
        g[b].push_back(a);
    }
    set_pre();
}

int query(int x) {
    return T.query(pre[x], pre[x] + size_arr[x] - 1);
}
void update(int x, int v) {
    T.update(pre[x], v);
}


int main() {
    assert(base > maxn);
    // cerr << '"'<< x;
    int n, q;
    scanf("%d%d", &n, &q);
    pre_tree(n);
    while (q--) {
        string s;
        cin >> s;
        if (s == "Add" ) {
            int a, b;
            scanf("%d%d", &a, &b);
            // cerr << s << " " << a << " " << b << "\n";
            update(a, b);
        } else {
            int x;
            scanf("%d", &x);
            // cerr << s << " " << x << "\n";
            printf("%d\n", query(x));
        }
    }
    for (int i = 1; i <= n; i++) cerr << pre[i] << " ";
    cerr << "\n";
    for (int i = 1; i <= n; i++) cerr << size_arr[i] << " ";
    cerr << "\n";
    cerr << size_arr[7] << " " << pre[7] << " " << pre[8] << "'\n";
}