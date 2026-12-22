#include <iostream>
#include <vector>
#define inf 2'000'000'000
typedef long long ll;

using namespace std;

const int base = 1 << 17;
class Tree {
    int T[base << 1];
    public:
    int query(int left, int right) {
        int scr = 0;
        for (int i = left; i <= right; i++) scr += T[i];
        return scr;
    }
    void update(int left, int right, int value) {
        for (int i = left; i <= right; i++) T[i] += value;
    }
};
// class Tree {
//     ll T[base << 1];
//     ll lz[base << 1];
//     int a, b, c;
//     void lazy(int u, int size) {
//         T[u] += lz[u] * size;
//         if (u < base) {
//             lz[2 * u] += lz[u];
//             lz[2 * u + 1] += lz[u];
//         }
//         lz[u] = 0;
//     }
//     ll que(int u = 1, int low = 0, int high = base - 1) {
//         lazy(u, high - low + 1);
//         if (a > high || b < low) return 0;
//         if (a <= low && high <= b) return T[u];
//         ll l = que(2 * u, low, (low + high) / 2);
//         ll r = que(2 * u + 1, (low + high) / 2 + 1, high);
//         return l + r;
//     }
//     ll upd(int u = 1, int low = 0, int high = base - 1) {
//         lazy(u, high - low + 1);
//         if (a > high || b < low) return 0;
//         if (a <= low && b <= high) {
//             lz[u] += c;
//             lazy(u, high - low + 1);
//             return T[u];
//         }
//         ll l = upd(2 * u, low, (low + high) / 2);
//         ll r = upd(2 * u + 1, (low + high) / 2 + 1, high);
//         return l + r;
//     }
//     public:
//     int query(int left, int right) {
//         a = left, b = right;
//         return que();
//     }
//     void update(int left, int right, int value) {
//         a = left, b = right, c = value;
//         upd();
//     }
// };

vector <int> g[100'005];
int father[100'005];

bool heavy[100'005];
int highest_heavy[100'005];
int value[100'005];

int set_heavy(int v = 1, int f = -1) {
    int size = 0;
    pair <int, int> mx;
    for (int i = 0; i < g[v].size(); i++) {
        if (g[v][i] != f) {
            int x = set_heavy(g[v][i], v);
            size += x;
            mx = max(mx, {x, i});
        }
    }
    if (mx.first >= size / 2) {
        swap(g[v][0], g[v][mx.second]);
        heavy[g[v][0]] = true;
    }
    return size;
}

int pre[100'005];
int depth[100'005];
int next_pre = 1;
void set_pre(int v = 1, int f = 0) {
    if (heavy[f]) highest_heavy[v] = highest_heavy[f];
    else highest_heavy[v] = v;
    pre[v] = next_pre;
    next_pre++;
    for (auto i: g[v]) 
     if (i != f)
     set_pre(i, v);
}

int jump_pointer[100'005][20];
void set_jump_pointer(int v = 1, int f = 0) {
    father[v] = f;
    depth[v] = depth[f] + 1;
    jump_pointer[v][0] = f;
    for (int i = 1; i < 20; i++) jump_pointer[v][i] = jump_pointer[jump_pointer[v][i - 1]][i - 1];
    for (int i: g[v])
     if (i != f)
     set_jump_pointer(i, v);
}

int pre_lca(int a, int b) {
    if (depth[a] < depth[b]) swap(a, b);
    for (int i = 19; i >= 0; i--)
     if (depth[jump_pointer[a][i]] > depth[b])
    //  cerr << (a = jump_pointer[a][i]) << "\n";
     a = jump_pointer[a][i];
    if (father[a] == b) return a;
    a = father[a];
    for (int i = 19; i >= 0; i--)
     if (jump_pointer[a][i] != jump_pointer[b][i]) {
            a = jump_pointer[a][i];
            b = jump_pointer[b][i];
            // cerr << a << " " << b << "\n";
    }
    return a;
}

Tree T;

void upd(int a, int b, int c) {
    while (depth[a] >= depth[b]) {
        // cerr << "'" << a << " " << b;
        if (!heavy[a]) {
            value[a] += c;
            a = father[a];
        } else {
            if (depth[highest_heavy[a]] < depth[b]) T.update(pre[b], pre[a], c);
            else T.update(pre[highest_heavy[a]], pre[a], c);
            a = father[highest_heavy[a]];
        }
    }
}

void update(int a, int b, int c) {
    int x = pre_lca(a, b);
    upd(a, x, c);
    upd(b, father[x], c);
}

int que(int a, int b) {
    int scr = 0;
    while (depth[a] >= depth[b]) {
        // cerr << "'" << a << " " << b;
        if (!heavy[a]) {
            scr += value[a];
            a = father[a];
        } else {
            if (depth[highest_heavy[a]] < depth[b]) scr += T.query(pre[b], pre[a]);
            else scr += T.query(pre[highest_heavy[a]], pre[a]);
            a = father[highest_heavy[a]];
        }
    }
    return scr;
}

int query(int a, int b) {
    int x = pre_lca(a, b);
    int l = que(a, x);
    int r = que(b, father[x]);
    return l + r;
}

void set_hld() {
    depth[0] = -1;
    set_heavy();
    set_pre();
    set_jump_pointer();
}

int main() {
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n - 1; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    set_hld();
    // for (int i = 1; i <= n; i++) {
    //     for (int j = 0; j < 3; j++) cerr << jump_pointer[i][j] << " ";
    //     cerr << "\n";
    // }
    // cerr << "'" << pre_lca(1, 2) << " " << pre_lca(2, 3) << " " << pre_lca(1, 3) << "\n";
    while (q--) {
        int type;
        scanf("%d", &type);
        // cerr << type << "\n";
        if (type == 0) {
            int a, b, c;
            scanf("%d%d%d", &a, &b, &c);
            update(a, b, c);
        } else {
            int a, b;
            scanf("%d%d", &a, &b);
            printf("%d\n", query(a, b));
        }
        // cerr << '"';
    }
}