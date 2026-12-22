#include <iostream>

using namespace std;

string words[1000006];

int main() {
    int n, q;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        cin >> words[i];
    }
    scanf("%d", &q);
    for (int i = 0; i < q; i++) {
        string word, goodword;
        int goodwords = 0, s;
        cin >> word;
        s = word.size();
        for (int j = 0; j < n; j++) {
            if (words[j].size() == s) {
                bool b = true;
                for (int k = 0; k < s; k++) {
                    if (word[k] != '?' && word[k] != words[j][k]) b = false;
                }
                if (b) {
                    goodwords++;
                    goodword = words[j];
                }
            }
        }
        if (goodwords == 1) cout << goodword << "\n";
        else printf("%d\n", goodwords);
    }
}