#include <iostream>
#include <vector>
typedef long long ll;
const int bucket_size = 800;
const int max_n = 1000000;

using namespace std;

void function_done(string name) {
    name += " done\n";
    // cerr << name;
}
void function_called(string name) {
    name += " called\n";
    // cerr << name;
}

class sqrt_bucket {
    public:
    int left, right, lazy = 0, sum = 0;
    void set_left(int set_left, int n) {
        left = set_left;
        right = min(left + bucket_size, n + 1);
        function_done("set_left");
    }
    void add(int x) {
        lazy += x;
        sum += (right - left) * x;
        function_done("add");
    }
};

class sqrt_structure {
    int n;
    vector <int> array;
    sqrt_bucket buckets[max_n / bucket_size + 10];
    void set_buckets_start() {
        function_called("set_buckets_start");
        int i = 0;
        while (i * bucket_size <= n) {
            buckets[i].set_left(i * bucket_size, n);
            bucket_set_sum(&buckets[i]);
            i++;
        }
        function_done("set_buckets_start");
    }
    void bucket_lazy(sqrt_bucket *bucket) {
        for (int i = (*bucket).left; i < (*bucket).right; i++) {
            array[i] += (*bucket).lazy;
        }
        (*bucket).lazy = 0;
        function_done("bucket_lazy");
    }
    void bucket_set_sum(sqrt_bucket *bucket) {
        (*bucket).sum = 0;
        for (int i = (*bucket).left; i < (*bucket).right; i++) {
            (*bucket).sum += array[i];
        }
        function_done("bucket_set_sum");
    }
    void update_bucket(sqrt_bucket *bucket) {
        bucket_lazy(bucket);
        bucket_set_sum(bucket);
        function_done("update_bucket");
    }
    public:
    sqrt_structure(int set_n) {
        n = set_n;
        array.resize(n + 10);
        for (int i = 1; i <= n; i++) scanf("%d", &array[i]);
        set_buckets_start();
        function_done("constructor");
    }
    void update(int left, int right, int value) {
        for (int i = 0; i * bucket_size < n; i++) {
            if (buckets[i].left >= left && buckets[i].right - 1 <= right) buckets[i].add(value);
            if (buckets[i].right - 1 >= left && buckets[i].left < left) {
                update_bucket(&buckets[i]);
                for (int j = left; j < buckets[i].right; j++) {
                    array[j] += value;
                }
                bucket_set_sum(&buckets[i]);
            } else if (buckets[i].right - 1 > right && buckets[i].left <= right) {
                update_bucket(&buckets[i]);
                for (int j = buckets[i].left; j <= right; j++) {
                    array[j] += value;
                }
                bucket_set_sum(&buckets[i]);
            } else if (buckets[i].right - 1 > right && buckets[i].left < left) {
                update_bucket(&buckets[i]);
                for (int j = left; j <= right; j++) {
                    array[j] += value;
                }
                bucket_set_sum(&buckets[i]);
            }
        }
        function_done("update");
    }
    int query(int index) {
        int bucket = 0;
        while ((bucket + 1) * bucket_size < index) bucket++;
        update_bucket(&buckets[bucket]);
        return array[index];
        function_done("query");
    }
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n, q;
    scanf("%d%d", &n, &q);
    sqrt_structure array(n);
    while (q--) {
        string s;
        cin >> s;
        if (s == "query") {
            int x;
            scanf("%d", &x);
            printf("%d\n", array.query(x));
        } else {
            int x, y, z;
            scanf("%d%d%d", &x, &y, &z);
            array.update(x, y, z);
        }
    }
}