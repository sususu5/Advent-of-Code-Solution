#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;
using ll = long long;
using pii = pair<int, int>;

int main() {
    ifstream ifs("inputs/day3.txt");
    string line;
    vector<string> grid;
    vector<pii> items;
    for (int i = 0; ifs >> line; ++i) {
        grid.push_back(line);
        for (int j = 0; j < line.size(); ++j) {
            if (line[j] == '#') {
                items.emplace_back(i, j);
            }
        }
    }

    int rows = grid.size();
    int cols = grid[0].size();
    ll res = 0;
    for (int i = 0; i < items.size(); ++i) {
        auto [x1, y1] = items[i];
        for (int j = 0; j < items.size(); ++j) {
            if (i == j) continue;
            auto [x2, y2] = items[j];
            int dx = x2 - x1, dy = y2 - y1;
            int x3 = x2 - dy, y3 = y2 + dx;
            int x4 = x1 - dy, y4 = y1 + dx;

            if (x3 >= 0 && x3 < rows && y3 >= 0 && y3 < cols &&
                x4 >= 0 && x4 < rows && y4 >= 0 && y4 < cols &&
                grid[x3][y3] == '#' && grid[x4][y4] == '#') {
                ++res;
            }
        }
    }

    cout << res / 4 << '\n';
}