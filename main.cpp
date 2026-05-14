#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

struct TournamentSimulator {
    // Starting scores — EXACTLY as in your original code
    vector<pair<string, double>> initialPlayers;
    vector<vector<pair<string, string>>> futureRounds;
    long long scenarios = 0;
    map<string, double> mp;

    TournamentSimulator() {
        // EXACT names from your original code
        initialPlayers = {
            {"sindarov",  8.0},
            {"carauana",  5.0},    // NOTE: your original spelling "carauana" not "caruana"
            {"giri",      6.0},
            {"praga",     4.0},
            {"bluebaum",  4.5},
            {"esipenko",  3.5},
            {"weiYi",     4.5},
            {"hikaru",    4.5}
        };

        // EXACT pairings from your original code (rounds 11-14 only)
        futureRounds = {
            // Round 11
            {
                {"giri",     "esipenko"},
                {"weiYi",    "hikaru"},
                {"sindarov", "carauana"},
                {"praga",    "bluebaum"}
            },
            // Round 12
            {
                {"praga",    "esipenko"},
                {"carauana", "bluebaum"},
                {"sindarov", "hikaru"},
                {"giri",     "weiYi"}
            },
            // Round 13
            {
                {"esipenko", "weiYi"},
                {"sindarov", "giri"},
                {"bluebaum", "hikaru"},
                {"carauana", "praga"}
            },
            // Round 14
            {
                {"carauana", "esipenko"},
                {"praga",    "hikaru"},
                {"giri",     "bluebaum"},
                {"sindarov", "weiYi"}
            }
        };
    }

    // EXACT logic from your original solve() function
    void solve(vector<pair<string, double>> players, int game, int board,
        vector<vector<pair<string, double>>>& round_scenarios) {
        if (board == 4) {
            round_scenarios.push_back(players);
            return;
        }

        string first_player = futureRounds[game][board].first;
        string second_player = futureRounds[game][board].second;

        int index_of_first_player = -1, index_of_second_player = -1;
        for (int i = 0; i < 8; i++) {
            if (players[i].first == first_player) {
                index_of_first_player = i;
            }
            if (players[i].first == second_player) {
                index_of_second_player = i;
            }
        }

        // First player wins
        vector<pair<string, double>> vec1 = players;
        vec1[index_of_first_player].second += 1.0;
        solve(vec1, game, board + 1, round_scenarios);

        // Second player wins
        vector<pair<string, double>> vec2 = players;
        vec2[index_of_second_player].second += 1.0;
        solve(vec2, game, board + 1, round_scenarios);

        // Draw
        vector<pair<string, double>> vec3 = players;
        vec3[index_of_first_player].second += 0.5;
        vec3[index_of_second_player].second += 0.5;
        solve(vec3, game, board + 1, round_scenarios);
    }

    // EXACT logic from your original check() function
    void check(vector<pair<string, double>>& players) {
        double highest_score = -1.0;
        for (int i = 0; i < (int)players.size(); i++) {
            highest_score = max(highest_score, players[i].second);
        }
        for (int i = 0; i < (int)players.size(); i++) {
            if (players[i].second == highest_score) {
                mp[players[i].first] += 1.0;
            }
        }
    }

    // EXACT logic from your original candidates() function
    void candidates(vector<pair<string, double>> players, int game) {
        if (game == 4) {    // Your original hardcoded 4 (number of rounds)
            check(players);
            scenarios += 1;

            if (scenarios >= 1000000 && scenarios % 1000000 == 0) {
                cout << scenarios / 1000000 << " / 43 Done !" << endl;
            }
            return;
        }

        vector<vector<pair<string, double>>> round_scenarios;
        solve(players, game, 0, round_scenarios);

        for (int i = 0; i < (int)round_scenarios.size(); i++) {
            candidates(round_scenarios[i], game + 1);
        }
    }

    void run() {
        cout << "=================================================" << endl;
        cout << "  Chess Candidates Tournament Probability Sim   " << endl;
        cout << "=================================================" << endl;
        cout << endl;

        // Initialize mp map
        for (const auto& p : initialPlayers) {
            mp[p.first] = 0.0;
        }

        candidates(initialPlayers, 0);

        cout << "all the scenarios count is : " << scenarios << endl;
        for (auto i : mp) {
            double probability = (i.second * 1.0 / scenarios) * 100.0;
            cout << i.first << " gets the highest score in : " << (long long)i.second
                << " scenarios out of : " << scenarios
                << " scenarios, which is :" << probability << " %" << endl;
        }
    }
};

int main() {
    TournamentSimulator sim;
    sim.run();
    return 0;
}