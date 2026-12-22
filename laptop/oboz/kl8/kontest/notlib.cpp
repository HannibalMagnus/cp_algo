#include <iostream>
#include <algorithm>

#include "notlib.h"


namespace {

/*
 * IN:
 * n
 * width[n]
 * OUT:
 * queries
 * library comment
 */

const int N = 2e3+7;

int width[N], n;




bool initDone = false, ansDone = false;
int queries = 0;

// Function used to print an output
// in a format accepted by the checker.
void output(std::string comment) {
    std::cout << "Number of queries: " << queries << "\n";
    std::cout << comment << "\n";
}

// If condition is failed, we print an error.
// Outputing error here guarantees "Wrong Answer" verdict,
// therefore we don't need to end the program afterwards.
void assertCondition(bool cond, std::string err_msg) {
    if (!cond){
        output(err_msg);
        exit(0);
    }
}

void check() {
    assertCondition(initDone && !ansDone, "Queries order is incorrect");
}

}  // namespace

int init() {

    assertCondition(!initDone, "Init done twice");
    std::cin >> n;
    for(int i = 0; i < n; i++){
        std::cin >> width[i];
    }
    initDone = true;
    return n;
}


// standard C++ function.
int getHeight(int w) {
    queries++;
    check();
    assertCondition((w >= 1 && w <= 10000000), "Incorrect function parameter "+std::to_string(w));
    int res = 1;
    for(int i = 0, sum = 0; i < n; i++){
        if(w < width[i]){
            return 0;
        }
        if(sum+width[i] > w){
            res++;
            sum = 0;
        }
        sum += width[i]+1;
    }

    return res;
}

void answer(int area) {
    check();

    std::string ans = std::to_string(area);

    output("You guessed the: \n" + ans);
}
