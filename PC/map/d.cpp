#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds

using namespace std;

template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
}
template<class A, class B, class C>
ostream& operator<<(ostream& o, const tuple<A, B, C>& t) {
    return o << '(' << get<0>(t) << ", " << get<1>(t) << ", " << get<2>(t) << ')';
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
auto operator<<(ostream& o, const string& s) -> decltype(o) {
    for (const auto& e : s) {
        o << e;
    }
    return o;
}
#define red "\x1b[38;2;255;75;75m"
#define blue "\x1b[38;2;75;75;255m"
#define green "\x1b[38;2;75;255;75m"
#define gray "\x1b[38;2;140;140;140m"
#define cyan "\x1b[38;2;75;255;255m"
#define yellow "\x1b[38;2;255;255;75m"
#define violet "\x1b[38;2;190;100;255m"
#define orange "\x1b[38;2;255;180;50m"
#define reset "\x1b[0m"
#define bold "\x1b[1m"
#define underline "\x1b[4m"
#define italic "\x1b[3m"
#define strikethrough "\x1b[9m"
#define invert "\x1b[7m"
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define deb(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#define debug(c, x...) cerr << "[" #x "]: " << c, [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define deb(...)
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << red << bold << "Assertion failed: " << reset << italic << #x << reset << " in line " << __LINE__ << endl; exit(1); }
#else
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 1'000'000'000
#define llinf 2'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn 200'000
typedef long long ll;
typedef long double ld;
int popcount(int x) {
    int scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

int jp[maxn + 5][20];

struct TrieNode {
    int children[26];
    int parent;
    int id;
    int depth;

    void make_jp() {
        int p_id = parent;
        if (p_id == -1) p_id = 0;
        jp[id][0] = p_id;
        for (int i = 1; i < 20; i++) jp[id][i] = jp[jp[id][i - 1]][i - 1];
    }
    TrieNode(int p = -1, int i = -1, int d = 0) : parent(p), id(i), depth(d) {
        for (int k = 0; k < 26; ++k) {
            children[k] = -1;
        }
    }
};

TrieNode trie_nodes[maxn + 5];
int nxt = 0;

int new_node(int parent = -1) {
    if (nxt < maxn + 5) {
        int new_depth = (parent == -1) ? 0 : trie_nodes[parent].depth + 1;
        trie_nodes[nxt] = TrieNode(parent, nxt, new_depth);
        trie_nodes[nxt].make_jp();
        return nxt++;
    }
    return -1;
}

class Trie {
public:
    int root_index;

    Trie() {
        root_index = new_node();
        // trie_nodes[root_index].make_jp();
    }

    int add_child(int parent, char c) {
        debug(cyan, parent, nxt, c);
        int index = c - 'a';
        if (trie_nodes[parent].children[index] == -1) {
            int new_node_index = new_node(parent);
            trie_nodes[parent].children[index] = new_node_index;
            return new_node_index;
        } else {
            return trie_nodes[parent].children[index];
        }
    }

    int get_lca(int u, int v) {
        debug(violet, u, v);
        if (u == v) return 0;

        int swapped = 1;
        if (trie_nodes[u].depth < trie_nodes[v].depth) {
            std::swap(u, v);
            swapped = -1;
        }

        int pdu = trie_nodes[u].depth, pdv = trie_nodes[v].depth;
        debug(green, pdu, pdv);
        for (int i = 19; i >= 0; i--) {
            if (trie_nodes[u].depth - (1 << i) >= trie_nodes[v].depth) {
                u = jp[u][i];
            }
        }
        debug(yellow, u, v, trie_nodes[u].depth);
        if (u == v) {
            if (pdu == pdv) return 0;
            return swapped;
        }

        for (int i = 19; i >= 0; i--) {
            if (jp[u][i] != jp[v][i]) {
                u = jp[u][i];
                v = jp[v][i];
            }
        }
        debug(blue, u, v);
        int p = jp[u][0];
        auto get_letter = [&](int x) {
            for (int i = 0; i < 26; i++)
             if (trie_nodes[p].children[i] == x)
             return i;
            assert(false);
        };
        debug(orange, get_letter(u), get_letter(v));
        if (get_letter(u) > get_letter(v)) return swapped;
        return -swapped;
    }
} T;

int arr[maxn + 5];

void solve() {
    int q;
    cin >> q;
    int n = 1;
    while (q--) {
        int t;
        cin >> t;
        if (t == 1) {
            int a; char c;
            cin >> a >> c;
            arr[a] = T.add_child(arr[a], c);
        } else if (t == 2) {
            int a;
            cin >> a;
            arr[++n] = arr[a];
        } else {
            int a, b;
            cin >> a >> b;
            int res = T.get_lca(arr[a], arr[b]);
            if (res == 0) cout << "=\n";
            else if (res == 1) cout << ">\n";
            else cout << "<\n";
        }
    }
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
