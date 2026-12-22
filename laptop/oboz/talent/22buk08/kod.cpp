#include <iostream>
#include <vector>
#include <map>

using namespace std;

vector <string> str;
map <string, int> m;

int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

int main() {
    int n;
    cin >> n;
    if (n == 2) {
        char c;
        string s1, s2;
        cin >> c >> s1 >> c >> s2;
        int s1s = s1.size(), s2s = s2.size();
        if (s1 == s2) cout << s1s << "\n" << s1;
        else if (s1 + s2 == s2 + s1) cout << s1s + s2s << "\n" << s1 + s2;
        else {
            string s12, s21;
            for (int i = 0; i < s1s / gcd(s1s, s2s); i++) s12 += s2;
            for (int i = 0; i < s2s / gcd(s1s, s2s); i++) s21 += s1;
            if (s12 == s21) cout << s1s * s2s / gcd(s1s, s2s) << "\n" << s12;
            else cout << "NIE";
        }
    } else {    
        for (int i = 0; i < n; i++) {
            char c;
            string s;
            cin >> c >> s;
            str.push_back(s);
        }
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                string s = str[i] + str[j];
                str.push_back(s);
            }
        }
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                for (int k = 0; k < n; k++) {
                    string s = str[i] + str[j] + str[k];
                    str.push_back(s);
                }
            }
        }
        for (string s: str) m[s]++;
        int mn = 1e9;
        string mns = "2137";
        for (auto i: m) if (i.second > 1) if (mn > i.first.size()) {
            mn = i.first.size();
            mns = i.first;
        }
        if (mns != "2137") cout << mn << "\n" << mns;
        else cout << "NIE";
    }
    //------------------------------------------------------------------------------------------------------------------
    // int mn = 1e9;
    // string s1, s2, ps = "2137", dummy;
    // cin >> dummy >> s1 >> dummy >> s2;
    // int bit1 = 0, bit2 = 0;
    // for (int i = 0; i < 1<<10; i++) {
    //     for (int j = i + 1; j < 1<<10; j++) {
    //         string ts1, ts2;
    //         int tb1 = bit1, tb2 = bit2;
    //         for (int k = 0; k < 10; k++) {
    //             if (tb1 % 2 == 0) ts1 += s1;
    //             else ts1 += s2;
    //             tb1 /= 2;
    //         }
    //         for (int k = 0; k < 10; k++) {
    //             if (tb2 % 2 == 0) ts2 += s1;
    //             else ts2 += s2;
    //             tb2 /= 2;
    //         }
    //         if (ts1 == ts2) {
    //             bool b = true;
    //             int index = 0;
    //             while (b) {
    //                 b = false;
    //                 bool s1b = true;
    //                 if (index + s1.size() <= ts1.size()) for (int k = 0; k < s1.size(); k++) if (ts1[k+index] != s1[k]) {
    //                     s1b = false;
    //                     k = 2137;
    //                 }
    //                 if (s1b) {
    //                     b = true;
    //                     index += s1.size();
    //                 }
    //                 bool s2b = true;
    //                 if (index + s2.size() <= ts1.size()) for (int k = 0; k < s2.size(); k++) if (ts1[k+index] != s2[k]) {
    //                     s2b = false;
    //                     k = 2137;
    //                 }
    //                 if (s2b) {
    //                     b = true;
    //                     index += s2.size();
    //                 }
    //             }
    //             if (ts1.size() - index < mn) {
    //                 mn = ts1.size() - index;
    //                 ps = "";
    //                 for (int k = index; k < ts1.size(); k++) {
    //                     ps += ts1[k];
    //                 }
    //             }
    //         }
    //         bit2=j;
    //     }
    //     bit1=i;
    // }
    // if (ps == "2137") cout << "NIE";
    // else cout << mn << " " << ps;
}