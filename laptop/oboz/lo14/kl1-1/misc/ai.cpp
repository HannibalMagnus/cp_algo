#include <iostream>
#include <string>
#include <unordered_map>
#include <algorithm>

using namespace std;
 
//wszystko w tym programie poza tym komentarzem zostało zrobione prez AI
//wysyłam ten kod bardziej jako test i ciekawostkę

int main() {
    // Read the number of rounds
    int n;
    cin >> n;

    // Store the scores of each player
    unordered_map<string, int> scores;

    // Track the maximum score and the number of players with that score
    int max_score = 0, max_count = 0;

    // Track the round in which each player reached the maximum score
    unordered_map<string, int> max_rounds;

    // Read the name and score of each player in each round
    for (int i = 1; i <= n; i++) {
        string name;
        int score;
        cin >> name >> score;

        // Update the player's total score
        scores[name] += score;

        // If the player's score is greater than the current maximum score,
        // update the maximum score and reset the round tracker
        if (scores[name] > max_score) {
            max_score = scores[name];
            max_count = 1;
            max_rounds.clear();
            max_rounds[name] = i;
        }
        // If the player's score is equal to the maximum score,
        // update the round tracker for that player
        else if (scores[name] == max_score) {
            max_count++;
            max_rounds[name] = i;
        }
    }

    // If there is only one player with the maximum score, they are the winner
    if (max_count == 1) {
        cout << (*max_rounds.begin()).first << endl;
        return 0;
    }

    // Otherwise, find the player with the minimum round number
    // at which they reached the maximum score
    string winner;
    int min_round = n + 1;
    for (auto p : max_rounds) {
        if (p.second < min_round) {
            min_round = p.second;
            winner = p.first;
        }
    }

    // Print the winner
    cout << winner << endl;

    return 0;
}
