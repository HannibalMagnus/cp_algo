#include <iostream>
#include <algorithm>
#include <vector>
#include <limits>
#include <map>
#include <unordered_map>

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

using ll = long long;

vector <pair <int, int> > punkty;

inline ll sq(int x) {
	return x * x;
}

int main()
{
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n;
	cin >> n;
	for (int i = 0; i < n; ++i)
	{
		static int x;
		static int y;
		cin >> x >> y;
		punkty.push_back({ x,y });
	}
	ll wyn = 0;
	for (int i = 0; i < n; ++i)
	{
		auto test = new map<pair<int, int>, bool>;
		auto odleglosci = new vector<ll>;
        odleglosci->push_back(-1);
		static ll ile;
        ile = 0;
		static int xi;
        xi = punkty[i].first;
		static int yi;
        yi = punkty[i].second;
		for (int j = 0; j < n; ++j) if (i != j)
		{
			static int xj;
            xj = punkty[j].first;
			static int yj;
            yj = punkty[j].second;
			odleglosci->push_back(sq(xi - xj) + sq(yi - yj));
			static pair<int, int> positive;
            positive = { xj - xi,yj - yi };
			static pair<int, int> negative;
            negative = { -positive.first,-positive.second };
			if ((*test)[positive]) --ile;
			else
			{
				(*test)[positive] = true;
				(*test)[negative] = true;
			}
		}
        sort(odleglosci->begin(), odleglosci->end());
        static int cnt;
        cnt = 0;
        // cerr << *odleglosci << "\n";
		for (int j = 1; j < odleglosci->size(); j++)
		{
			if ((*odleglosci)[j] == (*odleglosci)[j - 1]) cnt++;
            else {
                // cerr << cnt << "\n";
			    if (cnt >= 2) ile += (ll)cnt * ((ll)cnt - 1) / 2;
                cnt = 1;
            }
		}
		if (cnt >= 2) ile += (ll)cnt * ((ll)cnt - 1) / 2;
		wyn += ile;
	}
	cout << wyn << "\n";
	return 0;
}