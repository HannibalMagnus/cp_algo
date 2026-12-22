#include <iostream>

using namespace std;

int lcs[2137][2137];
int get_lcs(int i, int j) {return (i < 0 || j < 0) ? 0 : lcs[i][j];}
void set_lcs(string a, string b) {
    int n = a.size(), m = b.size();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            lcs[i][j] = max(get_lcs(i - 1, j), get_lcs(i, j - 1));
            if (a[i] == b[j]) lcs[i][j] = max(lcs[i][j], get_lcs(i - 1, j - 1) + 1);
        }
    }
}
string retrieve_lcs(string a, string b) {
    int n = a.size(), m = b.size();
    string rev_scr;
    int i = n - 1, j = m - 1;
    while (i >= 0 && j >= 0) {
        if (lcs[i][j] == get_lcs(i - 1, j)) i--;
        else if (lcs[i][j] == get_lcs(i, j - 1)) j--;
        else {
            rev_scr += a[i];
            i--;
            j--;
        }
    }
    string scr;
    for (int i = rev_scr.size() - 1; i >= 0; i--) {
        scr += rev_scr[i];
    }
    return scr;
}

int main() {
    string a, b;
    cin >> a >> b;
    set_lcs(a, b);
    cout << retrieve_lcs(a, b) << "\n";
}