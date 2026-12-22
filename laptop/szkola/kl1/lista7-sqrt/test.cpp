#include <iostream>
#include <set>

using namespace std;

set <int> st;

int main() {
    st.insert(1);
    st.insert(2);
    st.insert(3);
    // st.insert(4);
    st.insert(5);
    // st.insert(6);
    st.insert(7);
    st.insert(8);
    st.insert(9);
    for (auto it: st) {
        printf("%d ", it);
        if (it == 5) {
            st.erase(5);
            st.insert(4);
            st.insert(6);
        }
        // else it++;
        // cerr << "'";
    }
    printf("\n");
    for (auto it: st) printf("%d ", it);
    printf("\n");
}