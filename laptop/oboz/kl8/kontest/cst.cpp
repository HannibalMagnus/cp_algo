#include <iostream>
#include <vector>

using namespace std;

char tab[502][502];
int column[502];
int row[502];

int main() {
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> tab[i][j];
            if (tab[i][j] == '1') {
                column[j]++;
                row[i]++;
            }
        }
    }
    int c = 0;
    vector<int> columns = {0}, rows = {0};
    for (int i = 0; i < n; i++) {
        c+=row[i];
        if (c > k) {
            cout << "NIE";
            return 0;
        }
        if (c == k) {
            rows.push_back(i);
            c = 0;
        }
    }
    c = 0;
    for (int i = 0; i < m; i++) {
        c+= column[i];
        if (c > k) {
            cout << "NIE";
            return 0;
        }
        if (c == k) {
            columns.push_back(i);
            c = 0;
        }
    }
    for (auto i: columns) {
        cout << i << " ";
    }
    cout << "\n";
    for (auto i: rows) {
        cout << i << " ";
    }
    for (int i = 1; i < columns.size(); i++) {
        for (int j = 1; j < rows.size(); j++) {
            int cn = 0;
            for (int k = columns[i - 1] + 1; k <= columns[i]; k++) { 
                for (int l = rows[j - 1] + 1; l <= rows[j]; l++) {
                    if (tab[l][k] == '1') cn++;
                }
            }
            if(cn != 1) {
                cout << "NIE" << i << j << columns[i] << rows[j];
                return 0;
            }
        }
    }
    cout << "TAK";
    for (int i = 1; i < rows.size(); i++) {
        cout << rows[i]+1 << " ";
    }
    cout << "\n";
    for (int i = 1; i < columns.size(); i++) {
        cout << columns[i]+1 << " ";
    }
}