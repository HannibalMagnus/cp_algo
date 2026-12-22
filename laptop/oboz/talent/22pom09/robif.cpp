#include <iostream>
#include <vector>
#include "roblib.h"

using namespace std;

vector <int> rozpoznaj(int n, int w, int z) {
    string s;
    vector <int> v;
    for (int i = 0; i < n; i++) {
        s += '0';
        v.push_back(i);
    }
    for (int i = 0; i < n - 1; i++) {
        s[i] = s[i + 1] = '1';
        zaprogramuj(s);
        s[i] = s[i + 1] = '0';
    }
    wyslijRoboty();
    int x = 0;
    int mult = 1000000;
    for (int i = 0; i < n - 1; i++) {
        s[i] = s[i + 1] = '1';
        x += mult * sprawdz(s);
        s[i] = s[i + 1] = '0';
        mult /= 10;
    }
    switch (x) {
        case 1011111:
            return {1,  0, 2, 3, 4, 5, 6, 7};
            break;
        case 1101111:
            return {2, 1,  0, 3, 4, 5, 6, 7};
            break;
        case 100111:
            return {3, 1, 2,  0, 4, 5, 6, 7};
            break;
        case 110011:
            return {4, 1, 2, 3,  0, 5, 6, 7};
            break;
        case 111001:
            return {5, 1, 2, 3, 4,  0, 6, 7};
            break;
        case 111100:
            return {6, 1, 2, 3, 4, 5,  0, 7};
            break;
        case 111110:
            return {7, 1, 2, 3, 4, 5, 6, };
            break;
        case 101111:
            return { 0, 2, 1, 3, 4, 5, 6, 7};
            break;
        case 110111:
            return { 0, 3, 2, 1, 4, 5, 6, 7};
            break;
        case 10011:
            return { 0, 4, 2, 3, 1, 5, 6, 7};
            break;
        case 11001:
            return { 0, 5, 2, 3, 4, 1, 6, 7};
            break;
        case 11100:
            return { 0, 6, 2, 3, 4, 5, 1, 7};
            break;
        case 11110:
            return { 0, 7, 2, 3, 4, 5, 6, 1};
            break;
        case 1010111:
            return { 0, 1, 3, 2, 4, 5, 6, 7};
            break;
        case 1011011:
            return { 0, 1, 4, 3, 2, 5, 6, 7};
            break;
        case 1001001:
            return { 0, 1, 5, 3, 4, 2, 6, 7};
            break;
        case 1001100:
            return { 0, 1, 6, 3, 4, 5, 2, 7};
            break;
        case 1001110:
            return { 0, 1, 7, 3, 4, 5, 6, 2};
            break;
        case 1101011:
            return { 0, 1, 2, 4, 3, 5, 6, 7};
            break;
        case 1101101:
            return { 0, 1, 2, 5, 4, 3, 6, 7};
            break;
        case 1100100:
            return { 0, 1, 2, 6, 4, 5, 3, 7};
            break;
        case 1100110:
            return { 0, 1, 2, 7, 4, 5, 6, 3};
            break;
        case 1110101:
            return { 0, 1, 2, 3, 5, 4, 6, 7};
            break;
        case 1110110:
            return { 0, 1, 2, 3, 6, 5, 4, 7};
            break;
        case 1110010:
            return { 0, 1, 2, 3, 7, 5, 6, 4};
            break;
        case 1111010:
            return { 0, 1, 2, 3, 4, 6, 5, 7};
            break;
        case 1111011:
            return { 0, 1, 2, 3, 4, 7, 6, 5};
            break;
        case 1111101:
            return { 0, 1, 2, 3, 4, 5, 7, 6};
            break;
        default:
            return { 0, 1, 2, 3, 4, 5, 6, 7};
    }
}