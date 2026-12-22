#include <iostream>
typedef long long ll;

using namespace std;

int t[100005];
ll prefix_sum[100005];
void set_sums(int n) {
    for (int i = 1; i <= n + 1; i++) prefix_sum[i] = prefix_sum[i - 1] + t[i];
}

int block_left[100005], block_right[100005];
void set_blocks(int n, int h) {
    // cerr << '^';
    for (int i = 1; i <= n; i++) {
        block_left[i] = 0;
        block_right[i] = n + 1;
    }
    for (int i = 1; i <= n; i++) {
        if (i + h - t[i] <= n) block_left[i + h - t[i]] = i;
        block_left[i] = max(block_left[i], block_left[i - 1]);
    }
    block_right[n + 1] = n + 1;
    for (int i = n; i > 0; i--) {
        if (i - h + t[i] > 0) block_right[i - h + t[i]] = i;
        block_right[i] = min(block_right[i], block_right[i + 1]);
    }
}

ll missing(int h, int x) {
    // cerr << '`';
    ll should_be = h * h;
    ll left = h - (x - block_left[x]);
    ll right = h - (block_right[x] - x);
    should_be -= left * (left + 1) / 2 + right * (right + 1) / 2;
    return should_be - prefix_sum[right - h - 1] + prefix_sum[left - h];;
}

bool check(int n, int h, int k) {
    // cerr << '"';
    set_blocks(n, h);
    for (int i = 1; i <= n; i++) {
        if (missing(h, i) <= k) return true;
    }
    return false;
}

int bin_search(int n, int max_a, int k) {
    int l = max_a + 1, r = max_a + k;
    while (l < r) {
        // cerr << "'";
        int mid = (l + r) / 2 + 1;
        if (check(n, mid, k)) l = mid;
        else r = mid - 1;
    }
    return l;
}

int main() {
    int n, k;
    scanf("%d%d", &n, &k);
    int max_a = 0;
    for (int i = 1; i <= n; i++) {
        scanf("%d", &t[i]);
        max_a = max(max_a, t[i]);
    }
    set_sums(n);
    int x = bin_search(n, max_a, k);
    if (!check(n, x, k)) x--;
    // for (int i = 1; i <= n; i++) cerr << missing(x, i) << " ";
    // cerr << "\n";
    // set_blocks(n, x);
    // for (int i = 1; i <= n; i++) cerr << block_left[i] << " ";
    // cerr << "\n";
    // for (int i = 1; i <= n; i++) cerr << block_right[i] << " ";
    // cerr << "\n";
    printf("%d\n", x + 1);

}