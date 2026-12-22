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
#define maxn 500'000
#define maxm 1'000'000'000
#define int long long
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

template <int base>
class Tree {
    int T[base << 1];
    public:
    void update(int x, int val) {
        x += base;
        T[x] = val;
        while (x > 1) {
            x >>= 1;
            T[x] = T[2 * x] + T[2 * x + 1];
        }
    }
    int query(int l, int r) {
        int scr = 0;
        l += base;
        r += base;
        while (l <= r) {
            if (l & 1) scr += T[l];
            if (!(r & 1)) scr += T[r];
            l = (l + 1) >> 1;
            r = (r - 1) >> 1;
        }
        return scr;
    }
};

ll make_hash(int a, int b) {return (a * mod7) + b;}

int tmp[maxn + 5][4];
int start[maxn + 5];
int goal[maxn + 5];
int cnt_start[2 * maxn + 5];
int cnt_goal[2 * maxn + 5];

unordered_map <int, int> mp;
void remap(int n) {
    mp.clear();
    int cnt = 1;
    auto on_array = [&](int* arr) {
        for (int i = 1; i <= n; i++) {
            if (!mp[arr[i]]) mp[arr[i]] = cnt++;
            arr[i] = mp[arr[i]];
        }
        return;
    };
    on_array(start);
    on_array(goal);
}

void read(int n) {
    for (int j = 0; j < 4; j++)
     for (int i = 1; i <= n; i++) 
     cin >> tmp[i][j];
    for (int i = 1; i <= n; i++) {
        int a = tmp[i][0], b = tmp[i][1];
        start[i] = (i & 1)? make_hash(a, b) : make_hash(b, a);
    }
    for (int i = 1; i <= n; i++) {
        int a = tmp[i][2], b = tmp[i][3];
        goal[i] = (i & 1)? make_hash(a, b) : make_hash(b, a);
    }
}

bool count(int n) {
    for (int i = 1; i <= 2 * n; i++) cnt_start[i] = cnt_goal[i] = 0;
    for (int i = 1; i <= n; i++) cnt_start[start[i]]++;
    for (int i = 1; i <= n; i++) cnt_goal[goal[i]]++;
    for (int i = 1; i <= 2 * n; i++)
     if (cnt_start[i] != cnt_goal[i])
     return false;
    return true;
}

int brute_solve(int n) {
    int scr = 0;
    for (int i = 1; i <= n; i++) {
        int ind;
        for (int j = i; j <= n; j++)
         if (start[j] == goal[i]) {
            ind = j;
            break;
        }
        scr += ind - i;
        for (int j = ind; j > i; j--) swap(start[j], start[j - 1]);
    }
    return scr;
}

Tree <1 << 20> T;

vector <int> pos_start[maxn + 5];
vector <int> pos_goal[maxn + 5];
int to_sort[maxn + 5];

int count_inv(int n) {
    int scr = 0;
    for (int i = 1; i <= n; i++) T.update(i, 0);
    for (int i = 1; i <= n; i++) {
        scr += T.query(to_sort[i] + 1, n);
        T.update(to_sort[i], 1);
    }
    return scr;
}

int quick_solve(int n) {
    for (int i = 1; i <= n; i++) {
        pos_start[i].clear();
        pos_goal[i].clear();
    }
    for (int i = 1; i <= n; i++) {
        assert(start[i] <= n);
        assert(goal[i] <= n);
        pos_start[start[i]].push_back(i);
        pos_goal[goal[i]].push_back(i);
    }
    for (int i = 1; i <= n; i++) {
        int m = pos_start[i].size();
        for (int j = 0; j < m; j++) {
            to_sort[pos_start[i][j]] = pos_goal[i][j];
        }
    }
    return count_inv(n);
}

void solve() {
    int n;
    cin >> n;
    read(n);

    remap(n);
    if (!count(n)) {
        cout << "NIE\n";
        return;
    }

    cout << quick_solve(n) << "\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    cin >> t;
    while (t--) solve();
}
