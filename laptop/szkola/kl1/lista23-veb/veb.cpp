#include <iostream>
#include <unordered_map>
#define inf 8'000'000'000'000'000'000
typedef unsigned long long ull;

using namespace std;

struct veb {
    int k;
    veb* summary;
    unordered_map <ull, veb*> children;
    ull mx, mn;
    ull high(ull x) {
        return x >> (k / 2);
    }
    ull low(ull x) {
        return (x << (k / 2)) >> (k / 2);
    }
    ull merge(ull a, ull b) {
        return (a << (k / 2)) + b;
    }
    public:
    veb(int set_k = 64) {
        k = set_k;
        mx = 0;
        mn = inf;
        if (k == 1) summary = nullptr;
        else summary = new veb(k / 2);
    }
    ull succesor(ull x) {
        if (k == 2) {
            if (mn >= low(x)) return mn;
            else return mx;
        }
        if (!children[high(x)]) {
            ull b = summary->succesor(high(x));
            return merge(b, children[b]->mn);
        }
        if (children[high(x)]->mx < low(x)) {
            ull b = summary->succesor(high(x));
            return merge(b, children[b]->mn);
        }
        return children[high(x)]->succesor(low(x));
    }
    void insert(ull x) {
        mn = min(mn, x);
        mx = max(mx, x);
        if (k > 2) {
            if (!children[high(x)]) children[high(x)] = new veb(k / 2);
            children[high(x)]->insert(low(x));
            summary->insert(high(x));   
        }
    }
};

veb V;

int main() {
    int n;
    scanf("%d", &n);
    while (n--) {
        int t;
        ull x;
        scanf("%d%llu", &t, &x);
        if (t == 0) V.insert(x);
        else printf("%llu", V.succesor(x));
    }
}