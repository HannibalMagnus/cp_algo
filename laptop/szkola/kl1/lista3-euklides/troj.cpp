#include <iostream>
#include <cmath>
typedef long long ll;

ll gcd(ll x, ll y) {
    if (y == 0) return x;
    return gcd(y, x % y);
}

double dist(ll x1, ll y1, ll x2, ll y2) {
    return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
}

int main() {
    ll x1, y1, x2, y2, x3, y3;
    scanf("%lld%lld%lld%lld%lld%lld", &x1, &y1, &x2, &y2, &x3, &y3);
    ll edgePoints = gcd(abs(x1 - x2), abs(y1 - y2)) + gcd(abs(x1 - x3), abs(y1 - y3)) + gcd(abs(x2 - x3), abs(y2 - y3));
    double a = dist(x1, y1, x2, y2), b = dist(x1, y1, x3, y3), c = dist(x3, y3, x2, y2);
    double p = (a + b + c) / 2;
    double field = sqrt(p * (p - a) * (p - b) * (p - c));
    // printf("field:%lf, a:%lf, b:%lf, c:%lf, edge:%lld\n", field, a, b, c, edgePoints);
    ll inner = field - (double)edgePoints / 2 + 1.1;
    printf("%lld\n%lld\n", edgePoints, inner);
}