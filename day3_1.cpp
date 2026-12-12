#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;
using ll = long long;

int main() {
    vector<string> grid;
    ifstream ifs("inputs/day3.txt");
    string line;
    while (ifs >> line) {
        grid.emplace_back(line);
    }

    ll res = 0;
    int n = grid.size();
    for (int i = 2; i <= n; ++i) {
        for (int j = 0; j + i - 1 < n; ++j) {
            for (int k = 0; k + i - 1 < n; ++k) {
                if (grid[j][k] != '#') continue;
                if (grid[j + i - 1][k] == '#' &&
                    grid[j][k + i - 1] == '#' &&
                    grid[j + i - 1][k + i - 1] == '#') {
                    ++res;
                }
            }
        }
    }
    cout << res << '\n';
}