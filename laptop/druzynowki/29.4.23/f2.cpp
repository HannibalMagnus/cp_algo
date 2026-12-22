#include <iostream>
typedef unsigned long long ll;

using namespace std;

ll n, a, b, scr;
void back_track(ll x) {
    if (x <= n) scr++;
    else return;
    back_track(x * 10 + a);
    back_track(x * 10 + b);
}

int main() {
    scanf("%lld%lld%lld", &n, &a, &b);
    back_track(b);
    if (a != 0) back_track(a);
    printf("%lld\n", scr);
}