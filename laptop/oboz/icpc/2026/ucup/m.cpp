#include <iostream>
#include <queue>
#include <algorithm>
#include <vector>
#include <assert.h>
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
#define ntmod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn
#define int long long
typedef long long ll;
typedef long double ld;
inline int popcount(int x) {
    static int scr;
    scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

struct Node {
    // bool end;
    int length;
    Node *l, *r;
    int extensions;
    bool good;
    pii id;
    Node(int set_length=0, bool set_good = false) {
        length = set_length;
        extensions = 0;
        // end = e;
        good = set_good;
        l = nullptr;
        r = nullptr;
        id = {0, 0};
    }
    Node* go_l() {
        if (l == nullptr) l = new Node(length + 1);
        return l;
    }
    Node* go_r() {
        if (r == nullptr) r = new Node(length + 1);
        return r;
    }
};

class Trie {
    public:
    Node root;
    void add_string(string s) {
        Node* current = &root;
        int n = s.size();
        for (int i = 0; i < n; i++) {
            if (s[i] == '0') current = current->go_l();
            else current = current->go_r();
            current->extensions += n - (i + 1);
            current->good = true;
        }
    }
    Node* find_string(string s, int set_id = 0) {
        Node* current = &root;
        int n = s.size();
        for (int i = 0; i < n; i++) {
            if (s[i] == '0') current = current->go_l();
            else current = current->go_r();
            if (set_id) current->id = {set_id, i};
        }
        return current;
    }
    vector <Node*> find_all() {
        vector <Node*> res;
        // auto dfs = [&](Node *current) {
        //     if (current -> good) {
        //         res.push_back(current);
        //         if (current->l != nullptr) dfs(l);
        //         if (current->r != nullptr) dfs(r);
        //     }
        // };
        // dfs(&root);
        queue <Node*> q;
        q.push(&root);
        while (!q.empty()) {
            Node* x = q.front();
            q.pop();
            res.push_back(x);
            if (x->l != nullptr) q.push(x->l);
            if (x->r != nullptr) q.push(x->r);
        }
        return res;
    }
};

string s1, s2;

Trie T;

string suff(string s, int i) {
    string res;
    res.resize(s.size() - i);
    for (int j = i; j < (int)s.size(); j++) res[j-i] = s[j];
    return res;
}

bool comp(Node* a, Node* b) {
    return (a->length) < (b->length);
}

inline void solve() {
    int n, m;
    cin >> n >> m;
    cin >> s1 >> s2;
    for (int i = 0; i < m; i++) T.add_string(suff(s2, i));
    for (int i = 0; i < n; i++) T.find_string(suff(s1, i), i + 1);
    auto v = T.find_all();
    v = {rev(v)};
    int prev_l = -1;
    int scr = 0;
    
}

signed main() {
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
