#include <iostream>
#include <vector>
typedef long long ll;

using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    string str;
    cin >> str;
    int ones = 0;
    for (auto c: str) if (c == '1') ones++;
    if (ones % 2 == 1) {
        printf("NIE\n");
        return 0;
    }
    vector <int> v;
    for (int i = 0; i < n; i++) {
        if (str[2 * i] != str[2 * i + 1]) v.push_back(2 * i);
    }
    if (v.size() > 0) {
        vector <int> change;
        change.push_back(v[0]);
        for (int i = 1; i < v.size(); i++) {
            if (str[change.back()] == str[v[i]]) change.push_back(v[i] + 1);
            else change.push_back(v[i]);
        }
        printf("%d ", change.size());
        for (auto i: change) printf("%d ", i + 1);
        printf("\n");
    } else {
        printf("2 1 2\n");
    }
    for (int i = 1; i <= n; i++) printf("%d ", 2 * i);
    printf("\n");
}