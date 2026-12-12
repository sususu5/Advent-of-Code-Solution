#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>
using namespace std;

int main() {
    ifstream ifs("inputs/day8.txt");
    string line, seed;
    int start, length;
    for (int i = 0; i < 3; ++i) {
        getline(ifs, line);
        istringstream iss(line);
        vector<string> words;
        string word;
        while (iss >> word) {
            words.emplace_back(std::move(word));
        }

        if (i == 0) seed = words[1];
        else if (i == 1) start = stoi(words[2]);
        else if (i == 2) length = stoi(words[2]);
    }

    int cnt = 1;
    while (seed.size() < start + length) {
        string diff = seed.substr(cnt - 1, cnt);
        reverse(diff.begin(), diff.end());
        seed += diff;
        ++cnt;
    }

    cout << seed.substr(start - 1, length) << '\n';
}