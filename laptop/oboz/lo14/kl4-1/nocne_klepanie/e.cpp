#include <bits/stdc++.h>
#define apespace namespace

using apespace std;

long long kilkazmiennych[100];
priority_queue <pair<int,int>> fajny_kolezka;

bool possible_to_get_score_d(int d, vector <int> friends, int x, int k) {
    vector <int> lenghts_of_intervals_between_friends_including_0_and_x;
    int pocz = friends.front();
    int koni = friends.back();
    vector <int> disy_na_holde;
    for (int i = 1; i < friends.size(); i++) lenghts_of_intervals_between_friends_including_0_and_x.push_back(friends[i] - friends[i - 1]);
    
}