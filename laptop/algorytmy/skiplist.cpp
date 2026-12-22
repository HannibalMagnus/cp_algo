#include<iostream>
#define inf 1'000'000'000
using namespace std;

struct node {
    bool boundry;
    int val;
    node* left;
    node* right;
    node* up;
    node* down;
    node(int set_val = 0, bool is_boundry = 0) {
        val = set_val;
        boundry = is_boundry;
        left = right = up = down = nullptr;
    }
    ~node() {
        if (left != nullptr) left->right = right;
        if (right != nullptr) right->left = left;
    }
    void extend_boundry() {
        node* right_boundry = right;
        while (!right_boundry->boundry) right_boundry = right_boundry->right;
        down = new node(-inf, true);
        down->up = this;
        right_boundry->down = new node(inf, true);
        right_boundry->down->up = right_boundry;
        down->right = right_boundry->down;
        (right_boundry->down)->left = down;
        // cerr << down->right->val << "\n";
    }
};

class List {
    node* left_down;
    void row_insert(node* x, node* prev) {
        x->right = prev->right;
        prev->right = x;
        x->left = prev;
        if (x->right != nullptr) x->right->left = x;
    }
    void go_down(node* prev, int val) {
        node* x = new node(val);
        row_insert(x, prev);
        while (rand() % 2 == 0) {
            while (true) {
                if (prev->boundry) {
                    prev->extend_boundry();
                    prev = prev->down;;
                    left_down = prev;
                    break;
                }
                if (prev->down != nullptr) {
                    prev = prev->down;
                    break;
                }
                prev = prev->left;
            }
            cerr << "go_down" << prev->val << "\n";
            node* temp = new node(val);
            row_insert(temp, prev);
            temp->up = x;
            x->down = temp;
            x = temp;
        }
    }
    public:
    node* predecessor(int x) {
        node* crawl = left_down;
        while (true) {
            cerr << "crawl " << crawl->val << "\n";
            if (crawl->up == nullptr) {
                if ((crawl->right)->val > x) return crawl;
                else crawl = crawl->right;
            } else {
                if ((crawl->right)->val <= x) crawl = crawl->right;
                else crawl = crawl->up;
            }
        }
    }
    node* successor(int x) {
        node* crawl = left_down;
        while (true) {
            if (crawl->up == nullptr) {
                if (crawl->val >= x) return crawl;
                else crawl = crawl->right;
            } else {
                if ((crawl->right)->val <= x) crawl = crawl->right;
                else crawl = crawl->up;
            }
        }
    }
    void insert(int x) {
        go_down(predecessor(x), x);
    }
    List() {
        left_down = new node(-inf, true);
        left_down->right = new node(inf, true);
        (left_down->right)->left = left_down;
    }
};

List my_list;

int main() {
    int n;
    scanf("%d", &n);
    while (n--) {
        int t, x;
        scanf("%d%d", &t, &x);
        if (t == 0) my_list.insert(x);
        if (t == 1) printf("%d\n", my_list.predecessor(x)->val);
        if (t == 2) printf("%d\n", my_list.successor(x)->val);
    }
}