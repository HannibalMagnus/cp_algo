#include <iostream>
#include <algorithm>
#define mod1 1000000009
#define mod2 1000000007
typedef long long ll;

using namespace std;

ll pow(ll a, ll b, ll mod) {
	if (b == 0) {
		return 1;
	}
	ll c = pow(a, b / 2, mod);
	if (b % 2 == 0) {
		return (c * c) % mod;
	} else {
		return (((c * c) % mod) * a) % mod;
	}
}

ll mod_div(ll a, ll mod) {
	return pow(a, mod - 2, mod);
}

const int base = 29;
void make_hash(string s, ll *arr, ll mod) {
	*arr = (int)(s[0] - 'a' + 1);
	for (int i = 1; i < s.size(); i++) {
		*(arr + i) = (*(arr + i - 1) + (s[i] - 'a' + 1) * pow(base, i, mod)) % mod;
	}
}

ll hash1[1000006];
ll hash2[1000006];
ll rev_hash1[1000006];
ll rev_hash2[1000006];

pair<ll, ll> get_hash(ll a, ll b) {
	ll hs1 = (hash1[b] * mod_div(pow(base, a, mod1), mod1)) % mod1;
	ll hs2 = (hash2[b] * mod_div(pow(base, a, mod2), mod2)) % mod2;
	return {hs1, hs2};
}

pair<ll, ll> get_rev_hash(ll a, ll b) {
	ll hs1 = (rev_hash1[b] * mod_div(pow(base, a, mod1), mod1)) % mod1;
	ll hs2 = (rev_hash2[b] * mod_div(pow(base, a, mod2), mod2)) % mod2;
	return {hs1, hs2};
}

int main() {
	cin.tie(0);
	string s;
	cin >> s;
	make_hash(s, hash1, mod1);
	make_hash(s, hash2, mod2);
	reverse(s.begin(), s.end());
	make_hash(s, rev_hash1, mod1);
	make_hash(s, rev_hash2, mod2);
	int q;
    scanf("%d", &q);
    while (q--) {
        ll a, b;
        scanf("%lld%lld", &a, &b);
        auto x = get_hash(a, b), y = get_rev_hash(a, b);
        printf("%lld %lld %lld %lld\n", x.first, x.second, y.first, y.second);
    }
}