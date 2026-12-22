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
//#define DEBUG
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
	int n;
	cin >> n;
	vector<pll>T;
	vector<pll>now;
	vll sorx, sory;
	for(int i = 1; i <= n; i++) {
		ll x, y;
		cin >> x >> y;
		T.eb(x, y);
		sorx.eb(x), sory.eb(y);
		now.eb(x + y, x - y);
	}
	sort(all(sorx)), sort(all(sory));
	ll d;
	cin >> d;
	debug(now, d);
	ll lx = (sorx[n / 2] + sory[n / 2]), rx = (sorx[(n + 1) / 2] + sory[(n + 1) / 2]);
	ll ly = (sorx[n / 2] - sory[n / 2]), ry = (sorx[(n + 1) / 2] - sory[(n + 1) / ]);
	debug(lx, rx, ly, ry);
	auto get_ans = [&](ll X, ll Y) {
		//debug(X, Y);
		ll ans = 0;
		for(auto [x, y] : T) {
			ans += (abs(X - x) + abs(Y - y));
		}
		return ans;
	};
	ll mnX = -1e18, mxX = 1e18, mnY = -1e18, mxY = 1e18;
	for(auto [a, b] : now) {
		debug(a - d, a + d, b - d, b + d);
		mnX = max(mnX, a - d), mxX = min(mxX, a + d), mnY = max(mnY, b - d), mxY = min(mxY, b + d);
	}
	debug(mnX, mxX, mnY, mxY);
	if(mnX > mxX || mnY > mxY) {
		cout << "impossible\n";
		return;
	}
	if(mnX <= lx && rx <= mxX && mnY <= ly && ry <= mxY) {
		cout << get_ans(sorx[n / 2], sory[n / 2]) << '\n';
        //assert(0);
		return;
	}
	//A = x + y, B = x - y
	//(A + B) / 2, (A - B) / 2;
	vector<pll>pkt = {make_pair(mnX, mnY), make_pair(mxX, mnY), make_pair(mxX, mxY), make_pair(mnX, mxY)};
	ll ans = 1e18;
	for(int i = 0; i < 4; i++) {
		ll x1 = pkt[i].st + pkt[i].nd, y1 = pkt[i].st - pkt[i].nd;
		ll x2 = pkt[(i + 1) % 4].st + pkt[(i + 1) % 4].nd, y2 = pkt[(i + 1) % 4].st - pkt[(i + 1) % 4].nd;
		if(x1 > x2) {
			swap(x1, x2);
			swap(y1, y2);
		}
		int np = 0;
		if(x1 & 1) {
			np = 1;
		}
		ll l = 0, r = (x2 - x1) / 2;
		if(np) {
			r--;
		}
		auto get_res = [&](ll x) {
			ll X = (x1 + np + 2 * x) / 2;
			ll dy = (np + 2 * x);
			ll Y = y1;
			if(y2 > y1) {
				Y = (Y + dy) / 2;
			}
			else {
				Y = (Y - dy) / 2;
			}
			return get_ans(X, Y);
		};
		//for(int i = l; i <= r; i++) {
			//debug(get_res(i));
		//}
		debug(i);
		while(l < r) {
			ll mid1 = l + (r - l) / 3;
			ll mid2 = r - (r - l) / 3;
			ll A = get_res(mid1), B = get_res(mid2);
			debug(l, r, A, B);
			if(A > B) {
				l = mid1 + 1;
			}
			else if(A < B) {
				r = mid2 - 1;
			}
			else {
				l = mid1 + 1, r = mid2;
			}
		}
		ans = min(ans, get_res(l));
	}
	cout << ans << '\n';
}
int main() {
	fastio();
	int t = 1;
	//cin >> t;
	while(t--) {
		solve();
	}
}