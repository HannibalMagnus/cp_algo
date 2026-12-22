#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds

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
#define asrt(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define maxn 1'000
typedef long long ll;
typedef long double ld;
typedef pair <int, short> p_is;

vector <pair <int, char> > review1;
vector <pair <int, char> > review2;

vector <p_is > pre_parsed_rev1;
vector <p_is > pre_parsed_rev2;

void pre_parse(vector <pair <int, char> > &v0, vector <p_is > &v_res) {
    int prev_type = 0;
    int sum = 0;
    for (auto [i, c]: v0) {
        int type = (c == 'T')? -1 : 1;
        if (type != prev_type) {
            v_res.push_back({sum, prev_type});
            prev_type = type;
            sum = 0;
        }
        sum += i;
    }
    v_res.push_back({sum, prev_type});
}

vector <p_is > parsed_rev1 = {{0, 0}};
vector <p_is > parsed_rev2 = {{0, 0}};

void parse(vector <p_is> &rev1, vector <p_is> &rev2, vector <p_is> &res1, vector <p_is> &res2) {
    int ind1 = 0,  ind2 = 0;
    int time1 = 0, time2 = 0;
    int type1 = 0, type2 = 0;
    int prev_time = 0;
    while (true) {
        if (time1 == time2) {
            if (ind1 >= (int)rev1.size() - 1) return;
            ind1++;
            time1 += rev1[ind1].first;
            type1 = rev1[ind1].second;
            debug(time1, type1);
        } else {
            if (time1 < time2) {
                if (ind1 >= (int)rev1.size() - 1) return;
                ind1++;
                time1 += rev1[ind1].first;
                type1 = rev1[ind1].second;    
                debug(time1, type1);
            } else {
                if (ind2 >= (int)rev2.size() - 1) return;
                ind2++;
                time2 += rev2[ind2].first;
                type2 = rev2[ind2].second;
                debug(time2, type2);
            }
            int new_time = min(time1, time2);
            res1.push_back({new_time - prev_time, type1});
            res2.push_back({new_time - prev_time, type2});
            debug(time1, time2, new_time, prev_time, type1, type2);
            prev_time = new_time;
        }
    }
}

int length[3 * maxn + 5];
int sum1[3 * maxn + 5];
int sum2[3 * maxn + 5];

int max_length(int start, int end) {
    debug(start, end);
    int diff1 = sum1[end] - sum1[start - 1];
    int diff2 = sum2[end] - sum2[start - 1];
    int balance = abs(diff1 - diff2) / 2;
    debug(diff1, diff2, balance);
    int max_scr = length[end] - length[start - 1] - balance;
    debug(max_scr);
    auto [size_end1, type_end1] = parsed_rev1[end];
    auto [size_end2, type_end2] = parsed_rev2[end];
    auto [size_start1, type_start1] = parsed_rev1[start];
    auto [size_start2, type_start2] = parsed_rev2[start];
    debug(parsed_rev1[start], parsed_rev1[end]);
    debug(parsed_rev2[start], parsed_rev2[end]);
    if ((type_end1 < type_end2) && (diff1 < diff2) || (type_end1 > type_end2) && (diff1 > diff2))
     balance -= size_end1;
    debug(balance);
    if ((type_start1 < type_start2) && (diff1 < diff2) || (type_start1 > type_start2) && (diff1 > diff2))
     balance -= size_start1;
    debug(balance);
    debug();
    if (balance <= 0) return max_scr;
    return 0;
}

void solve() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        char c;
        int temp;
        cin >> c >> temp;
        review1.push_back({temp, c});
    }
    int m;
    scanf("%d", &m);
    for (int i = 1; i <= m; i++) {
        char c;
        int temp;
        cin >> c >> temp;
        review2.push_back({temp, c});
    }
    debug(review1);
    debug(review2);
    pre_parse(review1, pre_parsed_rev1);
    debug(pre_parsed_rev1);
    pre_parse(review2, pre_parsed_rev2);
    debug(pre_parsed_rev2);
    parse(pre_parsed_rev1, pre_parsed_rev2, parsed_rev1, parsed_rev2);
    debug(parsed_rev1);
    debug(parsed_rev2);
    n = m = parsed_rev1.size() - 1;
    for (int i = 1; i <= n; i++) {
        length[i] = length[i - 1] + parsed_rev1[i].first;
        sum1[i] = sum1[i - 1] + parsed_rev1[i].first * parsed_rev1[i].second;
        sum2[i] = sum2[i - 1] + parsed_rev2[i].first * parsed_rev2[i].second;
    }
    int scr = 0;
    for (int i = 1; i <= n; i++) 
     for (int j = i; j <= n; j++)
     scr = max(scr, max_length(i, j));
    printf("%d\n", scr);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}
