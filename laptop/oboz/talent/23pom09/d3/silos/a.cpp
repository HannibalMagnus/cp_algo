#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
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
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define check(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define check(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define all(x) x.begin(),x.end()
#define maxn
typedef long long ll;
typedef long double ld;

ld point_distance(int x1, int y1, int x2, int y2) {
    // Find the difference between
    // the x and y coordinates
    int p = (x2 - x1);
    int q = (y2 - y1);
    // Using the distance formula
    ld distance = sqrt(p * p + q * q);
    return distance;
}
 
// Function to find the angle between
// the pair of tangents drawn from the
// point (X2, Y2) to the circle.
ld tangentAngle(int x1, int y1, int x2, int y2, ld radius) {
    // Calculate the distance between
    // the center and exterior point
    ld distance = point_distance(x1, y1, x2, y2);
 
    // Invalid Case
    if (radius / distance > 1 || radius / distance < -1) {
        cout << -1;
    }
 
    // Find the angle using the formula
    ld result = 2 * asin(radius / distance);
 
    // Print the resultant angle
    return result;
}

ld angle(ld x, ld y, ld r) {
    return tangentAngle(x, y, 0, 0, r)/2 + atan(y/x);
}

signed main() {
    
}
