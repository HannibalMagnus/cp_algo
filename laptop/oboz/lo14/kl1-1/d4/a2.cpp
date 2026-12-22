#include <iostream>
#include <vector>

using namespace std;

string a, b;

// string recur(int l1 = 0, int l2 = 0, int r1 = a.size(), int r2 = b.size(), int type = 0) {
//     if (l1 >= r1 || l2 >= r2 || type == 2) return "";
//     int cnt1 = 0, cnt2 = 0;
//     while (a[l1] == types[type]) {
//         l1++;
//         cnt1++;
//         if (l1 == r1) break;
//     }
//     while (a[l2] == types[type]) {
//         l2++;
//         cnt2++;
//         if (l2 == r2) break;
//     }
//     string scr;
//     int cnt = min(cnt1, cnt2);
//     while (cnt--) scr += 
// }

int main() {
    cin >> a >> b;
    int n = a.size(), m = b.size();
    string out;
    int i = 0, j = 0;
    while (i < n && j < m) {
        int cnt1k = 0, cnt2k = 0;
        while (a[i] == 'K') {
            i++;
            cnt1k++;
            if (i == n) break;
        }
        while (b[j] == 'K') {
            j++;
            cnt2k++;
            if (j == m) break;
        }
        int cnt1c = 0, cnt2c = 0;
        while (a[i] == 'C') {
            i++;
            cnt1c++;
            if (i == n) break;
        }
        while (b[j] == 'C') {
            j++;
            cnt2c++;
            if (j == m) break;
        }
        int cntk = min(cnt1k, cnt2k), cntc = min(cnt1c, cnt2c);
        while (cntk--) out += 'K';
        while (cntc--) out += 'C';
    }
    cout << out << "\n";
}