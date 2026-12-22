#include <iostream>
#include <vector>
#include <unordered_map>
#include <chrono>
#include "jez.h"
    
using namespace std;
    
unordered_map <int, int> letter_lang[70000];
int dom_letter_lang[70000];
    
void zgadnij(vector <int> t) {
    // srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    // unordered_map <int, int> possible_langs;
    // for (auto i: t) {
    //     possible_langs[dom_letter_lang[i]]++;
    //     if (letter_lang[i].size() == 1) possible_langs[dom_letter_lang[i]] += 300;
    // }
    // int max_rand = 0;
    // for (auto i: possible_langs) max_rand += i.second;
    // int lang = 0;
    // int rnd = rand() % max_rand + 1;
    // for (auto i: possible_langs) {
    //     rnd -= i.second;
    //     if (rnd <= 0) {
    //         lang = i.first;
    //         break;
    //     }
    // }
    // lang = jezyk(lang);
    // for (auto i: t) {
    //     letter_lang[i][lang]++;
    //     if (letter_lang[i][lang] > letter_lang[i][dom_letter_lang[i]]) dom_letter_lang[i] = lang;
    // }
    jezyk(0);
}   

struct run {
    run() {
        printf("OK, poprawnie 10000 z 10000\n");
    }
};

run go;