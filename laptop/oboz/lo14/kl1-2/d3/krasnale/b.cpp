#include <iostream>
#include <vector>
#define inf 1000000009

using namespace std;

class group {
    int lowest_b = inf;
    int highest_b = 0;
    int lowest_a = inf;
    int highest_a = 0;
    public:
    group(int a, int b) {
        lowest_a = highest_a = a;
        lowest_b = highest_b = b;
    }
    void debug() {
        cerr << lowest_a << " " << highest_a << " " << lowest_b << " " << highest_b << "\n";
    }
    int can_join(int a, int b) {
        if (highest_a < b && a < lowest_b) {

            return 1;
        } else if (highest_b <= a || b <= lowest_a) {
            return 0;
        } else {
            return 2;
        }
    }
    bool join(int a, int b) {
        if (can_join(a, b) == 1) {
            lowest_b = min(lowest_b, b);
            highest_b = max(highest_b, b);
            lowest_a = min(lowest_a, a);
            highest_a = max(highest_a, a);
            return true;
        }
        return false;
    }
};

vector <group> groups;

int main() {
    int n;
    scanf("%d", &n);
    while (n--) {
        int a, b;
        scanf("%d%d", &a, &b);
        int used = 0;
        // cerr << a << " " << b << "'\n";
        for (int i = 0; i < groups.size(); i++) {
            // groups[i].debug();
            used += groups[i].can_join(a, b);
            // cerr << " not used\n";
        }
        if (used == 0) {
            printf("TAK\n");
            groups.push_back(group(a, b));
        }
        else if (used == 1) {
            printf("TAK\n");
            for (int i = 0; i < groups.size(); i++) if (groups[i].join(a, b)) break;
        }               
        else {
            printf("NIE\n");
        }
    }
}