#include <iostream>

#define uzywajac using
#define przestrzennazw namespace
#define cal int
#define glowny main
#define skanujf scanf
#define drukujf printf
#define sznurek string
#define dla for
#define cw cin
#define cpoza cout
#define dopoki while
#define popchnij_tyl push_back
#define koniecl endl

uzywajac przestrzennazw std;

cal glowny() {
    cal n, suma = 0;
    cw >> n;
    dla (cal i = 0; i < n; i++) {
        cal x;
        skanujf("%d", &x);
        suma += x;
    }
    drukujf("%d\n", suma);
    sznurek s;
    dopoki (n--) {
        s.popchnij_tyl('*');
    }
    cpoza << s << koniecl;
}
