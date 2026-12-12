#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;
using ll = long long;

int main() {
    std::vector<char> chs = {'r', 'o', 'y', 'g', 'b', 'v'};

    ifstream ifs("inputs/day2.txt");
    string input;
    ifs >> input;
    std::unordered_map<char, int> cnt;
    for (auto& ch : input) ++cnt[ch];

    ll res = 0, pos = 0;
    for (int j = 0; j < input.size(); ++j) {
        int nxt = pos;
        for (int i = 6; i >= 1; --i) {
            if (cnt[chs[nxt]] != 0) {
                res += i;
                --cnt[chs[nxt]];
                pos = nxt;
                break;
            }
            nxt = (nxt + 5) % 6;
        }
    }
    cout << res << '\n';
}