#include <bits/stdc++.h>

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
typedef long long ll;

vector <int> g;

struct Node {
    int uu, ud, du, dd, left, right;
    Node(int set_left = 0, int set_right = 0, int set_uu = 0, int set_ud = 0, int set_du = 0, int set_dd = 0) {
        left = set_left;
        right = set_right;
        uu = set_uu;
        ud = set_ud;
        du = set_du;
        dd = set_dd;
    }
    Node operator+(Node &x) {
        check(right + 2 == x.left);
        Node res;
        res.uu = min(uu + x.uu + g[right], ud + x.du + g[right + 1]);
        res.ud = min(uu + x.ud + g[right], ud + x.dd + g[right + 1]);
        res.du = min(du + x.uu + g[right], dd + x.du + g[right + 1]);
        res.dd = min(du + x.ud + g[right], dd + x.dd + g[right + 1]);
        res.left = left;
        res.right = x.right;
        return res;
    }
    Node operator+=(Node &x) {
        *this = *this + x;
        return *this;
    }
};

auto operator<<(ostream& o, const Node& x) -> decltype(o){
    return (o << "uu " << x.uu << " ud " << x.ud << " du " << x.du << " dd " << x.dd << " left " << x.left << " right " << x.right);
}

const int base = 1 << 19;
class Tree {
    Node T[base << 1];
    void set_node(int v = 1, int l = 0, int r = base - 1) {
        T[v].left = (l << 1) + 1;
        T[v].right = (r << 1) + 1;
        if (v < base) {
            set_node(v << 1, l, (l + r) >> 1);
            set_node((v << 1) + 1, ((l + r) >> 1) + 1, r);
        }
    }
    public:
    void update(int a, int b, int val) {
        if (a > b) swap(a, b);
        int i = (a >> 1) + base;
        if (b == a + 1) {
            T[i].ud = val;
            T[i].du = val;
        }
        while (i > 1) {
            i >>= 1;
            T[i] = T[i << 1] + T[(i << 1) + 1];
        }
    }
    int query(int a, int b) {
        queue <Node> q;
        stack <Node> s;
        int ind_a = ((a - 1) >> 1) + base;
        int ind_b = ((b - 1) >> 1) + base;
        while (ind_a <= ind_b) {
            if (ind_a & 1) {
                q.push(T[ind_a]);
                // debug(T[ind_a]);
            }
            if (!(ind_b & 1)) {
                s.push(T[ind_b]);
                // debug(T[ind_b]);
            }
            ind_a = ((ind_a + 1) >> 1);
            ind_b = ((ind_b - 1) >> 1);
        }
        Node res;
        if (!q.empty()) {
            res = q.front();
            q.pop();
        } else {
            res = s.top();
            s.pop();
        }
        while (!q.empty()) {
            res += q.front();
            q.pop();
        }
        while (!s.empty()) {
            res += s.top();
            s.pop();
        }
        // debug(res, a % 2, b % 2);
        a &= 1; b &= 1;
        if (a == 0 && b == 0) return res.dd;
        if (a == 0 && b == 1) return res.du;
        if (a == 1 && b == 0) return res.ud;
        if (a == 1 && b == 1) return res.uu;
    }
    Tree() {
        set_node();
    }
    void deb(int n) {
        for (auto i: T)
         if (i.right <= n)
         debug(i);
    }
};

Tree T;

signed main() {
    int n, t;
    scanf("%d%d", &n, &t);
    g = vector<int>((base << 1) + 5, 0);
    for (int i = 1; i < n; i++)
     scanf("%d", &g[(i << 1) - 1]);
    for (int i = 1; i < n; i++)
     scanf("%d", &g[i << 1]);
    for (int i = 1; i <= n; i++) {
        int x;
        scanf("%d", &x);
        T.update((i << 1) - 1, i << 1, x);
    }
    // T.deb(n << 1);
    while (t--) {
        char type;
        cin >> type;
        if (type == 'Z') {
            int a, b, c;
            scanf("%d%d%d", &a, &b, &c);
            if (a > b) swap(a, b);
            if (b == a + 2)
             g[a] = c;
            T.update(a, b, c);
            // T.deb();
        } else {
            int a, b;
            scanf("%d%d", &a, &b);
            printf("%d\n", T.query(a, b));
        }
    }
}