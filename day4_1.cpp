#include <iostream>
#include <fstream>
#include <unordered_map>
using namespace std;
using ll = long long;

int main() {
    ll res = 0;
    ifstream ifs("inputs/day4.txt");
    string line;
    while (ifs >> line) {
        unordered_map<char, int> cnt;
        for (auto& ch : line) {
            if (ch != '?') ++cnt[ch];
        }
        if (cnt.empty()) {++res; continue;}

        for (int step = cnt.size(); step <= line.size(); ++step) {
            int cnt = 0;
            for (int j = 0; j < step; ++j) {
                char curr = '?';
                bool flag = true;
                for (int k = j; k < line.size(); k += step) {
                    if (line[k] == '?') continue;
                    if (line[k] != curr) {
                        if (curr == '?') curr = line[k];
                        else {flag = false; break;}
                    }
                }
                if (flag) ++cnt;
            }
            if (cnt == step) {res += step; break;}
        }
    }
    cout << res << '\n';
}