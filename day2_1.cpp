#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
using namespace std;
using ll = long long;

int main() {
    ifstream ifs("inputs/day2.txt");
    string input;
    ifs >> input;

    std::unordered_map<char, int> mp = {
        {'r', 0}, {'o', 1}, {'y', 2},
        {'g', 3}, {'b', 4}, {'v', 5}
    };

    ll res = 0, pos = 0;
    for (auto ch : input) {
        res += mp[ch] - pos;
        if (mp[ch] <= pos) res += 6;
        pos = mp[ch];
    }
    cout << res << '\n';
}