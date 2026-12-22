#include <iostream>
#include <algorithm>
#include <queue>

using namespace std;

struct movie {
    int beginning;
    int end;
};

int n;
movie movies[250000];
bool movie_comp(movie a, movie b) {
    if (a.beginning < b.beginning) return true;
    else if (a.end <= b.end) return true;
    return false;
}

bool check(int x) {
    // cout << x << "------------------------------------------\n";
    priority_queue <int> currently_watched;
    int free = x;
    for (int i = 0; i < n; i++) {
        while (!currently_watched.empty() && -currently_watched.top() <= movies[i].beginning) {
            // cout << "free++\n";
            free++;
            currently_watched.pop();
        }
        // cout << i << " " << free;
        // if (!currently_watched.empty()) cout << " " << currently_watched.top();
        // cout << "\n";
        if (free <= 0) return false;
        free--;
        currently_watched.push(-movies[i].end);
    }
    return true;
}

int bs(int l, int r) {
	while (l < r) {
		int mid = (l + r) / 2;
		if ( check(mid) )
			r = mid;
		else {
			l = mid + 1;
		}
	}
	return l;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> movies[i].beginning >> movies[i].end;
    }
    sort(movies, movies + n, movie_comp);
    // for (int i = 0; i < n; i++) {
    //     cout << movies[i].beginning << " " << movies[i].end << "\n";
    // }
    cout << bs(1, n) << "\n";
}