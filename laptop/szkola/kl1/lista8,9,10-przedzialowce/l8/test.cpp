#include <iostream>
#include <set>

using namespace std;

set <int> st;

void remove(int x, set <int> *st) {
    if (*(*st).lower_bound(x) == x) (*st).erase((*st).lower_bound(x));
}

int main() {
    st.insert(1);
    st.insert(1);
    st.insert(3);
    remove(1, &st);
    printf("%d\n", st.size());
}