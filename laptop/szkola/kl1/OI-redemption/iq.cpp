#include <iostream>
#include <unordered_map>
#include <queue>

using namespace std;

int base[1000006];
unordered_map <int, queue <int> > waiting;
unordered_map <int, queue <int> > subsequnces;
bool finished[1000006];
// int elements_left[1000006];

//makes the program know, we marked the elements
void release(int x) {
    int q_size = waiting[x].size();
    while (q_size--) {
        int current = waiting[x].front();
        waiting[x].pop();
        // cerr << '`' << current << '`';
        // elements_left[current]--;
        if (!subsequnces[current].empty()) {
            waiting[subsequnces[current].front()].push(current);
            subsequnces[current].pop();
        }
        else finished[current] = true;
    }
}

int main() {
    // cerr << sizeof(waiting) + " waiting " + sizeof(subsequnces) << " subsequnces " << sizeof(base) << " base " << (sizeof(waiting) + sizeof(subsequnces) + sizeof(base)) / (1 << 20);
    int m;
    scanf("%d", &m);
    for (int i = 0; i < m; i++) scanf("%d", &base[i]);
    int n;
    scanf("%d", &n);
    //read
    for (int i = 0; i < n; i++) {
        int len;
        scanf("%d", &len);
        // elements_left[i] = len;
        for (int j = 0; j < len; j++) {
            int temp;
            scanf("%d", &temp);
            subsequnces[i].push(temp);
        }
        waiting[subsequnces[i].front()].push(i);
        subsequnces[i].pop();
    }
    // cerr << "\n";
    for (int i = 0; i < m; i++) {
        // cerr << base[i] << "\n";
        // for (int j = 0; j < n; j++) cerr << subsequnces[j].front() << " ";
        // cerr << "\n";
        release(base[i]);
        // cerr << "\n";
        // for (int j = 0; j < n; j++) cerr << subsequnces[j].size() << " ";
        // cerr << "\n";
    }
    for (int i = 0; i < n; i++) {
        if (finished[i]) printf("TAK\n");
        else printf("NIE\n");
        // cerr << subsequnces[i].size() << "\n";
    }
    return 0;
}