#include <iostream>

using namespace std;

bool win[1003];
int moves[1003];

int main() {
    int k;
    cin >> k;
    for (int i = 0; i < k; i++)
        cin >> moves[i];
    for (int i = 1; i <= 1000; i++)
        for (int j = 0; j < k; j++)
            if (i - moves[j] >= 0)
                if (!win[i - moves[j]])
                    win[i] = true;
    int n;
    cin >> n;
    while (n--) {
        int t;
        cin >> t;
        if (win[t])
            cout << "AGATA\n";
        else
            cout << "JULEK\n";
    }
}