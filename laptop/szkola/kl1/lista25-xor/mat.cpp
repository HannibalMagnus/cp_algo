#include <iostream>
#include <set>
typedef long long ll;

using namespace std;

int global_id = 0;
struct matrix {
    int id, cost;
    set <int> bits;
    matrix () {
        id = global_id++;
    }
    int clz() {
        return *bits.begin();
    }
    void read(int h, int w) {
        scanf("%d", &cost);
        for (int i = 0; i < h; i++) {
            string s;
            cin >> s;
            for (int j = 0; j < w; j++)
             if (s[j] == '1')
             bits.insert(j + w * i);
        }
    }
    void operator^=(const matrix &x) {
        for (auto i: x.bits) {
            if (bits.lower_bound(i) == bits.end()) bits.insert(i);
            else if (*bits.lower_bound(i) == i) bits.erase(i);
            else bits.insert(i);
        }
    }
};

struct matrix_comp {
    bool operator()(matrix a, matrix b) {
        if (a.clz() < b.clz()) return true;
        if (a.clz() > b.clz()) return false;
        if (a.cost < b.cost) return true;
        if (a.cost > b.cost) return false;
        if (a.id < b.id) return true;
        return false;
    }
};

set <matrix, matrix_comp> st;

int main() {
    int n, w, h;
    scanf("%d%d%d", &n, &h, &w);
    for (int i = 0; i < n; i++) {
        matrix x;
        x.read(h, w);
        st.insert(x);
    }
    ll scr = 0;
    while (!st.empty()) {
        matrix x = *st.begin();
        st.erase(st.begin());
        if (x.bits.empty()) {
            scr += x.cost;
            continue;
        }
        int xclz = x.clz();
        while (true) {
            matrix temp = *st.begin();
            if (temp.clz() == xclz) {
                st.erase(st.begin());
                temp ^= x;
                st.insert(temp);
            } else break;
        }
    }
    printf("%lld\n", scr);
    return 0;                                    
}