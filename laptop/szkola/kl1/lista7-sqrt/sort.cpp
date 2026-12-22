#include <iostream>
#include <vector>
#include <set>

using namespace std;

int tab[300005];
int where_is[300005];
vector <pair <int, int>> revd;
vector <int> scr;

void set_where_is(int n) {
    for (int i = 0; i < n; i++) where_is[tab[i]] = i;
}

void reverse(int left, int right, int *x) {
    if (*x < left || *x > right) return;
    int temp = right - (*x - left);
    *x = temp;
}

void full_reverse(int *x) {
    for (auto i: revd) reverse(i.first, i.second, x);
}

void cut_left(pair<pair<int,int>,pair<int,int>> *to_cut, pair <int, int> blade, bool full_blade = true) {
    if ((*to_cut).second.first <= (*to_cut).second.second) (*to_cut).second.second -= (*to_cut).first.second - blade.first + (int)full_blade;
    else (*to_cut).second.second += (*to_cut).first.second - blade.first + (int)full_blade;
    (*to_cut).first.second = blade.first - (int)full_blade;
}

void cut_right(pair<pair<int,int>,pair<int,int>> *to_cut, pair <int, int> blade, bool full_blade = true) {
    if ((*to_cut).second.first <= (*to_cut).second.second) (*to_cut).second.first += blade.second + (int)full_blade - (*to_cut).first.first;
    else (*to_cut).second.first -= blade.second + (int)full_blade - (*to_cut).first.first;
    (*to_cut).first.first = blade.second + 1;
}

// void set_intervals(int n, vector <pair <int, int> > *output) {
//     // {{left range, right range}, {range base}}
//     set <pair <pair<int, int>, pair<int, int>>> intervals;
//     set <pair <pair<int, int>, pair<int, int>>, greater< pair <pair<int, int>, pair<int, int>>>> rev_intervals;
//     intervals.insert({{0, n - 1}, {0, n - 1}}); 
//     rev_intervals.insert({{0, n - 1}, {0, n - 1}});
//     for (auto i: revd) {
//         cerr << '`';
//         //extract forming intervals
//         vector <pair< pair<int, int>, pair<int, int>>> inter;
//         auto lft = *rev_intervals.lower_bound({{i.first, i.second}, {0,0}});
//         if (lft.first.second <= i.second) {
//             inter.push_back(lft);
//             intervals.erase(lft);
//             rev_intervals.erase(lft);
//         }
//         while (!intervals.empty()) {
//             cerr << intervals.size() << " ";
//             auto x = intervals.lower_bound({{i.first, i.second}, {0,0}});
//             if (x == intervals.end() || (*x).first.first > i.second) break;
//             intervals.erase(*x);
//             rev_intervals.erase(*x);
//             inter.push_back(*x);
//         }
//         //seperate edges
//         if (inter[0].first.first < i.first) {
//             auto left_bound = inter[0];
//             cut_left(&left_bound, i);
//             intervals.insert(left_bound);
//             rev_intervals.insert(left_bound);
//             cut_right(&inter[0], left_bound.first);
//         }
//         if (inter.back().first.second > i.second) {
//             auto right_bound = inter.back();
//             cut_right(&right_bound, i);
//             intervals.insert(right_bound);
//             rev_intervals.insert(right_bound);
//             cut_left(&inter.back(), right_bound.first);
//         }
//         cerr << '"';
//         //return to the set reversed forming intervals
//         for (int j = 0; j < inter.size(); j++) {
//             swap(inter[j].second.first, inter[j].second.second);
//             intervals.insert(inter[j]);
//             rev_intervals.insert(inter[j]);
//         }
//         cerr << "'";
//     }
//     for (auto it: intervals) {
//         (*output).push_back(it.second);
//     }
// }

void set_intervals(int n, vector <pair <int, int> > *output) {
    set <pair<pair<int,int>,pair<int,int>>> intervals;
    intervals.insert({{0, n - 1}, {0, n - 1}});
    for (auto rev: revd) {
        for (auto i: intervals) {
            //both are seperate
            if(i.first.second < rev.first || i.first.first > rev.second) continue;
            //rev includes fully
            if (i.first.second > rev.second && i.first.first < rev.first) {
                auto right_bound = i, left_bound = i;
                intervals.erase(i);
                cut_right(&right_bound, rev);
                intervals.insert(right_bound);
                cut_left(&left_bound, rev);
                intervals.insert(left_bound);
                auto center = i;
                cut_left(&center, right_bound.first);
                cut_right(&center, left_bound.first);
                intervals.insert(center);
            }
            //rev inlcludes on the left
            else if (i.first.first < rev.first) {
                auto left_bound = i;
                cut_left(&left_bound, rev);
                intervals.erase(i);
                intervals.insert(left_bound);
                auto spare = i;
                cut_right(&spare, left_bound.first);
                intervals.insert(spare);
            }
            //rev inlucdes on the right
            else if (i.first.second > rev.second) {
                auto right_bound = i, spare = i;
                cut_right(&right_bound, rev);
                cut_left(&spare, right_bound.first);
                swap(spare.second.first, spare.second.second);
                intervals.erase(i);
                intervals.insert(right_bound);
                intervals.insert(spare);
            }
            //i includes fully
            else {
                
            }
        }
    }
}

void clear(int n) {
    vector <pair<int, int> > intervals;
    set_intervals(n, &intervals);
    vector <int> temp;
    for (auto i: intervals) {
        if (i.first <= i.second) {
            for (int j = i.first; j <= i.second; j++) temp.push_back(j);
        } else {
            for (int j = i.first; j >= i.second; j--) temp.push_back(j);
        }
    }
    for (int i = 0; i < n; i++) tab[i] = temp[i];
    set_where_is(n);
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &tab[i]);
    set_where_is(n);
    for (int i = 1; i <= n; i++) {
        int x = where_is[i];
        full_reverse(&x);
        scr.push_back(x + 1);
        if (i - 1 != x) revd.push_back({i - 1, x});
        // for (auto j: revd) cerr << j.first + 1 << " " << j.second + 1 << "\n";
        // cerr << "----\n";
    }
    for (int i = 0; i < n; i++) printf("%d ", scr[i]);
    printf("\n");
    clear(n);
    for (int i = 0; i < n; i++) cerr << tab[i] << " ";
    cerr << "\n";
}