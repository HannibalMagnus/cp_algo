#include <bits/stdc++.h>
#include <fstream>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/trie_policy.hpp>
using namespace __gnu_pbds;
using namespace std;
template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {return o << '(' << p.first << ", " << p.second << ')';}
template<size_t Index = 0, typename... Types>
ostream& printTupleElements(ostream& o, const tuple<Types...>& t) {if constexpr (Index < sizeof...(Types)){if(Index > 0){o << ", ";}o << get<Index>(t);printTupleElements<Index + 1>(o, t);}return o;}
template<typename... Types>
ostream& operator<<(ostream& o, const tuple<Types...>& t){o << "(";printTupleElements(o, t);return o << ")";}
template<class T>
auto operator<<(ostream& o, const T& x) -> decltype(x.end(), o){o << '{';bool first = true;for (const auto& e : x){if (!first){o << ", ";}o << e;first = false;} return o << '}';}
struct custom_hash {static uint64_t splitmix64(uint64_t x) {x += 0x9e3779b97f4a7c15;x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;x = (x ^ (x >> 27)) * 0x94d049bb133111eb;return x ^ (x >> 31);}
size_t operator()(uint64_t x) const {static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();return splitmix64(x + FIXED_RANDOM);}};
// #define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#endif
typedef long long ll;
#define pi pair<int, int>
#define pll pair<ll, ll>
#define st first
#define nd second
#define vi vector<int>
#define vll vector<ll>
#define eb emplace_back
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
typedef tree<int, null_type, less<int>, rb_tree_tag,tree_order_statistics_node_update> ordered_set;
void solve() {
	//ifstream cin("nazwa.in");
	//ofstream cout("nazwa.out");
	int n, m;
	cin >> n >> m;
	vi lft(26, 0);
	vi dok(26, 1e9);
	vector<set<int> >kt(m + 1);
	for(int i = 1; i <= m; i++) {
		for(int j = 0; j < 26; j++) {
			kt[i].insert(j);
		}
	}
    vector<string>A2(n), B2(n);
	for(int i = 1; i < n; i++) {
		string a;
		cin >> a;
        A2[i] = a;
		a = '#' + a;
		string b;
		cin >> b;
        B2[i] = b;
		b = '#' + b;
		vi cnt(26, 0), czyczar(26, 0);
		for(int j = 1; j <= m; j++) {
			if(b[j] == 'Y') {
				cnt[a[j] - 'a']++;
				kt[j].erase(a[j] - 'a');
			}
			else if(b[j] == 'G') {
				cnt[a[j] - 'a']++;
				kt[j].clear();
				kt[j].insert(a[j] - 'a');
			}
			else {
				czyczar[a[j] - 'a'] = 1;
				kt[j].erase(a[j] - 'a');
			}
		}
		for(int j = 0; j < 26; j++) {
			if(czyczar[j]) {
				dok[j] = cnt[j];
			}
			lft[j] = max(lft[j], cnt[j]);
		}
	}
	vector<tuple<int, int, int, int> >kr;
	for(int i = 1; i <= 26; i++) {
		if(lft[i - 1] > 0 || dok[i - 1] < 1e9) {
			debug(i - 1, lft[i - 1], dok[i - 1]);
		}
		kr.eb(1, i + 1, lft[i - 1], dok[i - 1]);
	}
	for(int i = 1; i <= m; i++) {
		//debug(i, kt[i]);
		for(auto x : kt[i]) {
			kr.eb(x + 2, i + 27, 0, 1);
        }
		kr.eb(i + 27, m + 28, 1, 1);
	}
	int N = m + 28;
	vector<tuple<int, int, int> >nkr;
	nkr.eb(m + 28, 1, 1e9);
	for(auto [a, b, L, R] : kr) {
		if(L >= 1) {
			debug(a, b);
			nkr.eb(a, b, R - L);
			nkr.eb(a, N + 2, L);
			nkr.eb(N + 1, b, L);
		}
		else {
			nkr.eb(a, b, R);
		}
	}
	N += 2;
	vector<vi>g(N + 1);
	vector<vi>cap(N + 1, vi(N + 1, 0));
	vector<vi>used(N + 1, vi(N + 1, 0));
	for(auto [a, b, R] : nkr) {
		g[a].eb(b);
		cap[a][b] += R;
		g[b].eb(a);
	}
	for(int i = 1; i <= N; i++) {
		debug(i, g[i]);
	}
	while(1) {
		queue<int>q;
		vi dist(N + 1, 0), pop(N + 1, 0);
		dist[N - 1] = 1;
		q.emplace(N - 1);
        debug(N - 1, cap[N - 1]);
		while(!q.empty()) {
			int v = q.front();
			q.pop();
			for(auto x : g[v]) {
				if(cap[v][x] > 0) {
					if(dist[x] == 0) {
						dist[x] = 1;
						pop[x] = v;
						q.emplace(x);
					}
				}
			}
		}
		if(dist[N] == 0) {
			break;
		}
		vi A;
		int akt = N;
		while(akt != N - 1) {
			A.eb(akt);
			akt = pop[akt];
		}
		A.eb(N - 1);
		reverse(all(A));
		debug(A);
		for(int i = 0; i < sz(A) - 1; i++) {
			cap[A[i]][A[i + 1]]--;
			used[A[i]][A[i + 1]]--;
			cap[A[i + 1]][A[i]]++;
			used[A[i + 1]][A[i]]++;
		}
	}
	//1 -> oryginalne zrodlo, (2-27) -> literki, (28-30) -> indexy, 31 -> oryginalny koniec, 32 -> zrodlo, 33 -> koniec
	for(int i = 1; i <= N; i++) {
		for(int j = 1; j <= N; j++) {
			if(used[i][j]) {
				// debug(i, j);
			}
		}
	}
	string res = "";
	for(int i = 1; i <= m; i++) {
		for(auto x : kt[i]) {
			if(!cap[x + 2][i + 27]) {
				res += 'a' + x;
			}
		}
	}
	for(auto x : res) {
		cout << x;
	}
	cout << '\n';
    auto gen = [&](string a, string b) {
        string res2 = "";
        for(int i = 0; i < m; i++) {
            res2 += '0';
        }
        vi cnt(26, 0);
        for(int i = 0; i < m; i++) {
            if(a[i] == b[i]) {
                res2[i] = 'G';
            }
            else {
                cnt[a[i] - 'a']++;
            }
        }
        for(int i = 0; i < m; i++) {
            if(a[i] != b[i]) {
                if(cnt[b[i] - 'a'] > 0) {
                    cnt[b[i] - 'a']--;
                    res2[i] = 'Y';
                }
                else {
                    res2[i] = 'B';
                }
            }
        }
        // for(auto x : a) {
        //     cout << x << ' ';
        // }
        // cout << '\n';
        //  for(auto x : b) {
        //     cout << x << ' ';
        // }
        // cout << '\n';
        //  for(auto x : res2) {
        //     cout << x << ' ';
        // }
        // cout << '\n';
        return res2;
    };
    for(int i = 1; i < n; i++) {
        // assert(gen(res, A2[i]) == B2[i]);
    }
}
int main() {
	fastio();
	int t = 1;
	//cin >> t;
	while(t--) {
		solve();
	}
}