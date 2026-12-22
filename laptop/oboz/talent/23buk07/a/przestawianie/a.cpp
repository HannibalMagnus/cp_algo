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
#define maxn
#define all(x) x.begin(),x.end()
typedef long long ll;

vector <int> v;

priority_queue <int> pq;
queue <int> q;

signed main() {
    int n;
    scanf("%d", &n);
    int scr = n;
    v.resize(n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &v[i]);
    }
    sort(all(v));
    int last_element = -1;
    int size = 0;
    for (int i: v) {
        size++;
        if (i != last_element) {
            q.push(size);
            scr--;
            size = 0;
            last_element = i;
        }
    }
    int free = 0;
    while (!q.empty()) {
        if (q.front() < free - 1) {
            pq.push(q.front());
            scr++;
            free -= q.front();
            q.pop();
        } else {
            if (!pq.empty())
            if (pq.top() > q.front()) {
                free++;
                free += pq.top();
                pq.pop();
                pq.push(q.front());
            } else {
                free++;
            }       
            else free++;
        }
        q.pop();
    }
    scr += pq.size();
    printf("%d\n", scr);
}
