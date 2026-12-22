#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
	double a, x, y;
	cin >> a >> x >> y;
	double b = (a - x) / x + (a - y) / y;
	double capital = b / (b + 1);
	double c = a * (a - y) * x / ((a - x) * y + (a - y) * x);
	double dist = sqrt(a * a - a * c + c * c);
	cout << fixed << setprecision(3) << capital << " " << dist;
	return 0;
}