#include <iostream>

using namespace std;

int n, m;
char tab[500005];

bool check(int x) {
    int c=0;
    for (int i=0; i<n; i++) {
        if (tab[x]=='+') {
            c++;
            i+=x-1;
        }
    }
    if (c<=m) {
        return true;
    }
    return false;
}

int bs(int l, int r) {
	while(l < r) {
		int mid = (l + r) / 2;
		if(check(mid)) {
			r = mid;
		}
		else {
			l = mid + 1;
		}
	}
	return l;
}

int main() {
    cin>>n;
    for (int i=0; i<n; i++) {
        cin>>tab[i];
    }
    cin>>m;
    cout<<bs(0, n);
}