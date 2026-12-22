#include <iostream>
#include <vector>

using namespace std;

struct TreeNode {
    int left_color;
    int right_color;
    int good;

    TreeNode(int set_left_color = 0, int set_right_color = 0, int set_good = 0) {
        left_color = set_left_color;
        right_color = set_right_color;
        good = set_good;
    }

    TreeNode operator+(const TreeNode &x) {
        return TreeNode(
         left_color,
         x.right_color,
         good + x.good + (int)(right_color == x.left_color && right_color != 0));
    }

    TreeNode operator+=(const TreeNode &x) {
        return *this = *this + x;
    }
};

const int base = 1 << 17;
class Tree {
    TreeNode T[base << 1];
    int lz[base << 1];
    void lazy(int u, int size) {
        if (lz[u] != 0) {
            T[u] = TreeNode(lz[u], lz[u], size - 1);
            if (u < base) {
                lz[2 * u] = lz[u];
                lz[2 * u + 1] = lz[u];
            }
            lz[u] = 0;
        }
    }
    int a, b, c;
    TreeNode que(int u = 1, int low = 0, int high = base - 1) {
        lazy(u, high - low + 1);
        if (high < a || low > b) return TreeNode();
        if (high <= b && low >= a) return T[u];
        TreeNode l = que(2 * u, low, (low + high) / 2);
        TreeNode r = que(2 * u + 1, (low + high) / 2 + 1, high);
        return l + r;
    }
    TreeNode upd(int u = 1, int low = 0, int high = base - 1) {
        lazy(u, high - low + 1);
        if (high < a || low > b) return TreeNode();
        if (high <= b && low >= a) {
            lz[u] = c;
            lazy(u, high - low + 1);
            return T[u];
        }
        TreeNode l = upd(2 * u, low, (low + high) / 2);
        TreeNode r = upd(2 * u + 1, (low + high) / 2 + 1, high);
        return l + r;
    }
    public:
    void clear() {
        for (int i = 0; i < (base << 1); i++) T[i] = TreeNode();
    }
    TreeNode query(int left, int right) {
        a = left; b = right;
        return que();
    }
    void update(int left, int right, int value) {
        a = left; b = right; c = value;
        upd();
    }
};

vector <int> g[100'005];
int father[100'005];

bool heavy[100'005];
int highest_heavy[100'005];
TreeNode color[100'005];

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

int jump_pointer[100005][20];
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
     if (depth[jump_pointer[a][i]] <= depth[b])
     a = jump_pointer[a][i];
    for (int i = 19; i >= 0; i--) {
        if (jump_pointer[a][i] != jump_pointer[b][i]) {
            a = jump_pointer[a][i];
            b = jump_pointer[b][i];
        }
    }
    return a;
}

Tree T;

void upd(int a, int b, int c) {
    while (depth[a] >= depth[b]) {
        if (!heavy[a]) {
            color[a] = TreeNode(c, c, 0);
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

TreeNode que(int a, int b) {
    bool rev = false;
    if (depth[a] < depth[b]) {
        swap(a, b);
        rev = true;
    }
    vector <TreeNode> toAdd;
    TreeNode scr;
    while (depth[a] >= depth[b]) {
        if (!heavy[a]) {
            toAdd.push_back(color[a]);
            a = father[a];
        } else {
            if (depth[highest_heavy[a]] < depth[b]) toAdd.push_back(T.query(pre[b], pre[a]));
            else toAdd.push_back(T.query(pre[highest_heavy[a]], pre[a]));
            a = father[highest_heavy[a]];
        }
    }
    if (rev)
     for (int i = toAdd.size() - 1; i >= 0; i--)
     scr += toAdd[i];
    else
     for (int i = 0; i < toAdd.size(); i++)
     scr += toAdd[i];
    return scr;
}

int query(int a, int b) {
    int x = pre_lca(a, b);
    TreeNode l = que(a, x);
    TreeNode r = que(father[x], b);
    return (l + r).good;
}

void set_hld() {
    set_heavy();
    set_pre();
    set_jump_pointer();
}

void clear() {
    T.clear();
    next_pre = 1;
    for (int i = 0; i < 100'005; i++) {
        g[i].resize(0);
        father[i] = heavy[i] = highest_heavy[i] = pre[i] = depth[i] = 0;
        for (int j = 0; j < 20; j++) jump_pointer[i][j] = 0;
        color[i] = TreeNode();
    }
}

void solve() {
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n - 1; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    set_hld();
    int next_color = 1;
    while (q--) {
        int type, a, b;
        scanf("%d%d%d", &type, &a, &b);
        if (type == 1) {
            update(a, b, next_color);
            next_color++;
        } else {
            printf("%d\n", query(a, b));
        }
    }
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        solve();
        clear();
    }
}