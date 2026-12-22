#include <iostream>
#include <set>

using namespace std;

set <pair <int, int>> st;
set <pair <int, int>> rset;
pair <int, int> tab[100005];

void print(set <pair <int, int>> s) {
    for (auto it = s.begin(); it != s.end(); it++) {
        cerr << (*it).first << " " << (*it).second << "\n";
    }
}

int main() {
    int n, h;
    scanf("%d%d", &n, &h);
    for (int i = 0; i < n; i++) {
        scanf("%d%d", &tab[i].first, &tab[i].second);
    }
    int scr = 1;
    for (int i = 0; i < n; i++) {
        if (!st.empty()) if ((*st.begin()).first == 0 && (*st.begin()).second == h) {
            st.clear();
            rset.clear();
            st.insert({tab[i - 1].first, tab[i - 1].second});
            rset.insert({-tab[i - 1].first, -tab[i - 1].second});
            scr++;
        }
        cerr << "-----" << i << " ---- " << scr << "\n";
        print(st);
        bool b = true;
        while (b) {
            b = false;
            auto temp = st.lower_bound({tab[i].first, tab[i].second});
            if (temp != st.end()) {
                if ((*temp).second <= tab[i].second) {
                    st.erase(temp);
                    rset.erase({-(*temp).first, -(*temp).second});
                    b = true;
                }
            }
        }
        auto temp = st.lower_bound({tab[i].first, tab[i].second});
        if (temp != st.end()) {
            auto tmp = *temp;
            if (tmp.first <= tab[i].second) {
                tab[i].second = tmp.second;
                st.erase(temp);
                rset.erase({-(*temp).first, -(*temp).second});
            }
        }
        temp = rset.lower_bound({-tab[i].first, -tab[i].second});
        if (temp != rset.end()) {
            auto tmp = *temp;
            if (-tmp.second >= tab[i].first) {
                tab[i].first = -tmp.first;
                rset.erase(temp);
                st.erase({-(*temp).first, -(*temp).second});
            }
        }
        st.insert(tab[i]);
        rset.insert({-tab[i].first, -tab[i].second});
        cerr << "-----" << i << " ---- " << scr << "\n";
        print(st);
    }
    if (!st.empty()) if ((*st.begin()).first == 0 && (*st.begin()).second == h) scr++;
    printf("%d\n", 2 * scr);
}