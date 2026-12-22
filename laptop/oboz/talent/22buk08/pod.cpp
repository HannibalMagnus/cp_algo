#include <iostream>
#include <vector>

using namespace std;

int all[20];
int temp[20];
int sum[20];
int tab[20][1002];
vector <int> fin;

int main() {
    int n, m, treshhold;
    cin >> n >> m >> treshhold;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        for (int j = 0; j < m; j++) {
            tab[i][j] = s[j] - '0';
        }
    }
    int mn = n*m;
    for (int i = 0; i < (1 << n - 1); i++) {
        bool b = true;
        for (int j = 0; j < n; j++) {
            all[j] = j;
            sum[j] = 0;
        }
        fin.resize(0);
        int x = i;
        for (int j = n - 2; j >= 0; j--) {
            if (x % 2 == 0) {
                all[j] = all[j + 1];
            } else {
                fin.push_back(j);
            }
            x /= 2;
        }
        fin.push_back(n - 1);
        int divs = 0;
        // cout << i << "-----------------------------------------------------------------\n";
        // for (int j = 0; j < n; j++) cout << all[j] << " ";
        // cout << "\n------------------------\n";
        for (int j = 0; j < m; j++) {
            for ( int k: fin) {
                temp[k] = 0;
            }
            for (int k = 0; k < n; k++) {
                temp[all[k]] += tab[k][j];
            }
            for (int k: fin) {
                // cout << k << " " << temp[k] << "\n";
                if (temp[k] > treshhold) {
                    b = false;
                    // cout << "DSFGHUYGTRFDFG\n";
                }
            }
            // cout << "------------------------\n";
            bool ifdiv = false;
            for (int k: fin) {
                sum[k] += temp[k];
                // cout << k << sum[k] << "\n";
                if (sum[k] > treshhold) {
                    ifdiv = true;
                    // cout << "JHKLGGJHKKNGL\n";
                }
            }
            // cout << "------------------------\n";
            if (ifdiv) {
                // cout << "div\n";
                divs++;
                for (int k: fin) {
                    sum[k] = temp[k];
                }
            }
        }
        x = fin.size() - 1;
        if (b) mn = min(mn, divs + x);
    }
    cout << mn;
}