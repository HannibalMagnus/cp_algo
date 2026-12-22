#include <iostream>
#include <algorithm>

using namespace std;
typedef long long ll;

pair <pair <int, int>, ll> tab[100005];

bool check(int x, int y) {
	if (tab[x].first.first > y)
        return true;
    return false;
}

int bs(int l, int r, int x) {
	while (l < r) {
		int mid = (l + r) / 2;
		if (check(mid, x))
			r = mid;
		else {
			l = mid + 1;
		}
	}
	return l-1;
}

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        int l, r;
        ll p;
        cin >> l >> r >> p;
        tab[i] = {{l, r}, p};
    }
    sort(tab+1, tab+1 + n);
    int q;
    cin >> q;
    for (int i = 0; i < q; i++) {
        int x;
        cin >> x;
        int y = bs(0, n, x);
        if (tab[y].first.second < x)
            cout << 0 << "\n";
        else {
            cout << tab[y].second << "\n";
        }
    }
}