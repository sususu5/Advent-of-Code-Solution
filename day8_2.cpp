#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

using ll = long long;

char get_char(const string& seed, ll p) {
    ll L0 = seed.size();
    while (p > L0) {
        ll rem = p - L0;
        ll N = static_cast<ll>(sqrt(static_cast<long double>(2 * rem)));
        while (N * (N + 1) / 2 < rem) ++N;
        while ((N - 1) * N / 2 >= rem) --N;

        ll L_prev = L0 + (N - 1) * N / 2;
        p = L_prev + 2 * N - p;
    }
    return seed[p - 1];
}

int main() {
    ifstream ifs("inputs/day8.txt");
    string line, seed;
    ll start = 0;
    int len = 0;
    for (int i = 0; i < 3; ++i) {
        getline(ifs, line);
        istringstream iss(line);
        vector<string> words;
        string word;
        while (iss >> word) {
            words.emplace_back(std::move(word));
        }

        if (i == 0) seed = words[1];
        else if (i == 1) start = stoll(words[2]) + 100000000000000LL;
        else if (i == 2) len = stoi(words[2]);
    }

    string ans;
    for (int i = 0; i < len; ++i) {
        ans += get_char(seed, start + i);
    }
    cout << ans << '\n';
}