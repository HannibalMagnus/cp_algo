#include <iostream>
#include <map>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

const int base = 1 << 22;
class Tree {
	int T[base << 1];
	public:
	void update(int a, int b, int val = 1) {
		a += base;
		b += base;
		while (a <= b) {
			if (a % 2 == 1) T[a] += val;
			if (b % 2 == 0) T[b] += val;
			a = (a + 1) >> 1;
			b = (b - 1) >> 1;
		}
	}
	int query(int x) {
		x += base;
		int sum = 0;
		while (x > 0) {
			sum += T[x];
			x >>= 1;
		}
		return sum;
	}
};
		
Tree t;

vector <pair <pair <int, int>, pair <int, int> > > actions;
int answers[250005];

map <int, int> prev_scale;
unordered_map <int, int> scale;
void make_scale() {
	int index = 0;
	for (auto it: prev_scale) scale[it.first] = ++index;
}

void resolve_action(pair <pair <int, int>, pair <int, int> > action) {
	if (action.first.second == 0) t.update(scale[action.second.first], scale[action.second.second]);
	if (action.first.second == 1) answers[action.second.second] =  t.query(scale[action.second.first]);
	if (action.first.second == 2) t.update(scale[action.second.first], scale[action.second.second], -1);
}

int main() {
	ios_base::sync_with_stdio(false);
	int n, q;
	scanf("%d%d", &n, &q);
	for (int i = 1; i <= n; i++) {
		int a, b, c, d;
		scanf("%d%d%d%d", &a, &b, &c, &d);
		prev_scale[b] = 1;
		prev_scale[d] = 1;
		// cerr << a << " " << b << " " << c << " " << d << "\n";
		actions.push_back({{a, 0}, {b, d}});
		actions.push_back({{c, 2}, {b, d}});
	}
	for (int i = 1; i <= q; i++) {
		int a, b;
		scanf("%d%d", &a, &b);
		prev_scale[b] = 1;
		// cerr << a << " " << b << "\n";
		actions.push_back({{a, 1}, {b, i}});
	}
	make_scale();
	sort(actions.begin(), actions.end());
	for (auto action: actions) {
		// cerr << action.first.first << " " << action.first.second << " " << action.second.first << " " << action.second.second << "\n";
		resolve_action(action);
	}
	for (int i = 1; i <= q; i++) {
		printf("%d\n", answers[i]);
	}
}