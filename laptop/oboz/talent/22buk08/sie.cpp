#include <iostream>
#include <algorithm>
#include <cmath>

using namespace std;

struct house {
    long long x;
    long long y;
    float sin;
    float pr_sin;
    void setsin() {
        sin = abs(x) / sqrt(x * x + y * y);
        if (x > 0 && y > 0) {
            pr_sin = sin;
        } else if (x > 0 && y < 0) {
            pr_sin = 2 - sin;
        } else if (x < 0 && y < 0) {
            pr_sin = 2 + sin;
        } else {
            pr_sin = 4 - sin;
        }
    }
};

struct house2 {
    long long x;
    long long y;
    float sin;
    float pr_sin;
    void setsin() {
        sin = abs(x) / sqrt(x * x + y * y);
        if (x > 0 && y > 0) {
            pr_sin = 2 + sin;
        } else if (x > 0 && y < 0) {
            pr_sin = 4 - sin;
        } else if (x < 0 && y < 0) {
            pr_sin = sin;
        } else {
            pr_sin = 2 - sin;
        }
    }
};

house tab[300005];
house2 tab2[300005];

bool comp(house a, house b) {
    if (a.pr_sin <= b.pr_sin) return true;
    return false;
}
bool comp2(house2 a, house2 b) {
    if (a.pr_sin <= b.pr_sin) return true;
    return false;
}

int side(house a, house b) {
	int x1 = b.x;
	int y1 = b.y;
	int x2 = b.x - a.x;
	int y2 = b.y-a.y;
	return x1*y2-x2*y1;
}
// i to jest wieksze od zera to masz po lewej
// jesli to jest rowne 0 to znajduje sie na prostej
// jesli to jest mniejsze od zera to znajduje sie po prawej
// a i b to punkty na prostej
// c to punkt wzgledem proste
bool check(house a, house b) {
    house ap = a;
    swap(ap.x, ap.y);
    ap.y *= -1;
    if (a.x >=0 && a.y > 0) {
        if (b.x < 0 || (b.x == 0 && b.y < 0)) return false;
    } else if (a.x > 0 && a.y <= 0) {
        if (b.y > 0 || (b.y == 0 && b.x < 0)) return false;
    } else if (a.x <= 0 && a.y < 0) {
        if (b.x > 0 || (b.x == 0 && b.y > 0)) return false;
    } else {
        if (b.y < 0 || (b.y == 0 && b.x > 0)) return false;
    }
    if (side(ap, b) >= 0) return true;
    return false;
}

int bs(int l, int r, house h) {
	while (l < r) {
		int mid = (l + r) / 2;
		if ( check(h, tab[mid]) ) l = mid + 1;
		else r = mid;
	}
    if (check(h, tab[l])) return l + 1;
	return l;
}

int side2(house2 a, house2 b) {
	int x1 = b.x;
	int y1 = b.y;
	int x2 = b.x - a.x;
	int y2 = b.y-a.y;
	return x1*y2-x2*y1;
}

bool check2(house2 a, house2 b) {
    house2 ap = a;
    swap(ap.x, ap.y);
    ap.y *= -1;
    if (a.x >=0 && a.y > 0) {
        if (b.x < 0 || (b.x == 0 && b.y < 0)) return false;
    } else if (a.x > 0 && a.y <= 0) {
        if (b.y > 0 || (b.y == 0 && b.x < 0)) return false;
    } else if (a.x <= 0 && a.y < 0) {
        if (b.x > 0 || (b.x == 0 && b.y > 0)) return false;
    } else {
        if (b.y < 0 || (b.y == 0 && b.x > 0)) return false;
    }
    if (side2(ap, b) > 0) return true;
    return false;
}

int bs2(int l, int r, house2 h) {
	while (l < r) {
		int mid = (l + r) / 2;
		if ( check2(h, tab2[mid]) ) l = mid + 1;
		else r = mid;
	}
    if (check2(h, tab2[l])) return l + 1;
	return l;
}

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> tab[i].x >> tab[i].y;
        tab[i].setsin();
        tab2[i].x = tab[i].x;
        tab2[i].y = tab[i].y;
    }
    sort(tab, tab + n, comp);
    sort(tab2, tab2 + n, comp2);
    int mx = 0;
    for (int i = 0; i < n; i++) mx = max(mx, bs(i + 1, n - 1, tab[i]) - i);
    for (int i = 0; i < n; i++) mx = max(mx, bs2(i + 1, n - 1, tab2[i]) - i);
    cout << mx;
}