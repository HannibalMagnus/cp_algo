#include <iostream>

using namespace std;

string plate[1003];
int dp3[1003][1003];
int dp1[1003][1003];
int dp2[1003][1003];
int dp4[1003][1003];
int us[1003][1003];
int ls[1003][1003];
int ds[1003][1003];
int rs[1003][1003];

int main() {
    int n, m, mn = 1e6;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> plate[i];
        plate[i] = '.' + plate[i] + '.';
    }
    for (int i = -2; i < m; i++) {
        plate[0] += '.';
    }
    plate[n + 1] = plate[0];

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (plate[i][j] == '#') us[i][j] = us[i - 1][j] + 1;
            if (plate[i][j] == '#') ls[i][j] = ls[i][j - 1] + 1;
        }
    }
    for (int i = n; i > 0; i--) {
        for (int j = m; j > 0; j--) {
            if (plate[i][j] == '#') ds[i][j] = ds[i + 1][j] + 1;
            if (plate[i][j] == '#') rs[i][j] = rs[i][j + 1] + 1;
        }
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) cout << rs[i][j] << " ";
        cout << "\n";
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) cout << ls[i][j] << " ";
        cout << "\n";
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) cout << us[i][j] << " ";
        cout << "\n";
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) cout << ds[i][j] << " ";
        cout << "\n";
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (plate[i][j] == '#') dp1[i][j] = min(dp1[i - 1][j - 1], min(us[i - 1][j], ls[i][j - 1])) + 1;
            cout << dp1[i][j] << " ";
        }
        cout << "\n";
    }
    for (int i = n; i > 0; i--) {
        for (int j = 1; j <= m; j++) {
            if (plate[i][j] == '#') dp2[i][j] = min(dp2[i + 1][j - 1], min(us[i + 1][j], rs[i][j - 1])) + 1;
            cout << dp2[i][j] << " ";
        }
        cout << "\n";
    }
    for (int i = 1; i <= n; i++) {
        for (int j = m; j > 0; j--) {
            if (plate[i][j] == '#') dp3[i][j] = min(dp3[i - 1][j + 1], min(ds[i - 1][j], ls[i][j + 1])) + 1;
            cout << dp3[i][j] << " ";
        }
        cout << "\n";
    }
    for (int i = n; i > 0; i--) {
        for (int j = m; j > 0; j--) {
            if (plate[i][j] == '#') dp4[i][j] = min(dp4[i + 1][j + 1], min(ds[i + 1][j], rs[i][j + 1])) + 1;
            cout << dp4[i][j] << " ";
        }
        cout << "\n";
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (plate[i][j] == '#') {
                if (plate[i - 1][j] == '.' && plate[i][j - 1] == '.') mn = min(mn, dp4[i][j]);
                if (plate[i - 1][j] == '.' && plate[i][j + 1] == '.') mn = min(mn, dp2[i][j]);
                if (plate[i + 1][j] == '.' && plate[i][j - 1] == '.') mn = min(mn, dp3[i][j]);
                if (plate[i - 1][j] == '.' && plate[i][j - 1] == '.') mn = min(mn, dp1[i][j]);
            }
        }
    }

    cout << "SPRAWDZAM WIERSZE\n";
    for (int i = 1; i <= n; i++) {
        cout << "```" << i << "\n";
        int c = 0;
        for (int j = 1; j <= m; j++) {
            cout << j << "\n";
            if (plate[i][j] == '#')
                c++;
            else {
                cout << "mam kropke";
                if (c > 0) {
                    cout << " i mam ciag " << c << "\n";
                    mn = min(mn, c);
                    cout << "mn to teraz " << mn;
                    c = 0;
                }
                cout << "\n";
            }
        }
        if (c > 0) mn = min(mn, c);
    }
    cout << "SPRAWDZAM KOLUMNY\n";
    for (int i = 1; i <= m; i++) {
        cout << "```" << i << "\n";
        int c=0;
        for (int j = 1; j <= n; j++) {
            cout << j << "\n";
            if (plate[j][i] == '#')
                c++;
            else {
                cout << "mam kropke";
                if (c != 0) {
                    cout << " i mam ciag " << c << "\n";
                    mn = min(mn, c);
                    cout << "mn to teraz " << mn;
                    c = 0;
                }
                cout << "\n";
            }
        }
        if (c > 0) mn = min(mn, c);
    }
    cout << mn;
}