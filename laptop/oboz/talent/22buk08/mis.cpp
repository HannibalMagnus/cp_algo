#include <iostream>

using namespace std;

struct street {
    int x1;
    int y1;
    int x2;
    int y2;
};

street tab[501];
int a, b, n;

bool check(int x) {
    int x1, y1, x2, y2;
    x1 = y1 = x - 1;
    x2 = y2 = 1 - x;
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < n; i++) {
            if (tab[i].y1 == tab[i].y2) {
                if (((tab[i].x1 <= x1 && tab[i].x1 >= x2) || (tab[i].x2 <= x1 && tab[i].x2 >= x2) || (tab[i].x2 >= x1 && tab[i].x1 <= x2)) && tab[i].y1 <= y1 && tab[i].y1 >= y2) {
                    x1 = max(x1, tab[i].x2);
                    x2 = min(x2, tab[i].x1);
                    y1 = max(y1, tab[i].y2);
                    y2 = min(y2, tab[i].y1); 
                }
            } else {
                if (((tab[i].y1 <= y1 && tab[i].y1 >= y2) || (tab[i].y2 >= y2 && tab[i].y2 <= y1) || (tab[i].y2 >= y1 && tab[i].y1 <= y2)) && tab[i].x1 <= x2 && tab[i].x1 >= x2) {
                    y1 = max(y1, tab[i].y2);
                    y2 = min(y2, tab[i].y1);
                    x1 = max(x1, tab[i].x2);
                    x2 = min(x2, tab[i].x1); 
                }
            }
        }
    }
    if ((a > x1 || a < x2) && (b > y1 || b < y2)) return true;
    return false;
}

int bs(int l, int r) {
	while (l < r) {
		int mid = (l + r + 1) / 2;
		if ( check(mid) )
			l = mid;
		else {
			r = mid - 1;
		}
	}
	return l;
}

int main() {
    cin >> a >> b >> n;
    for (int i = 0; i < n; i++) {
        int x1, x2, y1, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        if (x1 > x2) swap(x1, x2);
        if (y1 > y2) swap(y1, y2);
        tab[i] = {x1, y1, x2, y2};
    }
    //if (!check(1)) cout << 0;
    cout << bs(1, max(a, b));
}