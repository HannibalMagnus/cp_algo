#include <iostream>
#include <map>
typedef long long ll;

using namespace std;

const int mod = 1000000000;

map <int, int> mp;

int main() {
    ll n = 1, a = 1, b = 1, sum = 2;
    bool bl = true;
    while (bl) {
        a += b + 1;
        b = a - b - 1;
        n++;
        sum += a;
        a %= mod;
        b %= mod;
        sum %= mod;
        if (mp[a] && mp[b]) bl = false;
        mp[b] = 1;
        if (n % 50000 == 0) {
            system("clear");
            switch ((n / 50000) % 8) {
                case 0:
                    printf(".*.\n   \n   \n");
                    break;
                case 1:
                    printf(" *.\n  *\n   \n");
                    break;
                case 2:
                    printf("  .\n  *\n  '\n");
                    break;
                case 3:
                    printf("   \n  *\n *'\n");
                    break;
                case 4:
                    printf("   \n   \n'*'\n");
                    break;
                case 5:
                    printf("   \n*  \n'* \n");
                    break;
                case 6:
                    printf(".  \n*  \n'  \n");
                    break;
                case 7:
                    printf(".* \n*  \n   \n");
                    break;
            }
        }
    }
    printf("%lld\n", n);
}